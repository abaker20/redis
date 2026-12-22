#pragma once

#include <string>
#include <vector>
#include <cstddef>


enum class ParseStatus { Ok, Incomplete, Error };

struct ParseResult {
    ParseStatus status;
    std::vector<std::string> args = {};
    size_t bytes_consumed = 0;
};


ParseResult parse_command(const std::string& buffer);