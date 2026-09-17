#include <cstdio>
#include <stdlib.h>
#include <random>
#include <algorithm>

#include "DamageCalc.h"
#include "../common/Types.h"
#include "../character/Character.h"


Damage::Damage()
{
}

Damage::~Damage()
{
}

//------------------
//防御補正を計算
//-----------------
float Damage::DamageCalc_defMultiplier(const int target_lv,
    const int attacker_lv, const float Real_Def, const float def_Debuff, const float def_Ignore){

    //printf("[防御デバフ] : %f, [防御無視] : %f\n", def_Debuff, def_Ignore);
    //printf("target_lv = %d attacker_lv = %d\n", target_lv, attacker_lv);
        
    
    int enemydef = (DEF_REDUCTION_BASE + 10.0f * target_lv) * (1.0f - def_Debuff - def_Ignore);
    float defRate = (float)enemydef / ((float)enemydef + DEF_REDUCTION_BASE + 10 * attacker_lv);

    //float defMultiplier = (20.0f + attacker_lv) / ((target_lv + 20.0f) * std::max(0.0f, 1.0f - def_Debuff - def_Ignore) + (attacker_lv + 20));
    
    float Def = 1 - (Real_Def/ (Real_Def + 200 + 10 * attacker_lv));

    //printf("[defRate] : %f\n", 1- defRate);
    //printf("[debug]  a [defMultiplier] : %f\n", defMultiplier);
    printf("[Def] : %f\n", Def);
    return Def;
}

//--------------------
//会心ダメージを計算
//--------------------
float Damage::DamageCalc_critMultiplier(bool isCrit, float critDmg){
    
    
    if(isCrit){
        //printf("会心！！\n");
        isCrit = true;    
        return  1.0f + critDmg;
    }
    return 1.0f;
}
//----------------
//ダメージ基礎値
//----------------
float Damage::BaseDmg_calc(const int referStatus, const float trajectoryMagnification, const float AddedDamage){
    printf("[basedmg]%d * %f + %f\n", referStatus, trajectoryMagnification, AddedDamage);
    float BaseDmg = referStatus * trajectoryMagnification + AddedDamage;
    return BaseDmg;
}
//弱体化
float Damage::WeakMultiplier(const float Weaken){
    return 1.0f - Weaken;
}


//--------------------
//与ダメージ係数
//--------------------
float Damage::DamageCoefficient_calc(const float Element_Percent,
         const float Attack_Added_Percent)
{
    return 1.0f + Element_Percent + Attack_Added_Percent;    
}

//--------------
//Res Multiplier
//-------------------
float Damage::AttributeRes_calc(const float Res_Target, const float Res_Pen_Attacker){
    printf("[属性耐性係数]%f, %f\n", Res_Target, Res_Pen_Attacker);
    return 1.0f - (Res_Target - Res_Pen_Attacker);
}
//------------------------
//
//-------------------------
float Damage::DMGTaken_calc(const float Element_DMGTaken, const float bonus_DMGTaken){
    return 1.0f + Element_DMGTaken + bonus_DMGTaken;
}
//DMG減少
float Damage::DMG_Mitigation_Multiplier(const std::vector<BuffEntry>& buffs){
    float dmg_Mitigation_Multiplier = 1.0f;
    printf("[DMG_Mitigation_Multiplier] : buff loop : %zu\n", buffs.size());
    for(auto& b : buffs){
        printf("[DMG_Mitigation_Multiplier] : buff value : %f\n", b.value);
        if(b.type == BUFF_DMG_MIGRATION_UP){
            printf("発見\n");
            dmg_Mitigation_Multiplier *= (1 - b.value);
        }
        printf("dmg_Mitigation_Multiplier : %f\n",dmg_Mitigation_Multiplier);
    }
    return dmg_Mitigation_Multiplier;
}

//------------------------
//
//-------------------------
float Damage::BreakMulti_calc(const float toughness){
    float breakMulti = toughness ? 0.9f : 1.0f;
    return breakMulti;
}

//------------------------
//
//-------------------------
float Damage::Damage_calc(const float baseDmg, const float critMulti,
    const float dmgCoefficient, const float WeakenMulti,const float defMulti,
    const float AttributeRes, const float DMGTaken,
    const float DMGMigrationMulti, const float breakMulti, const Status* target){

    //最終ダメージ
    printf("damage_calc activated\n");
    
    printf("%.3f * %.3f * %.3f * %.3f * %.3f * %.3f * %.3f * %.3f * %.3f\n",baseDmg , critMulti, dmgCoefficient, WeakenMulti, defMulti, AttributeRes, DMGTaken, DMGMigrationMulti, breakMulti);
    float finalDmg = (
        baseDmg * critMulti * dmgCoefficient * WeakenMulti * defMulti * AttributeRes * DMGTaken * DMGMigrationMulti * breakMulti);
    printf("[finalDmg]%f\n", finalDmg);

    
    return finalDmg;
}

//------------------------
//持続ダメージ
//-------------------------
float Damage::Sustain_calc(const float baseDmg, 
         const float BreakEff, const float defMulti,
         const float AttributeRes, const float DMGTaken, const float breakMulti)
{
            //最終ダメージ
    
    printf("%.3f * %.3f * %.3f * %.3f * %.3f * %.3f\n",baseDmg , BreakEff, defMulti, AttributeRes, DMGTaken, breakMulti);
    float finalDmg =(
        baseDmg * BreakEff * defMulti * AttributeRes * DMGTaken * breakMulti);
    printf("[finalDmg]%f\n", finalDmg);
    
    return finalDmg;
}

//------------------------
//靭性係数
//------------------------
float Damage::ToughnessMultiplier_calc(const float maxToughness){
    float toughnessMultiplier = TOUGHNESS_MULTIPLIER_BASE + (maxToughness / TOUGHNESS_DENOMINATOR);
    return toughnessMultiplier;
}

//------------------------
//靭性削減公式
//-----------------------
float Damage::CalcToughnessBreak(const float baseToughness, 
         const float additiveToughness, const float toughnessReductionIncrease,
         const float weaknessBreakEfficiency, const float ToughnessVulnerability, const float AbilityMultiplier){
    printf("[靭性削減] (%.3f + %.3f) * (1 + %.3f) * (1 + %.3f + %.3f) * %.3f\n", baseToughness, additiveToughness, toughnessReductionIncrease, weaknessBreakEfficiency, ToughnessVulnerability, AbilityMultiplier);
    float finalToughness = (baseToughness + additiveToughness) * (1 + toughnessReductionIncrease) * (1 + weaknessBreakEfficiency + ToughnessVulnerability) * AbilityMultiplier;
    printf("[finalToughness]%f\n", finalToughness);
    return finalToughness;
}



//------------------------
//アグロ値の計算
//-----------------------
float Damage::AggroCalc(const float baseAggro, const float aggroModifier){
    float finalAggro = baseAggro * (1 + aggroModifier); 
    return finalAggro;
}

float Damage::AggroChanceCalc(const float characterAggro, const float totalAggro){
    if(totalAggro <= 0.0f) return 0.0f;
    float aggroChance = (characterAggro / totalAggro) * 100.0f;
    return aggroChance;
}

float Damage::AggroTargetSelect(std::vector<Character*>& party)
{
     //-----ランダムなキャラを攻撃-----
    int idx;
    std::vector<float> aggroValues(party.size());
    float totalAggro = 0.0f;
    for(int i = 0; i < party.size(); i++){
        float aggro = AggroCalc(party[i]->status.BaseAggro, party[i]->status.AggroModifier);
        aggroValues[i] = aggro;
        totalAggro += aggro;
    }

    for(int i = 0; i < party.size(); i++){
        aggroValues[i] = AggroChanceCalc(aggroValues[i], totalAggro);
    }

    do{

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(0, party.size() - 1);
        idx = dist(gen);
        
    }while(party[idx]->isAlive() == false);
    return idx;
}

//------------------------
//基礎確率計算(命中率計算)
//-----------------------
float Damage::DebuffHitRate_calc(const float baseHitRate,
     const float effectHit, const float effectResTarget, const float debuffResTarget)
{
    float finalHitRate = baseHitRate * (1 + effectHit) * (1 - effectResTarget) * (1 - debuffResTarget);
    return finalHitRate;
}

float Damage::ShieldValue_calc(const float baseShield, const float shieldBonus, 
        const float additiveShield, const float shieldBonusMultiplier)
{
    float finalShield = (baseShield * shieldBonus + additiveShield) * (1 + shieldBonusMultiplier);
    return finalShield;
}