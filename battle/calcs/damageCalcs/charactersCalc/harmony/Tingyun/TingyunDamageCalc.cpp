#include "TingyunDamageCalc.h"
#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"

TingyunDamageCalc::TingyunDamageCalc() {}
TingyunDamageCalc::~TingyunDamageCalc() {}

void TingyunDamageCalc::SetTable(void* table)
{
    mTable = static_cast<TingyunTables*>(table);
}

float TingyunDamageCalc::Damage(Character* c, Enemy* e, AttackType type,
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{

	switch(type)
	{
		case Basic: return Basic_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Additional1: return Additional1_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		default: return 0.0f;
	}
}

float TingyunDamageCalc::Basic_DamageCalc(Character* c, Enemy* e,
	int HitCount,
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, mTable->Tingyun_BasicTrajectoryTable.Get(), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Lightning_DMG_Boost, c->status.Basic_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Lightning_RES, c->status.Lightning_RES_PEN),
                DMGTaken_calc(c->status.Lightning_DMG_Taken, c->status.Basic_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
    return dmg;
}


float TingyunDamageCalc::Additional1_DamageCalc(Character* c, Enemy* e,
	int HitCount,
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, mTable->Tingyun_GiftTrajectoryTable.Get(), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Lightning_DMG_Boost, c->status.Additional_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level,  e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Lightning_RES, c->status.Lightning_RES_PEN),
                DMGTaken_calc(c->status.Lightning_DMG_Taken, c->status.Additional_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
    return dmg;
}

float TingyunDamageCalc::Basic_HitCount(int hitCount)
{
	switch(hitCount)
	{
		case 0:
			return mTable->Tingyun_BasicTrajectoryTable.Get() * 0.30f;
		case 1:
			return mTable->Tingyun_BasicTrajectoryTable.Get() * 0.70f;
		default:
			return 0.0f;
	}
}
