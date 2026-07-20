#pragma once

#include "../Enemy.h"

class AutomatonSpider : public AutomatonSpider {
public:
    AutomatonSpider();
    ~AutomatonSpider() override;

    void act(std::vector<Character*>& party, std::vector<Enemy*>& enemies) override;
};
