// include/enemy/enemies/AutomatonBeetle.h
#pragma once

#include "../../Enemy.h"

class AutomatonBeetle : public Enemy {
public:
    AutomatonBeetle();
    ~AutomatonBeetle() override;

    void act(BattleContext& ctx) override;
    void takeDamage(int dmg, Element attackElem, int id, float reduce,
                     std::string type, BattleContext& ctx) override;
    bool isTargetable() const override ; // ターゲット可能かどうかを返す
    bool HaveShield;
};