#pragma once
#include <vector> 
#include <string>

#include "../character/Status.h"
#include "BattleContext.h"

class Character;
class Enemy;

class Damage{
public:
    Damage();
    ~Damage();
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

    //キャラクター名によるダメージ計算
    float DamageByCharacterName_calc(const void* attacker, const void* target, std::string vector, std::string type, bool isCrit);
    float DamageByCharacter(const Character* attacker, const Enemy* target, std::string type, bool isCrit);
    float DamageByEnemy(const Enemy* attacker, const Character* target, std::string type, bool isCrit);
};
