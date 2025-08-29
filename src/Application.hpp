#pragma once

#include "core/common.hpp"
#include "sequence/Title.hpp"
#include "sequence/Game.hpp"
#include "sequence/Config.hpp"

namespace cb {

class Application {
    std::unique_ptr<sequence::Base> current_;

public:
    void run() {
        current_ = std::unique_ptr<sequence::Base>(new sequence::Title());

        bool is_quit = false;

        while(!is_quit) {
            auto next_sequence = current_->run();

            switch(next_sequence) {
                case sequence::Sequence::TITLE:
                    current_ = std::unique_ptr<sequence::Base>(new sequence::Title());
                    break;
                case sequence::Sequence::GAME:
                    current_ = std::unique_ptr<sequence::Base>(new sequence::Game());
                    break;
                case sequence::Sequence::CONFIG:
                    current_ = std::unique_ptr<sequence::Base>(new sequence::Config());
                    break;
                default:
                    is_quit = true;
                    break;
            }
        }
    }
};

}