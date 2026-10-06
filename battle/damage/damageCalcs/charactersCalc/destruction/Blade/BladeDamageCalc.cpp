#include "BladeDamageCalc.h"
#include "../../../../../../character/characters/destruction/blade/Blade.h"

BladeDamageCalc::BladeDamageCalc() {}
BladeDamageCalc::~BladeDamageCalc() {}

float BladeDamageCalc::Damage(const Status& attacker, const Status& target, 
    AttackType type, CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
    std::vector<BuffEntry>& buffs, int HitCount, 
    bool isCrit, BattleContext& ctx)
{
	Status trajectoryStatus = attacker;
	mTable.Inititalize(&trajectoryStatus);
	switch(type)
	{
		case Basic:
            return Basic_DamageCalc(attacker, target, characterId, enemyId, enemy_id,buffs, HitCount, isCrit, ctx);
		case EnhancedBasic: 
            return EnhancedBasic_DamageCalc(attacker, target, characterId, enemyId, enemy_id, buffs, HitCount, isCrit, ctx);
		case EnhancedBasic_Adjacent:
            return EnhancedBasicAdjacent_DamageCalc(attacker, target, characterId, enemyId, enemy_id, buffs, HitCount, isCrit, ctx);
        case Ultimate:
            return Ult_DamageCalc(attacker, target, characterId, enemyId, enemy_id, buffs, HitCount, isCrit, ctx);
		case Ultimate_Adjacent:
            return UltAdjacent_DamageCalc(attacker, target, characterId, enemyId, enemy_id, buffs, HitCount, isCrit, ctx);
        case FollowUp:
            return FollowUp_DamageCalc(attacker, target, characterId, enemyId, enemy_id, buffs, HitCount, isCrit, ctx);
		default: return 0.0f;
	}
}


float BladeDamageCalc::Basic_DamageCalc(
    const Status& attacker, const Status& target, 
    CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
    std::vector<BuffEntry>& buffs, int HitCount, 
    bool isCrit, BattleContext& ctx)
{
    float dmg = Damage_calc
    (
        BaseDmg_calc(attacker.MaxHp, mTable.Blade_BasicTrajectoryTable.Get(), 0.0f),
        DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
        DamageCoefficient_calc(attacker.Fire_DMG_Boost, attacker.Basic_DMG_Boost),
        WeakMultiplier(attacker.Weaken),
        DamageCalc_defMultiplier(target.Level,
        attacker.Level, target.Def, 0.0f, attacker.def_Ignore),
        AttributeRes_calc(target.Fire_RES, attacker.Fire_RES_PEN),
        DMGTaken_calc(attacker.Fire_DMG_Taken, attacker.Basic_DMG_Taken),
        DMG_Mitigation_Multiplier(buffs),
        BreakMulti_calc(target.Toughness),
        &target
    );
    return dmg;
}

float BladeDamageCalc::EnhancedBasic_DamageCalc(
    const Status& attacker, const Status& target, 
    CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
    std::vector<BuffEntry>& buffs, int HitCount, 
    bool isCrit, BattleContext& ctx)
{
    float dmg = Damage_calc
    (
        BaseDmg_calc(attacker.MaxHp, mTable.Blade_EnhancedBasicTrajectoryTable.Get(), 0.0f),
        DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
        DamageCoefficient_calc(attacker.Fire_DMG_Boost, attacker.Ult_DMG_Boost),
        WeakMultiplier(attacker.Weaken),
        DamageCalc_defMultiplier(target.Level,
        attacker.Level,  target.Def, 0.0f, attacker.def_Ignore),
        AttributeRes_calc(target.Fire_RES, attacker.Fire_RES_PEN),
        DMGTaken_calc(attacker.Fire_DMG_Taken, attacker.Ult_DMG_Taken),
        DMG_Mitigation_Multiplier(buffs),
        BreakMulti_calc(target.Toughness),
        &target
    );
    return dmg;
}

float BladeDamageCalc::EnhancedBasicAdjacent_DamageCalc(
    const Status& attacker, const Status& target, 
    CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
    std::vector<BuffEntry>& buffs, int HitCount, 
    bool isCrit, BattleContext& ctx)
{
    float dmg = Damage_calc
                (
                    BaseDmg_calc(attacker.MaxHp, mTable.Blade_EnhancedBasicAdjacentTrajectoryTable.Get(), 0.0f),
                    DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
                    DamageCoefficient_calc(attacker.Fire_DMG_Boost, attacker.Ult_DMG_Boost),
                    WeakMultiplier(attacker.Weaken),
                    DamageCalc_defMultiplier(target.Level,
                    attacker.Level,  target.Def, 0.0f, attacker.def_Ignore),
                    AttributeRes_calc(target.Fire_RES, attacker.Fire_RES_PEN),
                    DMGTaken_calc(attacker.Fire_DMG_Taken, attacker.Ult_DMG_Taken),
                    DMG_Mitigation_Multiplier(buffs),
                    BreakMulti_calc(target.Toughness),
                    &target
                );
    return dmg;
}

float BladeDamageCalc::Ult_DamageCalc(
    const Status& attacker, const Status& target, 
    CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
    std::vector<BuffEntry>& buffs, int HitCount, 
    bool isCrit, BattleContext& ctx)
{
    Character* c = ctx.getCharacterById(CHARACTER_ID_BLADE);
    Blade* blade = static_cast<Blade*>(c);

    Enemy* enemy= ctx.getEnemyByName(target.name, enemy_id);


    float dmg = Damage_calc
        (
            BaseDmg_calc(attacker.MaxHp, mTable.Blade_UltTrajectoryTable.Get(), BaseDmg_Additive_calc(blade, ctx, enemy, "ult"))
            + BaseDmg_calc(blade->ultHpAmount, mTable.Blade_UltHpTotalTrajectoryTable.Get(), BaseDmg_Additive_calc(blade, ctx, enemy, "ult")),
            DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
            DamageCoefficient_calc(attacker.Fire_DMG_Boost, attacker.Ult_DMG_Boost),
            WeakMultiplier(attacker.Weaken),
            DamageCalc_defMultiplier(target.Level,
            attacker.Level,  target.Def, 0.0f, attacker.def_Ignore),
            AttributeRes_calc(target.Fire_RES, attacker.Fire_RES_PEN),
            DMGTaken_calc(attacker.Fire_DMG_Taken, attacker.Ult_DMG_Taken),
            DMG_Mitigation_Multiplier(buffs),
            BreakMulti_calc(target.Toughness),
            &target
        );
    return dmg;
}

float BladeDamageCalc::UltAdjacent_DamageCalc(
    const Status& attacker, const Status& target, 
    CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
    std::vector<BuffEntry>& buffs, int HitCount, 
    bool isCrit, BattleContext& ctx)
{

    Character* c = ctx.getCharacterById(CHARACTER_ID_BLADE);
    Blade* blade = static_cast<Blade*>(c);

    Enemy* enemy= ctx.getEnemyByName(target.name, enemy_id);

    float dmg = Damage_calc
    (
                BaseDmg_calc(attacker.MaxHp, mTable.Blade_UltAdjacentTrajectoryTable.Get(), BaseDmg_Additive_calc(blade, ctx, enemy, "ult"))
                + BaseDmg_calc(blade->ultHpAmount, 0.0f, BaseDmg_Additive_calc(blade, ctx, enemy, "ult")),
                DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
                DamageCoefficient_calc(attacker.Fire_DMG_Boost, attacker.Ult_DMG_Boost),
                WeakMultiplier(attacker.Weaken),
                DamageCalc_defMultiplier(target.Level,
                attacker.Level,  target.Def, 0.0f, attacker.def_Ignore),
                AttributeRes_calc(target.Fire_RES, attacker.Fire_RES_PEN),
                DMGTaken_calc(attacker.Fire_DMG_Taken, attacker.Ult_DMG_Taken),
                DMG_Mitigation_Multiplier(buffs),
                BreakMulti_calc(target.Toughness),
                &target
            );
    return dmg;
}

float BladeDamageCalc::FollowUp_DamageCalc(
    const Status& attacker, const Status& target, 
    CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
    std::vector<BuffEntry>& buffs, int HitCount, 
    bool isCrit, BattleContext& ctx)
{
    float dmg = Damage_calc
                (
                    BaseDmg_calc(attacker.MaxHp, mTable.Blade_FollowUpTrajectoryTable.Get(), 0.0f),
                    DamageCalc_critMultiplier(isCrit, attacker.CritDmg),
                    DamageCoefficient_calc(attacker.Fire_DMG_Boost, attacker.Basic_DMG_Boost),
                    WeakMultiplier(attacker.Weaken),
                    DamageCalc_defMultiplier(target.Level,
                    attacker.Level, target.Def, 0.0f, attacker.def_Ignore),
                    AttributeRes_calc(target.Fire_RES, attacker.Fire_RES_PEN),
                    DMGTaken_calc(attacker.Fire_DMG_Taken, attacker.Basic_DMG_Taken),
                    DMG_Mitigation_Multiplier(buffs),
                    BreakMulti_calc(target.Toughness),
                    &target
                );
    return dmg;
}