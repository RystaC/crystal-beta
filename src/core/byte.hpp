#pragma once

#include "common.hpp"
#include "type.hpp"

namespace core {

constexpr const char* BYTE_STRS[] = {
    "B",
    "KB",
    "MB",
    "GB",
    "TB",
};

constexpr f64 INV_2_POW_10 = 1.0 / 1024.0;

inline std::string byte_str(size_t bytes) {
    f64 value = static_cast<f64>(bytes);
    for(size_t i = 0; i < std::size(BYTE_STRS); ++i) {
        if(value < 1024.0) { 
            return std::format("{:.2f} {}", value, BYTE_STRS[i]);
        }

        value *= INV_2_POW_10;
    }

    return std::format("{:.2f} {}", value, BYTE_STRS[std::size(BYTE_STRS) - 1]);
}

inline size_t operator""_kB(size_t value) {
    return value * 1024;
}

inline size_t operator""_mB(size_t value) {
    return value * 1024 * 1024;
}

inline size_t operator""_gB(size_t value) {
    return value * 1024 * 1024 * 1024;
}

inline size_t operator""_tB(size_t value) {
    return value * 1024 * 1024 * 1024 * 1024;
}

}