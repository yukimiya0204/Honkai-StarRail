#pragma once

#include "../../../../Calc.h"
#include "../../../../../../common/parameters/characterParameters/destruction/BladeTables/BladeTables.h"

class BladeDamageCalc : public Calc {
public:
	BladeDamageCalc();
	virtual ~BladeDamageCalc();
	void SetTable(void* table) override;
    float Damage(Character* c, Enemy* e, AttackType type,
        int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

private:
    BladeTables* mTable;
    float Basic_DamageCalc(Character* c, Enemy* e, int HitCount,
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

    float EnhancedBasic_DamageCalc(Character* c, Enemy* e, int HitCount,
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

    float EnhancedBasicAdjacent_DamageCalc(Character* c, Enemy* e, int HitCount,
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

    float Ult_DamageCalc(Character* c, Enemy* e, int HitCount,
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

    float UltAdjacent_DamageCalc(Character* c, Enemy* e, int HitCount,
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
    
    float FollowUp_DamageCalc(Character* c, Enemy* e, int HitCount,
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;

    float Basic_HitCount(int hitCount);
};
