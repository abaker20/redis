# include <cctype>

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

    }
    else if (cmd == "GET"){
        
    }
    else {
        return "-ERR unknown command\r\n";
    }
}