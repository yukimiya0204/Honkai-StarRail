// include/enemy/enemies/AutomatonBeetle.h
#pragma once


#include "..\..\..\Enemy.h"
#include "..\..\..\..\common\parameters\enemyParameters\Normal\automatonBeetle\AutomatonBeetleTables.h"
#include "..\..\..\..\battle\damage\damageCalcs\enemiesCalc\Normal\AutomatonBeetle\AutomatonBeetleDamageCalc.h"


class AutomatonBeetle : public Enemy {
public:
    AutomatonBeetle();
    ~AutomatonBeetle() override;
    AutomatonBeetleDamageCalc mDamageCalc;

    void act(BattleContext& ctx) override;
    void takeDamage(int dmg, Character* source,
                     std::string type, BattleContext& ctx) override;
    void checkTargetable(BattleContext& ctx) override;
    bool HaveShield;
private:
    AutomatonBeetleTables mTable;
};