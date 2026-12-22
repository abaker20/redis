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




  std::vector<pollfd> pollfds;
  pollfds.push_back({server_fd, POLLIN, 0});
  std::unordered_map<int, std::string> read_buffer;


  while(true) {
    int ready = poll(pollfds.data(), pollfds.size(), -1);
    std::vector<pollfd> new_fds;
    std::vector<int> fds_to_remove;
    if (ready > 0) {
      for (const auto& client : pollfds) {
        if (client.revents & POLLIN) {
          if (client.fd == server_fd){
            client_addr_len = sizeof(client_addr);
            int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, (socklen_t*)&client_addr_len);
            if (client_fd >= 0){
              new_fds.push_back({client_fd, POLLIN, 0});
            }
          }
          else {
              char temp_buffer[4096];
              int flag = recv(client.fd, temp_buffer, 4096, 0);
              if (flag > 0){
                read_buffer[client.fd].append(temp_buffer, flag);
                const char *response = "+PONG\r\n";
                send(client.fd, response, strlen(response), 0);
              }
              else if (flag == 0){
                fds_to_remove.push_back(client.fd);
              }
              else{
                if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR){

                }
                else {
                  fds_to_remove.push_back(client.fd);
                }
              }
              
          }
        }
      }
      for (const auto& newfds : new_fds){
        pollfds.push_back(newfds);
      }
      for (const auto& fd : fds_to_remove){
        close(fd);
        read_buffer.erase(fd);
        auto it = std::remove_if(pollfds.begin(), pollfds.end(),
                         [fd](const pollfd& x) { return x.fd == fd; });
        pollfds.erase(it, pollfds.end());
      }
    }
    else if (ready < 0){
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
