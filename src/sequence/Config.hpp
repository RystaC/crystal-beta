#pragma once

#include "Base.hpp"

namespace cb::sequence {

class Config : public Base {
public:
    Config() {
        std::cerr << std::format("loading for config...") << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cerr << std::format("done.");
    }
    ~Config() {}

    Sequence run() override {
        std::cerr << std::format("this is a config.\nmove to...\n\t1. title\n\t0. quit") << std::endl;
        int choice{};
        std::cin >> choice;
        switch(choice) {
            case 1:
                return Sequence::TITLE;
            default:
                return Sequence::QUIT;
        }
    }
};

}