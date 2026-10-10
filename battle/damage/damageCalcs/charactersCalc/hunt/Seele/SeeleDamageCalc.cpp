#include "SeeleDamageCalc.h"
#include "../../../../../../character/characters/hunt/Seele/Seele.h"

SeeleDamageCalc::SeeleDamageCalc() {}
SeeleDamageCalc::~SeeleDamageCalc() {}

float SeeleDamageCalc::Damage(Character* c, Enemy* e, AttackType type, 
	 int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	switch(type)
	{
		case Basic: return Basic_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Skill: return Skill_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case EnhancedSkill: return EnhancedSkill_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Ultimate: return Ult_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case FollowUp: return FollowUp_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		default: return 0.0f;
	}
}

float SeeleDamageCalc::Basic_DamageCalc(Character* c, Enemy* e, 
	int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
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
                &e->getStatus()
            );
    return dmg;
}

float SeeleDamageCalc::Skill_DamageCalc(Character* c, Enemy* e, int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, Skill_HitCount(HitCount), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Quantum_DMG_Boost, c->status.Skill_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Quantum_RES, c->status.Quantum_RES_PEN),
                DMGTaken_calc(c->status.Quantum_DMG_Taken, c->status.Skill_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->getStatus()
            );
    return dmg;
}

float SeeleDamageCalc::Ult_DamageCalc(Character* c, Enemy* e, 
	int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	Seele* seele = static_cast<Seele*>(c);
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, Seele_UltTrajectoryTable.Get(), BaseDmg_Additive_calc(seele, ctx, e, "ult")),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Quantum_DMG_Boost, c->status.Ult_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Quantum_RES, c->status.Quantum_RES_PEN),
                DMGTaken_calc(c->status.Quantum_DMG_Taken, c->status.Ult_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->getStatus()
            );
    return dmg;
}

float SeeleDamageCalc::EnhancedSkill_DamageCalc(Character* c, Enemy* e,
	int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	
}

float SeeleDamageCalc::FollowUp_DamageCalc(Character* c, Enemy* e,
	int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{

}

float SeeleDamageCalc::Basic_HitCount(int hitCount)
{
	switch(hitCount)
	{
		case 0:
			return mTable.Seele_BasicTrajectoryTable.Get() * 0.30f;
		case 1:
			return mTable.Seele_BasicTrajectoryTable.Get() * 0.70f;
		default:
			return 0.0f;
	}
}

float SeeleDamageCalc::Skill_HitCount(int hitCount)
{
	switch(hitCount)
	{
		case 0:
			return mTable.Seele_SkillTrajectoryTable.Get() * 0.20f;
		case 1:
		case 2:
			return mTable.Seele_SkillTrajectoryTable.Get() * 0.10f;
		case 3:
			return mTable.Seele_SkillTrajectoryTable.Get() * 0.60f;
		default:
			return 0.0f;
	}
}
