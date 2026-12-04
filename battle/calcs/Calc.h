#pragma once
#include <vector> 
#include <string>
#include <functional>
#include <variant>
#include "..\BattleContext.h"
#include "..\..\character\Character.h"
#include "..\..\enemy\Enemy.h"
//@class : Calc :
//
//@class : detail
// @@
//
//@class public
// @func : SetTable
// @func : Damage
// @func : EnemyDamage
// @func : Heal
// @func : Heal_calc
// @func : HealMultiplier_calc
// @func : EP_calc
// @func : CalcToughnessBreak
// @func : AggroCalc
// @func : AggroChanceCalc
// @func : AggroTargetSelect
// @func : DebuffHitRate_calc
// @func : ShieldValue_calc
// @func : DamageCalc_defMultiplier
// @func : DamageCalc_critMultiplier
// @func : BaseDmg_calc
// @func : BaseDmg_Additive_calc
// @func : WeakMultiplier
// @func : DamageCoefficient_calc
// @func : AttributeRes_calc
// @func : DMGTaken_calc
// @func : DMG_Mitigation_Multiplier
// @func : BreakMulti_calc
// @func : Damage_calc
// @func : Sustain_calc
// @func : ToughnessMultiplier_calc
// @func : Basic_DamageCalc
// @func : BasicAdjacent_DamageCalc
// @func : EnhancedBasic_DamageCalc
// @func : EnhancedBasicAdjacent_DamageCalc
// @func : Skill_DamageCalc
// @func : SkillAdjacent_DamageCalc
// @func : EnhancedSkill_DamageCalc
// @func : EnhancedSkillAdjacent_DamageCalc
// @func : Ult_DamageCalc
// @func : UltAdjacent_DamageCalc
// @func : EnhancedUlt_DamageCalc
// @func : EnhancedUltAdjacent_DamageCalc
// @func : FollowUp_DamageCalc
// @func : FollowUpAdjacent_DamageCalc
// @func : EnhancedFollowUp_DamageCalc
// @func : EnhancedFollowUpAdjacent_DamageCalc
// @func : Additional1_DamageCalc
// @func : Additional2_DamageCalc
// @func : Additional3_DamageCalc
// @func : EnhancedAdditional1_DamageCalc
// @func : EnhancedAdditional2_DamageCalc
// @func : EnhancedAdditional3_DamageCalc
// @func : Basic_HealCalc
// @func : EnhancedBasic_HealCalc
// @func : Skill_HealCalc
// @func : EnhancedSkill_HealCalc
// @func : Ultimate_HealCalc
// @func : EnhancedUltimate_HealCalc
// @func : Gift1_HealCalc
// @func : Gift1Adjacent_HealCalc
// @func : Gift2_HealCalc
// @func : Gift2Adjacent_HealCalc

class Calc{
public:
    Calc();
    ~Calc();
    virtual void SetTable(void* table){};

    //キャラクターによるダメージ計算
    virtual float Damage(
        Character* c,
        Enemy* e,
        AttackType type,
        int HitCount,
        bool isCrit,
        float parameter1,
        float parameter2,
        BattleContext& ctx) {return 0.0f;};
    //敵によるダメージ計算
    virtual float EnemyDamage(
        Character* c,
        Enemy* e,
        ActType type,
        int HitCount,
        bool isCrit,
        float parameter1,
        float parameter2,
        BattleContext& ctx) {return 0.0f;};
    virtual float Heal(
        Status& healer, 
        Status& target,
        HealType type,
        float parameter1,
        float parameter2
    ){ return 0.0f; };

    //回復量計算
    float Heal_calc(const float baseHeal, const float healingBoost, const float additive);
    float HealMultiplier_calc(const float outGoingHealingBoost, const float inComingHealingBoost, const float inComingHealingReduction);

    //EP計算
    float EP_calc(const float baseEP, const float regene);

    //靭性値減少量計算
    float CalcToughnessBreak(const float baseToughness, 
        const float additiveToughness, const float toughnessReductionIncrease,
        const float weaknessBreakEfficiency, const float toughnessVulnerability, const float abilityMultiplier);

    //アグロ値の計算
    float AggroCalc(const float baseAggro, const float aggroModifier);
    //アグロの確率の計算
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
    //防御補正を計算                                                         
    float DamageCalc_defMultiplier(const int target_lv,
    const int attacker_lv, const float real_Def, const float def_Debuff, const float def_Ignore);
    //会心ダメージを計算                                                       
    float DamageCalc_critMultiplier(bool isCrit, float critDmg);
    //ダメージ基礎値                                                         
    float BaseDmg_calc(const int referStatus,
        const float trajectoryMagnification, const float addedDamage);

    //ダメージ基礎値のダメージ加算
    float BaseDmg_Additive_calc(Character* character, BattleContext& ctx, Enemy* enemy, std::string type);
    
    //弱体化
    float WeakMultiplier(const float weaken);                                
    //与ダメージ係数                                                            
    float DamageCoefficient_calc(const float element_Percent,
        const float attack_Added_Percent);
    //属性耐性係数                                                              
    float AttributeRes_calc(const float trajectoryRes, const float resPenetration);
    //被ダメージ係数                                                            
    float DMGTaken_calc( const float element_DMGTaken, const float bonus_DMGTaken);
    //DMG緩和倍率                                                              
    float DMG_Mitigation_Multiplier(const std::vector<BuffEntry>& buffs);

    //撃破係数                                                                  
    float BreakMulti_calc(const float toughness);

    //ダメージ計算(ダメージと付加ダメージ)                                                       
    float Damage_calc( const float baseDmg, const float critMulti,
        const float dmgCoefficient, const float defMulti,
        const float weakenMulti, const float attributeRes, 
        const float DMGTaken, const float DMGMigrationMulti, const float breakMulti,
        const Status* target);
    //弱点撃破による持続ダメージ
    float Sustain_calc(const float baseDmg, 
        const float additive, const float defMulti,
        const float attributeRes, const float DMGTaken, const float breakMulti);
    
    //靭性係数
    float ToughnessMultiplier_calc(const float maxToughness);


    // 最終ダメージを計算する
    //basic attack to target (main or adjacent)
    virtual float Basic_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    virtual float BasicAdjacent_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    //enhanced basic attack to target (main or adjacent)
    virtual float EnhancedBasic_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    virtual float EnhancedBasicAdjacent_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    //skill attack to target (main or adjacent)
    virtual float Skill_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    virtual float SkillAdjacent_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    //enhanced skill attack to target (main or adjacent)
    virtual float EnhancedSkill_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    virtual float EnhancedSkillAdjacent_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    //ultimate attack to target (main or adjacent)
    virtual float Ult_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    virtual float UltAdjacent_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    //enhanced ultimate attack to target (main or adjacent)
    virtual float EnhancedUlt_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    virtual float EnhancedUltAdjacent_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    //follow up attack to target (main or adjacent)
    virtual float FollowUp_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    virtual float FollowUpAdjacent_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    //enhanced follow up attack to target (main or adjacent)
    virtual float EnhancedFollowUp_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    virtual float EnhancedFollowUpAdjacent_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    //additional attack to targtet 
    virtual float Additional1_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    virtual float Additional2_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    virtual float Additional3_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    
    //enhanced additional attack to target
    virtual float EnhancedAdditional1_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    virtual float EnhancedAdditional2_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};
    virtual float EnhancedAdditional3_DamageCalc(
        Character* c,
        Enemy* e,
        int HitCount, 
        bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {return 0.0f;};


    virtual float Basic_HealCalc(
        Status& healer, 
        Status& target,
        float parameter1, float parameter2) {return 0.0f;};
    
    virtual float EnhancedBasic_HealCalc(
        Status& healer, 
        Status& target,
        float parameter1, float parameter2) {return 0.0f;};
    
    virtual float Skill_HealCalc(
        Status& healer, 
        Status& target,
        float parameter1, float parameter2) {return 0.0f;};

    virtual float EnhancedSkill_HealCalc(
        Status& healer, 
        Status& target,
        float parameter1, float parameter2) {return 0.0f;};
    
    virtual float Ultimate_HealCalc(
        Status& healer, 
        Status& target,
        float parameter1, float parameter2) {return 0.0f;};
    
    virtual float EnhancedUltimate_HealCalc(
        Status& healer, 
        Status& target,
        float parameter1, float parameter2) {return 0.0f;};
    
    virtual float Gift1_HealCalc(
        Status& applier,
        Status& target,
        float parameter1, float parameter2) {return 0.0f;};
    virtual float Gift1Adjacent_HealCalc(
        Status& applier,
        Status& target,
        float parameter1, float parameter2) {return 0.0f;};

    virtual float Gift2_HealCalc(
        Status& applier,
        Status& target,
        float parameter1, float parameter2) {return 0.0f;};

    virtual float Gift2Adjacent_HealCalc(
        Status& applier,
        Status& target,
        float parameter1, float parameter2) {return 0.0f;};
};
