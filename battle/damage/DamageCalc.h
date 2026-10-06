#pragma once
#include <vector> 
#include <string>
#include <functional>
#include <variant>

#include "..\..\character\Status.h"
#include "..\BattleContext.h"

class Character;
class Enemy;

class DamageCalc{
public:
    DamageCalc();
    ~DamageCalc();

    //キャラクター名によるダメージ計算
    virtual float Damage(
        const Status& attacker, 
        const Status& target, 
        AttackType type,
        CharacterID characterId,
        EnemyID enemyId,
        Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs,
        int HitCount,
        bool isCrit,
        BattleContext& ctx) = 0;

   


    float CalcToughnessBreak(const float baseToughness, 
        const float additiveToughness, const float toughnessReductionIncrease,
        const float weaknessBreakEfficiency, const float ToughnessVulnerability, const float AbilityMultiplier);

    //アグロ値の計算
    float AggroCalc(const float baseAggro, const float aggroModifier);
    //アグロの確立の計算
    float AggroChanceCalc(const float characterAggro, const float totalAggro);
    //アグロによるキャラクターの決定関数
    float AggroTargetSelect(std::vector<Character*>& party);

    //基礎確率計算(命中率計算)
    float DebuffHitRate_calc(const float baseHitRate,
        const float effectHit, const float effectResTarget, const float debuffResTarget);

    //シールド値計算
    float ShieldValue_calc(const float baseShield, const float shieldBonus, 
        const float additiveShield, const float shieldBonusMultiplier);


protected:
    //防御補正を計算                                                            //完成
    float DamageCalc_defMultiplier(const int target_lv,
    const int attacker_lv, const float Real_Def, const float def_Debuff, const float def_Ignore);
    //会心ダメージを計算                                                        //完成
    float DamageCalc_critMultiplier(bool isCrit, float critDmg);
    //ダメージ基礎値                                                            // 一旦完成
    float BaseDmg_calc(const int referStatus,
        const float trajectoryMagnification, const float AddedDamage);

    //ダメージ基礎値　ダメージ加算
    float BaseDmg_Additive_calc(Character* character, BattleContext& ctx, Enemy* enemy, std::string type);
    
    //弱体化
    float WeakMultiplier(const float Weaken);                                 //完成 statusにweakenを追加
    //与ダメージ係数                                                            //完成
    float DamageCoefficient_calc(const float Element_Percent,
        const float Attack_Added_Percent);
    //属性耐性係数                                                              //完成
    float AttributeRes_calc(const float trajectoryRes, const float resPenetration);
    //被ダメージ係数                                                            //完成
    float DMGTaken_calc( const float Element_DMGTaken, const float bonus_DMGTaken);
    //DMG緩和倍率                                                              //完成
    float DMG_Mitigation_Multiplier(const std::vector<BuffEntry>& buffs);

    //撃破係数                                                                  
    float BreakMulti_calc(const float toughness);
    //ダメージ計算(ダメージと付加ダメージ)                                                       
    float Damage_calc( const float baseDmg, const float critMulti,
        const float dmgCoefficient, const float defMulti,
        const float WeakenMulti, const float AttributeRes, 
        const float DMGTaken, const float DMGMigrationMulti, const float breakMulti,
        const Status* target);
    //弱点撃破による持続ダメージ
    float Sustain_calc(const float baseDmg, 
        const float additive, const float defMulti,
        const float AttributeRes, const float DMGTaken, const float breakMulti);
     

    //靭性係数
    float ToughnessMultiplier_calc(const float maxToughness);


    // 最終ダメージを計算する
    //basic attack to target (main or adjacent)
    virtual float Basic_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    virtual float BasicAdjacent_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    //enhanced basic attack to target (main or adjacent)
    virtual float EnhancedBasic_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    virtual float EnhancedBasicAdjacent_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    //skill attack to target (main or adjacent)
    virtual float Skill_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    virtual float SkillAdjacent_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    //enhanced skill attack to target (main or adjacent)
    virtual float EnhancedSkill_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    virtual float EnhancedSkillAdjacent_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    //ultimate attack to target (main or adjacent)
    virtual float Ult_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    virtual float UltAdjacent_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    //enhanced ultimate attack to target (main or adjacent)
    virtual float EnhancedUlt_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    virtual float EnhancedUltAdjacent_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    //follow up attack to target (main or adjacent)
    virtual float FollowUp_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    virtual float FollowUpAdjacent_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    //enhanced follow up attack to target (main or adjacent)
    virtual float EnhancedFollowUp_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    virtual float EnhancedFollowUpAdjacent_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    //additional attack to targtet 
    virtual float Additional_DamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
    //enhanced additional attack to target
    virtual float EnhancedAdditionalDamageCalc(const Status& attacker, const Status& target, 
        CharacterID characterId, EnemyID enemyId, Unit_ID enemy_id,
        std::vector<BuffEntry>& buffs, int HitCount, 
        bool isCrit, BattleContext& ctx) {};
};
