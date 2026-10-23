#include "SilverWolfEnhancedDamageCalc.h"
#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"

SilverWolfEnhancedDamageCalc::SilverWolfEnhancedDamageCalc() {}
SilverWolfEnhancedDamageCalc::~SilverWolfEnhancedDamageCalc() {}

void SilverWolfEnhancedDamageCalc::SetTable(void* table)
{
    mTable = static_cast<SilverWolf_EnhancedTables*>(table);
}

float SilverWolfEnhancedDamageCalc::Damage(Character* c, Enemy* e, AttackType type, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{

	switch(type)
	{
		case Basic: return Basic_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Skill: return Skill_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Ultimate: return Ult_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		default: return 0.0f;
	}
}

float SilverWolfEnhancedDamageCalc::Basic_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, Basic_HitCount(HitCount), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Quantum_DMG_Boost, c->status.Basic_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Quantum_RES, c->status.Quantum_RES_PEN),
                DMGTaken_calc(c->status.Quantum_DMG_Taken, c->status.Basic_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
    return dmg;
}

float SilverWolfEnhancedDamageCalc::Skill_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
        (
            BaseDmg_calc(c->status.RealAtk, mTable->SilverWolf_Enhanced_SkillTrajectoryTable.Get(), 0),
            DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
            DamageCoefficient_calc(c->status.Quantum_DMG_Boost, c->status.Skill_DMG_Boost),
            WeakMultiplier(c->status.Weaken),
            DamageCalc_defMultiplier(e->status.Level,
            c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
            AttributeRes_calc(e->status.Quantum_RES, c->status.Quantum_RES_PEN),
            DMGTaken_calc(c->status.Quantum_DMG_Taken, c->status.Skill_DMG_Taken),
            DMG_Mitigation_Multiplier(e->buffs),
            BreakMulti_calc(e->status.Toughness),
            &e->status
        );
    return dmg;
}


float SilverWolfEnhancedDamageCalc::Ult_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{

	float dmg = Damage_calc
        (
            BaseDmg_calc(c->status.RealAtk, mTable->SilverWolf_Enhanced_UltTrajectoryTable.Get(), BaseDmg_Additive_calc(c, ctx, e, "ult")),
            DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
            DamageCoefficient_calc(c->status.Quantum_DMG_Boost, c->status.Ult_DMG_Boost),
            WeakMultiplier(c->status.Weaken),
            DamageCalc_defMultiplier(e->status.Level,
            c->status.Level,  e->status.Def, 0.0f, c->status.def_Ignore),
            AttributeRes_calc(e->status.Quantum_RES, c->status.Quantum_RES_PEN),
            DMGTaken_calc(c->status.Quantum_DMG_Taken, c->status.Ult_DMG_Taken),
            DMG_Mitigation_Multiplier(e->buffs),
            BreakMulti_calc(e->status.Toughness),
            &e->status
        );
    return dmg;
}

float SilverWolfEnhancedDamageCalc::Basic_HitCount(int hitCount)
{
	switch(hitCount)
	{
		case 0: 
		case 1: return mTable->SilverWolf_Enhanced_BasicTrajectoryTable.Get() * 0.25f;
		case 2: return mTable->SilverWolf_Enhanced_BasicTrajectoryTable.Get() * 0.50f;
		default: return 0.0f;
	}
}