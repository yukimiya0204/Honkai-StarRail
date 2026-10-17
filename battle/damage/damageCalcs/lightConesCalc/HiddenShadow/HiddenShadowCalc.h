#pragma once

#include "../../../DamageCalc.h"
#include "../../../../../common/parameters/lightconeParameters/nihility/hiddenShadowTables/HiddenShadowTables.h"

class HiddenShadowDamageCalc : public DamageCalc {
public:
    HiddenShadowDamageCalc();
    virtual ~HiddenShadowDamageCalc();

    HiddenShadowTables mTable; 
    

    float Damage(
        Character* c,
        Enemy* e,
        AttackType type,
        int HitCount,
        bool isCrit, float parameter1, float parameter2,
        BattleContext& ctx) override;
private:

    float Additional1_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
};