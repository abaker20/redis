#include <cctype>


#include "commands.hpp"


static bool parse_int64(const std::string& s, int64_t& out) {
    auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), out);
    return ec == std::errc() && ptr == s.data() + s.size();
}

std::string handle_command(const std::vector<std::string>& args, std::unordered_map<std::string, std::string>& store, std::unordered_map<std::string, std::chrono::steady_clock::time_point>& expiry){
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
        if (args.size() != 3 && args.size() != 5){
            return "-ERR wrong number of arguments for 'set' command\r\n";
        }
        else{
            if (args.size() == 5){
                std::string time_type = args[3];
                for (char& letter : time_type) {
                    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
                }
                int64_t ttll = 0;
                if (!parse_int64(args[4], ttll) || ttll <= 0) {return "-ERR invalid time value for 'set' command\r\n";}
                if (time_type == "PX"){
                    expiry[args[1]] = std::chrono::steady_clock::now() + std::chrono::milliseconds(ttll);
                }
                else if (time_type == "EX"){
                    expiry[args[1]] = std::chrono::steady_clock::now() + std::chrono::seconds(ttll);
                }
                else{
                    return "-ERR syntax error\r\n";
                }
            }
            else{
                expiry.erase(args[1]);
            }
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
            auto exp_it = expiry.find(args[1]);
            if (exp_it != expiry.end() && Clock::now() >= exp_it->second){
                store.erase(args[1]);
                expiry.erase(args[1]);
                return "$-1\r\n";
            }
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