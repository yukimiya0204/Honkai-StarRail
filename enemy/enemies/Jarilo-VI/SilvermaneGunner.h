#pragma once 
// include/enemy/enemies/AutomatonBeetle.h
#pragma once

#include "../../Enemy.h"

class SilvermaneGunner : public Enemy {
public:
    SilvermaneGunner();
    ~SilvermaneGunner() override;

    void act(std::vector<Character*>& party, std::vector<Enemy*>& enemies) override;
    void Piercing_Grenade(Character& c, std::vector<Enemy*>& enemies);

};



