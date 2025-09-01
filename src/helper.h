#ifndef __HELPER_H__
#define __HELPER_H__
#include <iostream>
#include <cstring>
#include <string_view>
#include "exceptions/exceptions.h"
#include "common/objects.h"


/// Как вариант перенести все хелпер функции в анонимный namespace helper.cpp, чтобы не было видимости из других файлов при подключении helper.h
namespace args_config {
    constexpr int MIN_ARGS = 5;
    constexpr int MAX_ARGS = 9;
}

namespace args_keys {
    constexpr std::string_view ADDR        = "--addr";
    constexpr std::string_view MODE        = "--mode";
    constexpr std::string_view CONNECTIONS = "--connections";
    constexpr std::string_view SEED        = "--seed";
}

namespace args_values {
    constexpr std::string_view CLIENT      = "client";
    constexpr std::string_view SERVER      = "server";
    constexpr std::string_view LOCALHOST   = "localhost";
}

struct CommandLineParams {
    NetworkData network_data;
    Mode mode;
    ClientParams client_params;
};

struct CommandLineParams parse_args(int argc, char *argv[]);

std::string to_lower(const std::string& str);

bool only_digits(const std::string& str_digit) noexcept;

bool ip_is_valid(const std::string& ip);

#endif // __HELPER_H__