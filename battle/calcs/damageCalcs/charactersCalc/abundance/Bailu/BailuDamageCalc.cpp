#include "BailuDamageCalc.h"

#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"


BailuDamageCalc::BailuDamageCalc() {}

BailuDamageCalc::~BailuDamageCalc() {}

void BailuDamageCalc::SetTable(void* table)
{
    mTable = static_cast<BailuTables*>(table);
}


float BailuDamageCalc::Damage(
    Character* c,
    Enemy* e,
    AttackType type,
    int HitCount,
    bool isCrit, float parameter1, float parameter2,
    BattleContext& ctx)
{
    switch(type)
    {
        case Basic: 
            return Basic_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
        default:
            return 0.0f;
    }
}

float BailuDamageCalc::Heal(Status& healer, Status& target, HealType type, float parameter1, float parameter2)
{
    switch(type)
    {
        case Skill_Heal:
            return Skill_HealCalc(healer, target, parameter1, parameter2);
        case Ultimate_Heal:
            return Ultimate_HealCalc(healer, target, parameter1, parameter2);
        case Gift1_Heal:
            return Gift1_HealCalc(healer, target, parameter1, parameter2);
        case Gift2_Heal:
            return Gift2_HealCalc(healer, target, parameter1, parameter2);
        default:
            return 0.0f;
    }
}


float BailuDamageCalc::Basic_DamageCalc(
    Character* c, Enemy* e,
    int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
    if(c->status.additionalAbility1_isOn) isCrit = true;
    float dmg = Damage_calc
    (
        BaseDmg_calc(c->status.realAtk, mTable->getBasicTrajectoryMultiplier(), 0.0f),
        DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
        DamageCoefficient_calc(c->status.lightning_DMG_Boost, c->status.basic_DMG_Boost),
        WeakMultiplier(c->status.weaken),
        DamageCalc_defMultiplier(e->status.Level,
        c->status.Level, e->status.realDef, 0.0f, c->status.def_Ignore),
        AttributeRes_calc(e->status.lightning_RES, c->status.lightning_RES_PEN),
        DMGTaken_calc(e->status.lightning_DMG_Taken, c->status.basic_DMG_Taken),
        DMG_Mitigation_Multiplier(e->buffs),
        BreakMulti_calc(e->status.Toughness),
        &e->status
    );
    return dmg;
}

float BailuDamageCalc::Skill_HealCalc(
    Status& healer, Status& target, float parameter1, float parameter2)
{
    float baseHeal = Heal_calc(healer.MaxHp, mTable->getSkillTrajectoryMultiplier(), mTable->getSkillValueTrajectoryMultiplier());
    float healMultiplier = HealMultiplier_calc(healer.outGoingHealingBoost, target.inComingHealingBoost, target.inComingHealingReduction);
    return baseHeal * healMultiplier;
}

float BailuDamageCalc::Ultimate_HealCalc(
    Status& healer, Status& target, float parameter1, float parameter2)
{
    float baseHeal = Heal_calc(healer.MaxHp, mTable->getUltTrajectoryMultiplier(), mTable->getUltValueTrajectoryMultiplier());
    float healMultiplier = HealMultiplier_calc(healer.outGoingHealingBoost, target.inComingHealingBoost, target.inComingHealingReduction);
    return baseHeal * healMultiplier;
}

float BailuDamageCalc::Gift1_HealCalc(
    Status& healer, Status& target, float parameter1, float parameter2)
{
    float baseHeal = Heal_calc(healer.MaxHp, mTable->getFollowUpTrajectoryMultiplier(), mTable->getGiftValueTrajectoryMultiplier());
    float healMultiplier = HealMultiplier_calc(healer.outGoingHealingBoost, target.inComingHealingBoost, target.inComingHealingReduction);
    return baseHeal * healMultiplier;
}

float BailuDamageCalc::Gift2_HealCalc(
    Status& healer, Status& target, float parameter1, float parameter2)
{
    float baseHeal = Heal_calc(healer.MaxHp, mTable->getGiftForDeathTrajectoryMultiplier(), mTable->getGiftForDeathValueTrajectoryMultiplier());
    float healMultiplier = HealMultiplier_calc(healer.outGoingHealingBoost, target.inComingHealingBoost, target.inComingHealingReduction);
    return baseHeal * healMultiplier;
}

