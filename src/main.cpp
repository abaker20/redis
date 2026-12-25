#include <iostream>
#include <cstdlib>
#include <string>
#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#include <poll.h>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cerrno>



#include "resp.hpp"
#include "commands.hpp"

int main(int argc, char **argv) {


  // Flush after every std::cout / std::cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;
  
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
   std::cerr << "Failed to create server socket\n";
   return 1;
  }
  
  // Since the tester restarts your program quite often, setting SO_REUSEADDR
  // ensures that we don't run into 'Address already in use' errors
  int reuse = 1;
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
    std::cerr << "setsockopt failed\n";
    return 1;
  }
  
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(6379);
  
  if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) != 0) {
    std::cerr << "Failed to bind to port 6379\n";
    return 1;
  }
  
  int connection_backlog = 5;
  if (listen(server_fd, connection_backlog) != 0) {
    std::cerr << "listen failed\n";
    return 1;
  }
  
  struct sockaddr_in client_addr;
  int client_addr_len = sizeof(client_addr);
  std::cout << "Waiting for a client to connect...\n";

  // You can use print statements as follows for debugging, they'll be visible when running tests.
  std::cout << "Logs from your program will appear here!\n";



  // Hash map to store args & expiry times
  std::unordered_map<std::string, std::string> store;
  std::unordered_map<std::string, std::chrono::steady_clock::time_point> expiry;

  // Single-threaded poll() event loop:
  // - pollfds holds the listening socket plus all connected client sockets.
  //   (Portable across macOS and Linux; epoll/kqueue would be O(active) instead of O(N).)
  // - read_buffer stores partial incoming bytes per client_fd so TCP splits
  //   and pipelined commands never block other clients.
  std::vector<pollfd> pollfds;
  pollfds.push_back({server_fd, POLLIN, 0});
  std::unordered_map<int, std::string> read_buffer;


  while(true) {
    // Wait indefinitely (-1) until at least one watched socket has an event.
    // Returns > 0 (count of ready fds), 0 (timeout), or -1 (error; check errno).
    int ready = poll(pollfds.data(), pollfds.size(), -1);
    // Defer additions/removals until after iterating pollfds to avoid
    // iterator invalidation (push_back) and skipped elements (erase).
    std::vector<pollfd> new_fds;
    std::vector<int> fds_to_remove;
    if (ready > 0) {
      for (const auto& client : pollfds) {
        // Use bitwise & (not ==) because revents is a bitmask and can combine flags (e.g. POLLIN | POLLHUP).
        if (client.revents & POLLIN) {
          if (client.fd == server_fd){
            // Listening socket readable -> new client waiting to be accepted.
            // Reset client_addr_len before each accept() because the OS modifies it in place.
            client_addr_len = sizeof(client_addr);
            int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, (socklen_t*)&client_addr_len);
            if (client_fd >= 0){
              new_fds.push_back({client_fd, POLLIN, 0});
            }
          }
          else {
              // Existing client socket readable -> read up to 4 KB (1 memory page) into a temp buffer.
              char temp_buffer[4096];
              int flag = recv(client.fd, temp_buffer, 4096, 0);
              if (flag > 0){
                // Pass `flag` (bytes read) because recv() does not null-terminate temp_buffer
                // and Redis bulk strings are binary-safe (may contain '\0').
                read_buffer[client.fd].append(temp_buffer, flag);
                while (true){
                  auto result = parse_command(read_buffer[client.fd]);
                  if (result.status == ParseStatus::Error){
                    const char *response = "-ERR protocol error\r\n";
                    send(client.fd, response, strlen(response), 0);
                    fds_to_remove.push_back(client.fd);
                    break;
                  }
                  else if (result.status == ParseStatus::Incomplete){
                    break;
                  }
                  else if (result.status == ParseStatus::Ok){
                    read_buffer[client.fd].erase(0, result.bytes_consumed);
                    std::string response = handle_command(result.args, store, expiry);
                    if (response != ""){ send(client.fd, response.data(), response.size(), 0); }
                  }
                  else{

                  }
                }
              }
              else if (flag == 0){
                // 0 means the client cleanly disconnected (EOF).
                fds_to_remove.push_back(client.fd);
              }
              else{
                // -1 with EAGAIN/EWOULDBLOCK means "no bytes right now"; EINTR means signal interrupted.
                // Keep the socket open in those cases; otherwise treat as a real error and remove it.
                if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR){

                }
                else {
                  fds_to_remove.push_back(client.fd);
                }
              }
              
          }
        }
      }
      // Register newly accepted clients for future poll() iterations.
      for (const auto& newfds : new_fds){
        pollfds.push_back(newfds);
      }
      // Clean up disconnected/errored clients:
      // erase from read_buffer to avoid memory leaks AND stale data if the OS reuses the fd number.
      for (const auto& fd : fds_to_remove){
        close(fd);
        read_buffer.erase(fd);
        auto it = std::remove_if(pollfds.begin(), pollfds.end(),
                         [fd](const pollfd& x) { return x.fd == fd; });
        pollfds.erase(it, pollfds.end());
      }
    }
    else if (ready < 0){
      // EINTR just means a signal interrupted poll(); retry the loop.
      if (errno == EINTR){
        continue;
      }
      else{
        std::cerr << "Error" << std::endl;
        break;
      }
    }
  }

  close(server_fd);

  return 0;
}


