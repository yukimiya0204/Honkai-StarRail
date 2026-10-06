#include "ClaraDamageCalc.h"

ClaraDamageCalc::ClaraDamageCalc() {}
ClaraDamageCalc::~ClaraDamageCalc() {}

float ClaraDamageCalc::Damage(const Status& attacker, const Status& target, 
	AttackType type, CharacterID characterID, EnemyID enemyID, Unit_ID enemy_id,
	std::vector<BuffEntry>& buffs, int HitCount, 
	bool isCrit, BattleContext& ctx)
{
	Status trajectoryStatus = attacker;
	mTable.Inititalize(&trajectoryStatus);

	switch(type)
	{
		case Basic: return Basic_DamageCalc(attacker, target, characterID, enemyID, enemy_id, buffs, HitCount, isCrit, ctx);
		case Skill: return Skill_DamageCalc(attacker, target, characterID, enemyID, enemy_id, buffs, HitCount, isCrit, ctx);
		case FollowUp: return FollowUp_DamageCalc(attacker, target, characterID, enemyID, enemy_id, buffs, HitCount, isCrit, ctx);
		case EnhancedFollowUp: return EnhancedFollowUp_DamageCalc(attacker, target, characterID, enemyID, enemy_id, buffs, HitCount, isCrit, ctx);
		case EnhancedFollowUp_Adjacent: return EnhancedFollowUpAdjacent_DamageCalc(attacker, target, characterID, enemyID, enemy_id, buffs, HitCount, isCrit, ctx);
		default: return 0.0f;
	}
}

float ClaraDamageCalc::Basic_DamageCalc(const Status& attacker, const Status& target,
	CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id, 
	std::vector<BuffEntry>& buffs, int HitCount,
	bool isCrit, BattleContext& ctx)
{
	float dmg = Damage_calc
        (
            BaseDmg_calc(attacker.RealAtk, mTable.Clara_BasicTrajectoryTable.Get(), 0.0f),
            DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
            DamageCoefficient_calc(attacker.Physical_DMG_Boost, attacker.Basic_DMG_Boost),
            WeakMultiplier(attacker.Weaken),
            DamageCalc_defMultiplier(target.Level,
            attacker.Level, target.RealDef, 0.0f, attacker.def_Ignore),
            AttributeRes_calc(target.Physical_RES, attacker.Physical_RES_PEN),
            DMGTaken_calc(target.Physical_DMG_Taken, attacker.Basic_DMG_Taken),
            DMG_Mitigation_Multiplier(buffs),
            BreakMulti_calc(target.Toughness),
            &target
        );
	return dmg;
}

float ClaraDamageCalc::Skill_DamageCalc(const Status& attacker, const Status& target,
	CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id, 
	std::vector<BuffEntry>& buffs, int HitCount,
	bool isCrit, BattleContext& ctx)
{
	float dmg = Damage_calc
                (
                    BaseDmg_calc(attacker.RealAtk, mTable.Clara_SkillTrajectoryTable.Get(), 0.0f),
                    DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
                    DamageCoefficient_calc(attacker.Physical_DMG_Boost, attacker.Skill_DMG_Boost),
                    WeakMultiplier(attacker.Weaken),
                    DamageCalc_defMultiplier(target.Level,
                    attacker.Level, target.RealDef, 0.0f, attacker.def_Ignore),
                    AttributeRes_calc(target.Physical_RES, attacker.Physical_RES_PEN),
                    DMGTaken_calc(target.Physical_DMG_Taken, attacker.Skill_DMG_Taken),
                    DMG_Mitigation_Multiplier(buffs),
                    BreakMulti_calc(target.Toughness),
                    &target
                );
	return dmg;
}

float ClaraDamageCalc::FollowUp_DamageCalc(const Status& attacker, const Status& target,
	CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id, 
	std::vector<BuffEntry>& buffs, int HitCount,
	bool isCrit, BattleContext& ctx)
{
	float dmg = Damage_calc
        (
            BaseDmg_calc(attacker.RealAtk, mTable.Clara_GiftTrajectoryTable.Get(), 0.0f),
            DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
            DamageCoefficient_calc(attacker.Physical_DMG_Boost, attacker.Follow_DMG_Boost),
            WeakMultiplier(attacker.Weaken),
            DamageCalc_defMultiplier(target.Level,
            attacker.Level, target.RealDef, 0.0f, attacker.def_Ignore),
            AttributeRes_calc(target.Physical_RES, attacker.Physical_RES_PEN),
            DMGTaken_calc(target.Physical_DMG_Taken, attacker.Follow_DMG_Taken),
            DMG_Mitigation_Multiplier(buffs),
            BreakMulti_calc(target.Toughness),
            &target
        );
	return dmg;
}

float ClaraDamageCalc::EnhancedFollowUp_DamageCalc(const Status& attacker, const Status& target,
	CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id, 
	std::vector<BuffEntry>& buffs, int HitCount,
	bool isCrit, BattleContext& ctx)
{
	float dmg = Damage_calc
        (
            BaseDmg_calc(attacker.RealAtk, mTable.Clara_UltSvargTrajectoryTable.Get(), 0.0f),
            DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
            DamageCoefficient_calc(attacker.Physical_DMG_Boost, attacker.Follow_DMG_Boost),
            WeakMultiplier(attacker.Weaken),
            DamageCalc_defMultiplier(target.Level,
            attacker.Level, target.RealDef, 0.0f, attacker.def_Ignore),
            AttributeRes_calc(target.Physical_RES, attacker.Physical_RES_PEN),
            DMGTaken_calc(target.Physical_DMG_Taken, attacker.Follow_DMG_Taken),
            DMG_Mitigation_Multiplier(buffs),
            BreakMulti_calc(target.Toughness),
            &target
        );
	counterAdjacent = dmg * 0.5f;
	return dmg;
}

float ClaraDamageCalc::EnhancedFollowUpAdjacent_DamageCalc(const Status& attacker, const Status& target,
	CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id, 
	std::vector<BuffEntry>& buffs, int HitCount,
	bool isCrit, BattleContext& ctx)
{
	return counterAdjacent;
}
