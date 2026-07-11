// include/enemy/enemies/SlimeEnemy.h
#pragma once

#include "../Enemy.h"

class SlimeEnemy : public Enemy {
public:
    SlimeEnemy();
    ~SlimeEnemy() override;

    void act(std::vector<Character*>& party, std::vector<Enemy*>& enemies) override;
};