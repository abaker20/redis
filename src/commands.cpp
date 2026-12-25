#include <cctype>
#include <unordered_map>

#include "commands.hpp"

std::string handle_command(const std::vector<std::string>& args, std::unordered_map<std::string, std::string>& store){
    if (args.empty()) return "";
    std::string cmd = args[0];
    for (char& c : cmd) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    if (cmd == "PING"){
        return "+PONG\r\n";
    }
    else if (cmd == "ECHO"){
        if (args.size() != 2){
            return "-ERR wrong number of arguments for 'echo' command\r\n";
        }
        else{
            return "$" + std::to_string(args[1].size()) + "\r\n" + args[1] + "\r\n";
        }
    }
    else if (cmd == "SET"){
        if (args.size() != 3){
            return "-ERR wrong number of arguments for 'set' command\r\n";
        }
        else{
            store[args[1]] = args[2];
            return "+OK\r\n";
        }
    }
    else if (cmd == "GET"){
        if (args.size() != 2){
            return "-ERR wrong number of arguments for 'get' command\r\n";
        }
        else{
            auto it = store.find(args[1]);
            if (it == store.end()){
                return "$-1\r\n";
            }
            return "$" + std::to_string((it->second).size()) + "\r\n" + it->second + "\r\n";
        }
    }
    else {
        return "-ERR unknown command\r\n";
    }
}