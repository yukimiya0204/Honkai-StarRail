#pragma once

#include "../Enemy.h"

class Test : public Enemy {
public:
    Test();
    ~Test() override;

    void act(std::vector<Character*>& party, std::vector<Enemy*>& enemies) override;

};