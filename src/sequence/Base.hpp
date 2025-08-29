#pragma once

#include "../core/common.hpp"

namespace cb::sequence {

enum class Sequence {
    TITLE,
    GAME,
    CONFIG,
    QUIT,
};

class Base {
public:
    virtual ~Base() {}

    virtual Sequence run() = 0;
};

}