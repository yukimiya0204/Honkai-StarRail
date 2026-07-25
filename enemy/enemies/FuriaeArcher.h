// include/enemy/enemies/AutomatonBeetle.h
#pragma once

#include "../Enemy.h"

class FuriaeArcher : public Enemy {
public:
    FuriaeArcher();
    ~FuriaeArcher() override;

    void act(std::vector<Character*>& party, std::vector<Enemy*>& enemies) override;
    int skillHit;
    bool isArmer;
    int ArmerStack; 
};