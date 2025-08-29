#pragma once

#include "Base.hpp"

namespace cb::sequence {

class Game : public Base {
public:
    Game() {
        std::cerr << std::format("loading for game...");
        std::this_thread::sleep_for(std::chrono::seconds(5));
        std::cerr << std::format("done.");
    }
    ~Game() {}

    Sequence run() override {
        std::cerr << std::format("this is a game.\nmove to...\n\t1. title\n\t0. quit") << std::endl;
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