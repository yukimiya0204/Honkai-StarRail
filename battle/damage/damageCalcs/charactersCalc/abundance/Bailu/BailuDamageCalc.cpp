#include "BailuDamageCalc.h"


BailuDamageCalc::BailuDamageCalc() {}

BailuDamageCalc::~BailuDamageCalc() {}

float BailuDamageCalc::Damage(
    const Status& attacker, 
    const Status& target, 
    AttackType type,
    CharacterID characterId,
    EnemyID enemyId,
    Unit_ID enemy_id,
    std::vector<BuffEntry>& buffs,
    int HitCount,
    bool isCrit,
    BattleContext& ctx)
{
    Status trajectoryStatus = attacker;
    mTable.Inititalize(&trajectoryStatus);
    switch(type)
    {
        case Basic: 
            return Basic_DamageCalc(attacker, target, characterId, enemyId, enemy_id, buffs, HitCount, isCrit, ctx);
        default:
            return 0.0f;
    }
}


float BailuDamageCalc::Basic_DamageCalc(const Status& attacker, const Status& target,
    CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
    std::vector<BuffEntry>& buffs, int HitCount, 
    bool isCrit, BattleContext& ctx)
{
    float dmg = Damage_calc
    (
        BaseDmg_calc(attacker.RealAtk, mTable.Bailu_BasicTrajectoryTable.Get(), 0.0f),
        DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
        DamageCoefficient_calc(attacker.Lightning_DMG_Boost, attacker.Basic_DMG_Boost),
        WeakMultiplier(attacker.Weaken),
        DamageCalc_defMultiplier(target.Level,
        attacker.Level, target.RealDef, 0.0f, attacker.def_Ignore),
        AttributeRes_calc(target.Lightning_RES, attacker.Lightning_RES_PEN),
        DMGTaken_calc(target.Lightning_DMG_Taken, attacker.Basic_DMG_Taken),
        DMG_Mitigation_Multiplier(buffs),
        BreakMulti_calc(target.Toughness),
        &target
    );
    return dmg;
}
