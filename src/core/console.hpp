#pragma once

#include "common.hpp"

namespace core {

struct ConsoleColor {
    const char* head;
    const char* tail;
};

constexpr ConsoleColor BLACK_FRONT_STR = ConsoleColor{.head = "\x1b[30m", .tail = "\x1b[39m"};
constexpr ConsoleColor RED_FRONT_STR = ConsoleColor{.head = "\x1b[31m", .tail = "\x1b[39m"};
constexpr ConsoleColor GREEN_FRONT_STR = ConsoleColor{.head = "\x1b[32m", .tail = "\x1b[39m"};
constexpr ConsoleColor YELLOW_FRONT_STR = ConsoleColor{.head = "\x1b[33m", .tail = "\x1b[39m"};
constexpr ConsoleColor BLUE_FRONT_STR = ConsoleColor{.head = "\x1b[34m", .tail = "\x1b[39m"};
constexpr ConsoleColor MAGENTA_FRONT_STR = ConsoleColor{.head = "\x1b[35m", .tail = "\x1b[39m"};
constexpr ConsoleColor CYAN_FRONT_STR = ConsoleColor{.head = "\x1b[36m", .tail = "\x1b[39m"};
constexpr ConsoleColor GREY_FRONT_STR = ConsoleColor{.head = "\x1b[37m", .tail = "\x1b[39m"};

constexpr ConsoleColor BLACK_BACK_STR = ConsoleColor{.head = "\x1b[40m", .tail = "\x1b[49m"};
constexpr ConsoleColor RED_BACK_STR = ConsoleColor{.head = "\x1b[41m", .tail = "\x1b[49m"};
constexpr ConsoleColor GREEN_BACK_STR = ConsoleColor{.head = "\x1b[42m", .tail = "\x1b[49m"};
constexpr ConsoleColor YELLOW_BACK_STR = ConsoleColor{.head = "\x1b[43m", .tail = "\x1b[49m"};
constexpr ConsoleColor BLUE_BACK_STR = ConsoleColor{.head = "\x1b[44m", .tail = "\x1b[49m"};
constexpr ConsoleColor MAGENTA_BACK_STR = ConsoleColor{.head = "\x1b[45m", .tail = "\x1b[49m"};
constexpr ConsoleColor CYAN_BACK_STR = ConsoleColor{.head = "\x1b[46m", .tail = "\x1b[49m"};
constexpr ConsoleColor GREY_BACK_STR = ConsoleColor{.head = "\x1b[47m", .tail = "\x1b[49m"};

}