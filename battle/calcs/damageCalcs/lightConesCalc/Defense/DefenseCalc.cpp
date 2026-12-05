#include "DefenseCalc.h"


DefenseCalc::DefenseCalc()
{
}

DefenseCalc::~DefenseCalc()
{
}

float DefenseCalc::Heal(
    Status& healer, 
    Status& target,
    HealType type,
    float parameter1,
    float parameter2
)
{
    switch(type)
    {
    case Ultimate_Heal: return Ultimate_HealCalc(healer, target, parameter1, parameter2);
    default: return 0.0f;
    }
}

float DefenseCalc::Ultimate_HealCalc(
    Status& healer,
    Status& target,
    float parameter1, float paramter2
)
{
    float baseHeal = Heal_calc(healer.MaxHp, mTable.getHpHealRateTables(), 0.0f);
    float healMultiplier = HealMultiplier_calc(healer.outGoingHealingBoost, target.inComingHealingBoost, target.inComingHealingReduction);
    return baseHeal * healMultiplier;

}



