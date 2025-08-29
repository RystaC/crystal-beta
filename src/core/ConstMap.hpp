#pragma once

#include "ConStr.hpp"

namespace core {

template<ConStr ...Args>
struct ConstMap {
    static constexpr size_t NUM_ARGS = sizeof...(Args);
};

}