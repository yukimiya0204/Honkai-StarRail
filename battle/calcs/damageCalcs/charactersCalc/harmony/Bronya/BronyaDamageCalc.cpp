#include "BronyaDamageCalc.h"
#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"

BronyaDamageCalc::BronyaDamageCalc() {}
BronyaDamageCalc::~BronyaDamageCalc() {}

void BronyaDamageCalc::SetTable(void* table)
{
    mTable = static_cast<BronyaTables*>(table);
}

float BronyaDamageCalc::Damage(Character* c, Enemy* e, AttackType type,
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{

	switch(type)
	{
		case Basic:
		case EnhancedBasic:
			return Basic_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		default:
			return 0.0f;
	}
}

float BronyaDamageCalc::Basic_DamageCalc(Character* c, Enemy* e,
	int HitCount,
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
	(
				BaseDmg_calc(c->status.RealAtk, mTable->Bronya_BasicTrajectoryTable.Get(), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Fire_DMG_Boost, c->status.Fire_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Fire_RES, c->status.Fire_RES_PEN),
                DMGTaken_calc(c->status.Fire_DMG_Taken, c->status.Follow_DMG_Taken),
                DMG_Mitigation_Multiplier(c->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
	);
	return dmg;
}
