// include/enemy/enemies/AutomatonBeetle.h
#pragma once


#include "..\..\..\Enemy.h"

class AutomatonBeetle : public Enemy {
public:
    AutomatonBeetle();
    ~AutomatonBeetle() override;

    void act(BattleContext& ctx) override;
    void takeDamage(int dmg, Character* source,
                     std::string type, BattleContext& ctx) override;
    void checkTargetable(BattleContext& ctx) override;
    bool HaveShield;
};