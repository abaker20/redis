#pragma once

#include <string>
#include <vector>
#include <chrono>
#include <unordered_map>
#include <charconv>
#include <cstdint>

using Clock = std::chrono::steady_clock;

std::string handle_command(const std::vector<std::string>& args, std::unordered_map<std::string, std::string>& store, std::unordered_map<std::string, std::chrono::steady_clock::time_point>& expiry);