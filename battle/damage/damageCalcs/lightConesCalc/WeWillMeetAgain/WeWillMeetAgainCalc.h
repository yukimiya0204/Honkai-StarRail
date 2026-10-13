#pragma once

#include "../../../DamageCalc.h"
#include "../../../../../common/tables/trajectoryTables/abundance/BailuTables/BailuTables.h"

class WeWillMeetAgainDamageCalc : public DamageCalc {
public:
    WeWillMeetAgainDamageCalc();
    virtual ~WeWillMeetAgainDamageCalc();

    WeWillMeetAgainTables mTable; 

    float Damage(
        Character* c,
        Enemy* e,
        AttackType type,
        int HitCount,
        bool isCrit, float parameter1, float parameter2,
        BattleContext& ctx) override;
private:

    float Basic_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
};