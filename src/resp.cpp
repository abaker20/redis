#include "resp.hpp"

#include <charconv>

ParseResult parse_command(const std::string& buffer){
    if (buffer.empty()){
        return ParseResult(ParseStatus::Incomplete, {}, 0);
    }
    if (buffer[0] != '*'){
        return ParseResult(ParseStatus::Error, {}, 0);
    }




    // Find the start and end of the number of elements
    size_t pos = 1;
    size_t end = buffer.find("\r\n", pos);

    // If we can't find the whole number, the message is incomplete. 
    if (end == std::string::npos){ return ParseResult(ParseStatus::Incomplete, {}, 0); }

    size_t num_elements = 0;
    auto [ptr, ec] = std::from_chars(buffer.data() + pos, buffer.data() + end, num_elements);
    if (ec != std::errc() || ptr != buffer.data() + end) { return ParseResult(ParseStatus::Error, {}, 0); }

    // Move to first element
    pos = end + 2;
    
    // Vector to store args
    std::vector<std::string> args;
    args.reserve(num_elements);

    // Loop through all the potential elements
    for (size_t i = 0; i < num_elements; ++i){

        // Error checks
        if (pos >= buffer.size()){return ParseResult(ParseStatus::Incomplete, {}, 0);}
        if (buffer[pos] != '$'){return ParseResult(ParseStatus::Error, {}, 0);}

        // Find the end of the argument length
        size_t len_end = buffer.find("\r\n", pos + 1);
        if (len_end == std::string::npos){ return ParseResult(ParseStatus::Incomplete, {}, 0); }

        // Find the length of the element
        size_t element_len = 0;
        auto [ptr, ec] = std::from_chars(buffer.data() + pos + 1, buffer.data() + len_end, element_len);
        if (ec != std::errc() || ptr != buffer.data() + len_end) { return ParseResult(ParseStatus::Error, {}, 0); }

        // Parse the element
        pos = len_end + 2;
        if (pos + element_len + 2 > buffer.size()){return ParseResult(ParseStatus::Incomplete, {}, 0);}
        if (buffer[pos+element_len] != '\r' || buffer[pos+element_len+1] != '\n') {return ParseResult(ParseStatus::Error, {}, 0);}
        args.push_back(buffer.substr(pos, element_len));
        pos += element_len + 2;
    }
    return {ParseStatus::Ok, args, pos};
}