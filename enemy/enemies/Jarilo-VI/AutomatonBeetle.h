// include/enemy/enemies/AutomatonBeetle.h
#pragma once

#include "../../Enemy.h"

class AutomatonBeetle : public Enemy {
public:
    AutomatonBeetle();
    ~AutomatonBeetle() override;

    void act(std::vector<Character*>& party, std::vector<Enemy*>& enemies) override;
    void    takeDamage(int dmg, Element attackElem, int id, float reduce,
                     std::string type,
                     std::vector<Character*>& party, std::vector<Enemy*>& enemies) override;
    bool HaveShield;
};