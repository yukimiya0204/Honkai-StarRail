#include "GepardDamageCalc.h"
#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"

GepardDamageCalc::GepardDamageCalc() {}

GepardDamageCalc::~GepardDamageCalc() {}

void GepardDamageCalc::SetTable(void* table)
{
    mTable = static_cast<GepardTables*>(table);
}

float GepardDamageCalc::Damage(Character* c, Enemy* e, AttackType type, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{

	switch(type)
	{
		case Basic: return Basic_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Skill: return Skill_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
        case Additional1: return Additional1_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		default:
			return 0.0f;
	}
}

float GepardDamageCalc::Basic_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, Basic_HitCount(HitCount), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Ice_DMG_Boost, c->status.Basic_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Ice_RES, c->status.Ice_RES_PEN),
                DMGTaken_calc(c->status.Ice_DMG_Taken, c->status.Basic_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
	return dmg;
}

float GepardDamageCalc::Skill_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, Skill_HitCount(HitCount), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Ice_DMG_Boost, c->status.Basic_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Ice_RES, c->status.Ice_RES_PEN),
                DMGTaken_calc(c->status.Ice_DMG_Taken, c->status.Basic_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
	return dmg;
}

float GepardDamageCalc::Additional1_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
    float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, mTable->Gepard_SkillAdditionalDamageTrajectoryTable.Get(), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Imaginary_DMG_Boost, 0.0f),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(c->status.Imaginary_RES, e->status.Imaginary_RES_PEN),
                DMGTaken_calc(c->status.Imaginary_DMG_Taken, 0.0f),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(c->status.Toughness),
                &e->status
            );
    return dmg;
}

float GepardDamageCalc::Basic_HitCount(int hitCount)
{
	switch(hitCount)
	{
		case 0:
		case 1: return mTable->Gepard_BasicTrajectoryTable.Get() * 0.50f;
		default: return 0.0f;
	}
}

float GepardDamageCalc::Skill_HitCount(int hitCount)
{
	switch(hitCount)
	{
		case 0: return mTable->Gepard_SkillTrajectoryTable.Get() * 0.15f;
		case 1: return mTable->Gepard_SkillTrajectoryTable.Get() * 0.35f;
		case 2: return mTable->Gepard_SkillTrajectoryTable.Get() * 0.50f;
		default: return 0.0f;
	}
}
