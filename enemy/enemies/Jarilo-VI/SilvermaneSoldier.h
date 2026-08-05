// include/enemy/enemies/AutomatonBeetle.h
#pragma once

#include "../../Enemy.h"

class SilvermaneSoldier : public Enemy {
public:
    SilvermaneSoldier();
    ~SilvermaneSoldier() override;

    void act(std::vector<Character*>& party, std::vector<Enemy*>& enemies) override;
    void TirelessCharge(Character& c, std::vector<Enemy*>& enemies) ;

};

