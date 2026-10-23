#include "KafkaDamageCalc.h"
#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"

KafkaDamageCalc::KafkaDamageCalc() {}
KafkaDamageCalc::~KafkaDamageCalc() {}

void KafkaDamageCalc::SetTable(void* table)
{
    mTable = static_cast<KafkaTables*>(table);
}

float KafkaDamageCalc::Damage(Character* c, Enemy* e, AttackType type, 
	int HitCount, bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{

	switch(type)
	{
		case Basic: return Basic_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Skill: return Skill_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Skill_Adjacent: return SkillAdjacent_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case Ultimate: return Ult_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		case FollowUp: return FollowUp_DamageCalc(c, e, HitCount, isCrit, parameter1, parameter2, ctx);
		default: return 0.0f;
	}
}

float KafkaDamageCalc::Basic_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, Basic_HitCount(HitCount), 0),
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

float KafkaDamageCalc::Skill_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, Skill_HitCount(HitCount), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Lightning_DMG_Boost, c->status.Skill_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Lightning_RES, c->status.Lightning_RES_PEN),
                DMGTaken_calc(c->status.Lightning_DMG_Taken, c->status.Skill_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
    return dmg;
}

float KafkaDamageCalc::SkillAdjacent_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
                (
                    BaseDmg_calc(c->status.RealAtk, mTable->Kafka_SkillAdjacentTrajectoryTable.Get(), 0),
                    DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                    DamageCoefficient_calc(c->status.Lightning_DMG_Boost, c->status.Skill_DMG_Boost),
                    WeakMultiplier(c->status.Weaken),
                    DamageCalc_defMultiplier(e->status.Level,
                    c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                    AttributeRes_calc(e->status.Lightning_RES, c->status.Lightning_RES_PEN),
                    DMGTaken_calc(c->status.Lightning_DMG_Taken, c->status.Skill_DMG_Taken),
                    DMG_Mitigation_Multiplier(e->buffs),
                    BreakMulti_calc(e->status.Toughness),
                    &e->status
                );
    return dmg;
}

float KafkaDamageCalc::Ult_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, mTable->Kafka_UltTrajectoryTable.Get(), BaseDmg_Additive_calc(c, ctx, e, "ult")),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Lightning_DMG_Boost, c->status.Ult_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level,  e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Lightning_RES, c->status.Lightning_RES_PEN),
                DMGTaken_calc(c->status.Lightning_DMG_Taken, c->status.Ult_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
    return dmg;
}

float KafkaDamageCalc::FollowUp_DamageCalc(Character* c, Enemy* e, 
	int HitCount, 
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx)
{
	float dmg = Damage_calc
            (
                BaseDmg_calc(c->status.RealAtk, FollowUp_HitCount(HitCount), 0),
                DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                DamageCoefficient_calc(c->status.Lightning_DMG_Boost, c->status.Follow_DMG_Boost),
                WeakMultiplier(c->status.Weaken),
                DamageCalc_defMultiplier(e->status.Level,
                c->status.Level, e->status.Def, 0.0f, c->status.def_Ignore),
                AttributeRes_calc(e->status.Lightning_RES, c->status.Lightning_RES_PEN),
                DMGTaken_calc(c->status.Lightning_DMG_Taken, c->status.Follow_DMG_Taken),
                DMG_Mitigation_Multiplier(e->buffs),
                BreakMulti_calc(e->status.Toughness),
                &e->status
            );
    return dmg;
}

float KafkaDamageCalc::Basic_HitCount(int hitCount)
{
	switch(hitCount)
	{
		case 0:
		case 1:
			return mTable->Kafka_BasicTrajectoryTable.Get() * 0.50f;
		default:
			return 0.0f;
	}
}

float KafkaDamageCalc::Skill_HitCount(int hitCount)
{
    switch(hitCount)
    {
        case 0:
            return mTable->Kafka_SkillTrajectoryTable.Get() * 0.20f;
        case 1:
            return mTable->Kafka_SkillTrajectoryTable.Get() * 0.30f;
		case 2:
			return mTable->Kafka_SkillTrajectoryTable.Get() * 0.50f;
        default:
            return 0.0f;
    }
}

float KafkaDamageCalc::FollowUp_HitCount(int hitCount)
{
    switch(hitCount)
    {
        case 0:
        case 1:
        case 2:
		case 3:
		case 4:
			return mTable->Kafka_GiftTrajectoryTable.Get() * 0.15f;
		case 5:
			return mTable->Kafka_GiftTrajectoryTable.Get() * 0.25f;
        default:
            return 0.0f;
    }
}
