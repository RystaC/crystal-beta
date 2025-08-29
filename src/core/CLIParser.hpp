#pragma once

#include "common.hpp"

namespace core {

enum class ArgType {
    BOOL,
    UINT,
    SINT,
    FLOAT,
    STRING,
};

class CLIParser {
    std::unordered_map<const char*, const char*> required_args_;
    std::unordered_map<const char*, const char*> optional_args_;
};

}