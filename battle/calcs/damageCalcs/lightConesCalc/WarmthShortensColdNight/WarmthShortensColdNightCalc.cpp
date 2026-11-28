#include "WarmthShortesColdNightClac.h"
WarmthShortensColdNightCalc::WarmthShortensColdNightCalc()
{
}

WarmthShortensColdNightCalc::~WarmthShortensColdNightCalc()
{
}

float WarmthShortensColdNightCalc::Heal(
    Status& healer, 
    Status& target,
    HealType type,
    float parameter1,
    float parameter2
)
{
    switch(type)
    {
    case Basic_Heal: return Basic_HealCalc(healer, target, parameter1, parameter2);
    case Skill_Heal: return Skill_HealCalc(healer, target, parameter1, parameter2);
    default: return 0.0f;
    }
}

float WarmthShortensColdNightCalc::Basic_HealCalc(
    Status& healer,
    Status& target,
    float parameter1, float paramter2
)
{
    float baseHeal = Heal_calc(healer.MaxHp, mTable.getHealRateTables(), 0.0f);
    float healMultiplier = HealMultiplier_calc(healer.outGoingHealingBoost, target.inComingHealingBoost, target.inComingHealingReduction);
    return baseHeal * healMultiplier;

}


float WarmthShortensColdNightCalc::Skill_HealCalc(
    Status& healer,
    Status& target,
    float parameter1, float paramter2
)
{
    float baseHeal = Heal_calc(healer.MaxHp, mTable.getHealRateTables(), 0.0f);
    float healMultiplier = HealMultiplier_calc(healer.outGoingHealingBoost, target.inComingHealingBoost, target.inComingHealingReduction);
    return baseHeal * healMultiplier;

}


