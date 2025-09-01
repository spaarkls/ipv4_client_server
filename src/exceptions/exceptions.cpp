#include "exceptions.h"

const char *NetworkException::what(void) const noexcept {
    return error_msg.c_str();
}

const char *ArgumentsException::what(void) const noexcept {
    return error_msg.c_str();
}