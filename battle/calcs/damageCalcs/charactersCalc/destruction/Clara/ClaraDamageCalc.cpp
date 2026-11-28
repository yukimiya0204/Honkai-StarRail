#include "ClaraDamageCalc.h"
#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"

ClaraDamageCalc::ClaraDamageCalc() {}
ClaraDamageCalc::~ClaraDamageCalc() {}

void ClaraDamageCalc::SetTable(void* table)
{
    mTable = static_cast<ClaraTables*>(table);
}

float ClaraDamageCalc::Damage(Character* c, Enemy* e,
	AttackType type, int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{

	switch(type)
	{
        case Basic: return Basic_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
        case Skill: return Skill_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
        case EnhancedSkill: return EnhancedSkill_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
        case FollowUp: return FollowUp_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
        case EnhancedFollowUp: return EnhancedFollowUp_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
        case EnhancedFollowUp_Adjacent: return EnhancedFollowUpAdjacent_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		default: return 0.0f; 
	}
}

float ClaraDamageCalc::Basic_DamageCalc(Character* c, Enemy* e,
	int HitCount,
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
        (
            BaseDmg_calc(c->status.realAtk, mTable->getBasicTrajectoryMultiplier(), 0.0f),
            DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
            DamageCoefficient_calc(c->status.physical_DMG_Boost, c->status.basic_DMG_Boost),
            WeakMultiplier(c->status.weaken),
            DamageCalc_defMultiplier(e->status.Level,
            c->status.Level, e->status.realDef, 0.0f, c->status.def_Ignore),
            AttributeRes_calc(e->status.physical_RES, c->status.physical_RES_PEN),
            DMGTaken_calc(e->status.physical_DMG_Taken, c->status.basic_DMG_Taken),
            DMG_Mitigation_Multiplier(c->buffs),
            BreakMulti_calc(e->status.Toughness),
            &e->status
        );
        printf("dmg in damage calc[%.2f]\n", dmg);
	return dmg;
}

float ClaraDamageCalc::Skill_DamageCalc(Character* c, Enemy* e,
	int HitCount,
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
                (
                    BaseDmg_calc(c->status.realAtk, mTable->getSkillTrajectoryMultiplier(), 0.0f),
                    DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                    DamageCoefficient_calc(c->status.physical_DMG_Boost, c->status.skill_DMG_Boost),
                    WeakMultiplier(c->status.weaken),
                    DamageCalc_defMultiplier(e->status.Level,
                    c->status.Level, e->status.realDef, 0.0f, c->status.def_Ignore),
                    AttributeRes_calc(e->status.physical_RES, c->status.physical_RES_PEN),
                    DMGTaken_calc(e->status.physical_DMG_Taken, c->status.skill_DMG_Taken),
                    DMG_Mitigation_Multiplier(c->buffs),
                    BreakMulti_calc(e->status.Toughness),
                    &e->status
                );
	return dmg;
}

float ClaraDamageCalc::EnhancedSkill_DamageCalc(Character* c, Enemy* e,
	int HitCount,
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
                (
                    BaseDmg_calc(c->status.realAtk, Skill_HitCount(HitCount), 0.0f),
                    DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                    DamageCoefficient_calc(c->status.physical_DMG_Boost, c->status.skill_DMG_Boost),
                    WeakMultiplier(c->status.weaken),
                    DamageCalc_defMultiplier(e->status.Level,
                    c->status.Level, e->status.realDef, 0.0f, c->status.def_Ignore),
                    AttributeRes_calc(e->status.physical_RES, c->status.physical_RES_PEN),
                    DMGTaken_calc(e->status.physical_DMG_Taken, c->status.skill_DMG_Taken),
                    DMG_Mitigation_Multiplier(c->buffs),
                    BreakMulti_calc(e->status.Toughness),
                    &e->status
                );
	return dmg;
}

float ClaraDamageCalc::FollowUp_DamageCalc(Character* c, Enemy* e,
	int HitCount,
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
        (
            BaseDmg_calc(c->status.realAtk, mTable->getFollowUpTrajectoryMultiplier(), 0.0f),
            DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
            DamageCoefficient_calc(c->status.physical_DMG_Boost, c->status.follow_DMG_Boost),
            WeakMultiplier(c->status.weaken),
            DamageCalc_defMultiplier(e->status.Level,
            c->status.Level, e->status.realDef, 0.0f, c->status.def_Ignore),
            AttributeRes_calc(e->status.physical_RES, c->status.physical_RES_PEN),
            DMGTaken_calc(e->status.physical_DMG_Taken, c->status.follow_DMG_Taken),
            DMG_Mitigation_Multiplier(c->buffs),
            BreakMulti_calc(e->status.Toughness),
            &e->status
        );
	return dmg;
}

float ClaraDamageCalc::EnhancedFollowUp_DamageCalc(Character* c, Enemy* e,
	int HitCount,
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
        (
            BaseDmg_calc(c->status.realAtk, mTable->getUltSvargTrajectoryMultiplier(), 0.0f),
            DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
            DamageCoefficient_calc(c->status.physical_DMG_Boost, c->status.follow_DMG_Boost),
            WeakMultiplier(c->status.weaken),
            DamageCalc_defMultiplier(e->status.Level,
            c->status.Level, e->status.realDef, 0.0f, c->status.def_Ignore),
            AttributeRes_calc(e->status.physical_RES, c->status.physical_RES_PEN),
            DMGTaken_calc(e->status.physical_DMG_Taken, c->status.follow_DMG_Taken),
            DMG_Mitigation_Multiplier(c->buffs),
            BreakMulti_calc(e->status.Toughness),
            &e->status
        );
	counterAdjacent = dmg * 0.5f;
	return dmg;
}

float ClaraDamageCalc::EnhancedFollowUpAdjacent_DamageCalc(Character* c, Enemy* e,
	int HitCount,
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	return counterAdjacent;
}


float ClaraDamageCalc::Skill_HitCount(int hitCount)
{
    switch(hitCount)
	{
		case 0:
		case 1:
		case 2:
		case 3:
			return mTable->getSkillTrajectoryMultiplier() * 0.25f;
		default:
			return 0.0f;
	}
}