#include <cstdio>
#include <stdlib.h>
#include <random>
#include <algorithm>
#include <memory>

#include "DamageCalc.h"
#include "..\..\common\Types.h"
#include "..\..\character\Character.h"
#include "..\..\character\characters\abundance\Bailu\Bailu.h"
#include "..\..\character\characters\erudition\Himeko\Himeko.h"
#include "..\..\character\characters\harmony\Bronya\Bronya.h"
#include "..\BattleContext.h"
#include "..\..\lightcone\lightcones\preservation\ThisIsMe.h"

namespace {
float attackTypeBonus(const Status& attacker, AttackType type)
{
    switch(type)
    {
        case Basic:
        case EnhancedBasic:
            return attacker.Basic_DMG_Boost;
        case Skill:
        case EnhancedSkill:
            return attacker.Skill_DMG_Boost;
        case Ultimate:
        case EnhancedUltimate:
            return attacker.Ult_DMG_Boost;
        case FollowUp:
        case EnhancedFollowUp:
            return attacker.Follow_DMG_Boost;
        case Additional:
        case EnhancedAdditional:
            return attacker.Additional_DMG_Boost;
        default:
            return 0.0f;
    }
}

float attackTypeDamageTaken(const Status& attacker, AttackType type)
{
    switch(type)
    {
        case Basic:
        case EnhancedBasic:
            return attacker.Basic_DMG_Taken;
        case Skill:
        case EnhancedSkill:
            return attacker.Skill_DMG_Taken;
        case Ultimate:
        case EnhancedUltimate:
            return attacker.Ult_DMG_Taken;
        case FollowUp:
        case EnhancedFollowUp:
            return attacker.Follow_DMG_Taken;
        case Additional:
        case EnhancedAdditional:
            return attacker.Additional_DMG_Taken;
        default:
            return 0.0f;
    }
}

float elementDamageBoost(const Status& status, Element element)
{
    switch(element)
    {
        case ELEMENT_FIRE: return status.Fire_DMG_Boost;
        case ELEMENT_ICE: return status.Ice_DMG_Boost;
        case ELEMENT_LIGHTNING: return status.Lightning_DMG_Boost;
        case ELEMENT_WIND: return status.Wind_DMG_Boost;
        case ELEMENT_QUANTUM: return status.Quantum_DMG_Boost;
        case ELEMENT_IMAGINARY: return status.Imaginary_DMG_Boost;
        case ELEMENT_PHYSICAL: return status.Physical_DMG_Boost;
        default: return 0.0f;
    }
}

float elementResistance(const Status& status, Element element)
{
    switch(element)
    {
        case ELEMENT_FIRE: return status.Fire_RES;
        case ELEMENT_ICE: return status.Ice_RES;
        case ELEMENT_LIGHTNING: return status.Lightning_RES;
        case ELEMENT_WIND: return status.Wind_RES;
        case ELEMENT_QUANTUM: return status.Quantum_RES;
        case ELEMENT_IMAGINARY: return status.Imaginary_RES;
        case ELEMENT_PHYSICAL: return status.Physical_RES;
        default: return 0.0f;
    }
}

float elementResistancePenetration(const Status& status, Element element)
{
    switch(element)
    {
        case ELEMENT_FIRE: return status.Fire_RES_PEN;
        case ELEMENT_ICE: return status.Ice_RES_PEN;
        case ELEMENT_LIGHTNING: return status.Lightning_RES_PEN;
        case ELEMENT_WIND: return status.Wind_RES_PEN;
        case ELEMENT_QUANTUM: return status.Quantum_RES_PEN;
        case ELEMENT_IMAGINARY: return status.Imaginary_RES_PEN;
        case ELEMENT_PHYSICAL: return status.Physical_RES_PEN;
        default: return 0.0f;
    }
}

float elementDamageTaken(const Status& status, Element element)
{
    switch(element)
    {
        case ELEMENT_FIRE: return status.Fire_DMG_Taken;
        case ELEMENT_ICE: return status.Ice_DMG_Taken;
        case ELEMENT_LIGHTNING: return status.Lightning_DMG_Taken;
        case ELEMENT_WIND: return status.Wind_DMG_Taken;
        case ELEMENT_QUANTUM: return status.Quantum_DMG_Taken;
        case ELEMENT_IMAGINARY: return status.Imaginary_DMG_Taken;
        case ELEMENT_PHYSICAL: return status.Physical_DMG_Taken;
        default: return 0.0f;
    }
}

}

DamageCalc::DamageCalc()
{
}

DamageCalc::~DamageCalc()
{
}

//------------------
//防御補正を計算
//-----------------
float DamageCalc::DamageCalc_defMultiplier(const int target_lv,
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
float DamageCalc::DamageCalc_critMultiplier(bool isCrit, float critDmg){
    
    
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
float DamageCalc::BaseDmg_calc(const int referStatus, const float trajectoryMagnification, const float AddedDamage){
    printf("[basedmg]%d * %f + %f\n", referStatus, trajectoryMagnification, AddedDamage);
    float BaseDmg = referStatus * trajectoryMagnification + AddedDamage;
    return BaseDmg;
}

float DamageCalc::BaseDmg_Additive_calc(Character* character, BattleContext& ctx, Enemy* enemy, std::string type){
    std::vector<Character*>& party = ctx.getParty();
    float additive = 0.0f;
    
    //名称	内容	バフ対象	計算式
    //トパーズ＆カブ	必殺技「赤字を黒字に！」	自己	攻撃力75~150%
    //桂乃芬	星魂2「歯を磨きながら口笛を吹く」	自己	攻撃力40%
    //三月なのか	星魂4「もう失いたくない」	自己	防御力30%
    //景元	星魂1「流星雷霆 山をも砕く」	自己	メインターゲットに対するダメージ倍率25%分
    //カフカ	星魂6「回る、静かに」	自己	攻撃力156%
    //刃	星魂1「形寿記せし剣身 地獄変の如く」	自己	失ったHPの累計150%
    //刃	星魂6「涸れし魂魄留まりて 此の身に戻る」	自己	最大HP50%
    //丹恒	必殺技「洞天幻化、長夢一覚」	自己	攻撃力72~120%
    //サンポ	星魂6「消費のアップグレード」	自己	攻撃力15%
    //御空	天賦「徹札矢」	自己	攻撃力40~80%
    //符玄	星魂6「種陵」	自己	味方全体が失った累計HP200%
    //クラーラ	必殺技「命令じゃなくて約束」	自己	攻撃力96~150%
    //ナターシャ	星魂6「医者仁心」	自己	最大HP40%
    //開拓者-存護	星魂1「大地芯髄の鳴動」	自己	防御力×倍率
    //これがウチだよ！	光円錐効果「新たな章」	自己	防御力60~120%
    if(character->lightCone->id == LIGHTCONE_ID_This_Is_Me && character->isSamePath && type == "Ult")
    {
        ThisIsMe* thisIsMe = dynamic_cast<ThisIsMe*>(character->lightCone);
        additive += thisIsMe->getAdditiveValue(ctx, enemy->enemy_id);
    }
    return additive;
}

//弱体化
float DamageCalc::WeakMultiplier(const float Weaken){
    return 1.0f - Weaken;
}


//--------------------
//与ダメージ係数
//--------------------
float DamageCalc::DamageCoefficient_calc(const float Element_Percent,
         const float Attack_Added_Percent)
{
    return 1.0f + Element_Percent + Attack_Added_Percent;    
}

//--------------
//Res Multiplier
//-------------------
float DamageCalc::AttributeRes_calc(const float Res_Target, const float Res_Pen_Attacker){
    printf("[属性耐性係数]%f, %f\n", Res_Target, Res_Pen_Attacker);
    return 1.0f - (Res_Target - Res_Pen_Attacker);
}
//------------------------
//
//-------------------------
float DamageCalc::DMGTaken_calc(const float Element_DMGTaken, const float bonus_DMGTaken){
    return 1.0f + Element_DMGTaken + bonus_DMGTaken;
}
//DMG減少
float DamageCalc::DMG_Mitigation_Multiplier(const std::vector<BuffEntry>& buffs){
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
float DamageCalc::BreakMulti_calc(const float toughness){
    float breakMulti = toughness ? 0.9f : 1.0f;
    return breakMulti;
}

//------------------------
//
//-------------------------
float DamageCalc::Damage_calc(const float baseDmg, const float critMulti,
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
float DamageCalc::Sustain_calc(const float baseDmg, 
         const float dmgCoefficient, const float defMulti,
         const float AttributeRes, const float DMGTaken, const float breakMulti)
{
            //最終ダメージ
    
    printf("%.3f * %.3f * %.3f * %.3f * %.3f * %.3f\n",baseDmg , dmgCoefficient, defMulti, AttributeRes, DMGTaken, breakMulti);
    float finalDmg = baseDmg * dmgCoefficient * defMulti * AttributeRes * DMGTaken * breakMulti;
    printf("[finalDmg]%f\n", finalDmg);
    
    return finalDmg;
}

//------------------------
//靭性係数
//------------------------
float DamageCalc::ToughnessMultiplier_calc(const float maxToughness){
    float toughnessMultiplier = TOUGHNESS_MULTIPLIER_BASE + (maxToughness / TOUGHNESS_DENOMINATOR);
    return toughnessMultiplier;
}

//------------------------
//靭性削減公式
//-----------------------
float DamageCalc::CalcToughnessBreak(const float baseToughness, 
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
float DamageCalc::AggroCalc(const float baseAggro, const float aggroModifier){
    float finalAggro = baseAggro * (1 + aggroModifier); 
    return finalAggro;
}

float DamageCalc::AggroChanceCalc(const float characterAggro, const float totalAggro){
    if(totalAggro <= 0.0f) return 0.0f;
    float aggroChance = (characterAggro / totalAggro) * 100.0f;
    return aggroChance;
}

float DamageCalc::AggroTargetSelect(std::vector<Character*>& party)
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
float DamageCalc::DebuffHitRate_calc(const float baseHitRate,
     const float effectHit, const float effectResTarget, const float debuffResTarget)
{
    float finalHitRate = baseHitRate * (1 + effectHit) * (1 - effectResTarget) * (1 - debuffResTarget);
    return finalHitRate;
}

float DamageCalc::ShieldValue_calc(const float baseShield, const float shieldBonus, 
        const float additiveShield, const float shieldBonusMultiplier)
{
    float finalShield = (baseShield * shieldBonus + additiveShield) * (1 + shieldBonusMultiplier);
    return finalShield;
}


