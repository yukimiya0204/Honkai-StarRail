#include "WeWillMeetAgainCalc.h"

#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"

WeWillMeetAgainDamageCalc::WeWillMeetAgainDamageCalc()
{
}

WeWillMeetAgainDamageCalc::~WeWillMeetAgainDamageCalc()
{
}

float WeWillMeetAgainDamageCalc::Damage(
    Character* c,
    Enemy* e,
    AttackType type,
    int HitCount,
    bool isCrit, float parameter1, float parameter2,
    BattleContext& ctx)
{
    switch(type)
    {
    case Additional1: return Additional1_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
    default: return 0.0f;
    }
}

float WeWillMeetAgainDamageCalc::Additional1_DamageCalc(
    Character* c,
    Enemy* e,
    int HitCount, 
    bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
    float dmg = Damage_calc
        (
            BaseDmg_calc(c->status.RealAtk, mTable.getAdditionalDmgRateTables(), 0),
            DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
            DamageCoefficient_calc(*Status_getElementalDMGBoost(&c->status, c->element), c->status.Additional_DMG_Boost),
            WeakMultiplier(c->status.Weaken),
            DamageCalc_defMultiplier(e->status.Level,
            c->status.Level,  e->status.Def, 0.0f, c->status.def_Ignore),
            AttributeRes_calc(*Status_getElementalRES(&e->status, c->element), *Status_getElementalRESPEN(&c->status, c->element)),
            DMGTaken_calc(*Status_getElementalDMGTaken(&e->status, c->element), c->status.Additional_DMG_Taken),
            DMG_Mitigation_Multiplier(c->buffs),
            BreakMulti_calc(e->status.Toughness),
            &e->status
        );
    return dmg;
}