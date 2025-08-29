#pragma once

#include "Base.hpp"

namespace cb::sequence {

class Title : public Base {
public:
    Title() {
        std::cerr << std::format("loading for title...") << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));
        std::cerr << std::format("done.");
    }
    ~Title() {}

    Sequence run() override {
        std::cerr << std::format("this is a title.\nmove to...\n\t1. game\n\t2. config\n\t0. quit") << std::endl;
        int choice{};
        std::cin >> choice;
        switch(choice) {
            case 1:
                return Sequence::GAME;
            case 2:
                return Sequence::CONFIG;
            default:
                return Sequence::QUIT;
        }
    }
};

}