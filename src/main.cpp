#include "core/ConstMap.hpp"

int main(int argc, const char* argv[]) {
    auto size = core::ConstMap<
        "-e", "-f", "-g", "-h"
    >::NUM_ARGS;
    std::cerr << size << std::endl;
    return 0;
}