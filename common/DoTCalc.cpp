#include "DoTCalc.h"
#include "Table.h"
#include "..\battle\damage\DamageCalc.h"

//------------------------------------
// デバフ付与確率
//-------------------------------
float CalcRealChance(const float basechance, const float effectHit, const float effectRes, const float DebuffRes){
    //デバフ付与確率の計算
    float realChance = basechance * (1.0f + effectHit) * (1.0f - effectRes) * (1.0f - DebuffRes);
    if(realChance > 1.0f) realChance = 1.0f;
    if(realChance < 0.0f) realChance = 0.0f;
    return realChance;
}

//------------------------------------------------
//弱点撃破による持続ダメージまたは付加ダメージ
//------------------------------------------------
//出血　は持続ダメージのみ
float CalcBleedDmg(const Status* attacker, const Status* defender, bool isElite)
{
    Damage d;
    float value = isElite ? DEBUFF_BLEED_ELITE_DAMAGE : DEBUFF_BLEED_NOMAL_DAMAGE;
    float finalDmg =d.Sustain_calc(value * defender->MaxHp, 
        (1.0f + attacker->Physical_DMG_Boost + attacker->Dot_DMG_Boost),
        d.DamageCalc_defMultiplier(defender->Level,
        attacker->Level, defender->Def, 0.0f, attacker->def_Ignore),
        d.AttributeRes_calc(defender->Physical_RES, attacker->Physical_RES_PEN),
        d.DMGTaken_calc(attacker->Physical_DMG_Taken, 0.0f),
        d.BreakMulti_calc(defender->Toughness)
    );
    return finalDmg;
}

//燃焼　は持続ダメージのみ
float CalcBurnDmg(const Status* attacker, Status* defender){
    Damage d;
    float finalDmg =d.Sustain_calc(DEBUFF_BURN_BASE * levelStatusTable(attacker->Level - 1), 
        (1.0f + attacker->Fire_DMG_Boost + attacker->Dot_DMG_Boost),
        d.DamageCalc_defMultiplier(defender->Level,
        attacker->Level, defender->Def,0.0f, attacker->def_Ignore),
        d.AttributeRes_calc(defender->Fire_RES, attacker->Fire_RES_PEN),
        d.DMGTaken_calc(attacker->Fire_DMG_Taken, 0.0f),
        d.BreakMulti_calc(defender->Toughness)
    ); 

    return finalDmg;
}

//凍結の持続ダメージ計算
float CalcFrozenDmg(const Status* attacker, const Status* defender)
{
    Damage d;
    float finalDmg =d.Sustain_calc(DEBUFF_FROZEN_BASE * levelStatusTable(attacker->Level - 1), 
        (1.0f + attacker->Ice_DMG_Boost + attacker->Dot_DMG_Boost),
        d.DamageCalc_defMultiplier(defender->Level,
        attacker->Level, defender->Def, 0.0f, attacker->def_Ignore),
        d.AttributeRes_calc(defender->Ice_RES, attacker->Ice_RES_PEN),
        d.DMGTaken_calc(attacker->Ice_DMG_Taken, 0.0f),
        d.BreakMulti_calc(defender->Toughness)
    );
    
    return finalDmg;
}


//感電　は持続ダメージのみ
float CalcShockDmg(const Status* attacker, Status* defender){
    Damage d;
    float finalDmg =d.Sustain_calc(DEBUFF_SHOCK_BASE * levelStatusTable(attacker->Level - 1), 
        (1.0f + attacker->Lightning_DMG_Boost + attacker->Dot_DMG_Boost),
        d.DamageCalc_defMultiplier(defender->Level,
        attacker->Level, defender->Def, 0.0f, attacker->def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(defender->Lightning_RES, attacker->Lightning_RES_PEN),
        d.DMGTaken_calc(attacker->Lightning_DMG_Taken, 0.0f),
        d.BreakMulti_calc(defender->Toughness)
    );
    return finalDmg;
}
//風化 は通常的に１スタック、精鋭/ボスに3スタック付与(最大5スタック)
float CalcWindshearDmg(const Status* attacker, const Status* defender, int &stack, bool isElite){
    Damage d;
    float finalDmg =d.Sustain_calc(DEBUFF_WINDSHEAR_BASE * stack * levelStatusTable(attacker->Level - 1), 
        (1.0f + attacker->Wind_DMG_Boost + attacker->Dot_DMG_Boost),
        d.DamageCalc_defMultiplier(defender->Level,
        attacker->Level, defender->Def, 0.0f, attacker->def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(defender->Wind_RES, attacker->Wind_RES_PEN),
        d.DMGTaken_calc(attacker->Wind_DMG_Taken, 0.0f),
        d.BreakMulti_calc(defender->Toughness)
    );
    //ここで敵の判別をしてスタックの付与数を判別する
    if(isElite){
        stack += 3;
    }else{
        stack++;
    }
    if(stack > DEBUFF_WINDSHEAR_MAX_STACK) stack = DEBUFF_WINDSHEAR_MAX_STACK;
    return finalDmg;

}


float CalcEntanglementDmg(const Status* attacker, Status* defender, int &stack)
{
    Damage d;
    float finalDmg =d.Sustain_calc(DEBUFF_ENTANGLEMENT_BASE * stack * levelStatusTable(attacker->Level - 1) * d.ToughnessMultiplier_calc(defender->MaxToughness), 
        (1.0f + attacker->Quantum_DMG_Boost + attacker->Dot_DMG_Boost),
        d.DamageCalc_defMultiplier(defender->Level,
        attacker->Level, defender->Def, 0.0f, attacker->def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(defender->Quantum_RES, attacker->Quantum_RES_PEN),
        d.DMGTaken_calc(attacker->Quantum_DMG_Taken, 0.0f),
        d.BreakMulti_calc(defender->Toughness)
    );
    return finalDmg;
}


//------------------------------------
//キャラのスキルによる持続ダメージ
//-----------------------------------
//姫子用
float HimekoSkillBurnDmg(const Status* himeko, const Status* enemy, float value){
    Damage d;
    float finalDmg =d.Sustain_calc(himeko->RealAtk * value,//倍率30%　攻撃力 
        (1.0f + himeko->Fire_DMG_Boost + himeko->Dot_DMG_Boost),
        d.DamageCalc_defMultiplier(enemy->Level,
        himeko->Level, enemy->Def, 0.0f, himeko->def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(enemy->Fire_RES, himeko->Fire_RES_PEN),
        d.DMGTaken_calc(himeko->Fire_DMG_Taken, 0.0f),
        d.BreakMulti_calc(enemy->Toughness)
    );
    
    return finalDmg;
}

//彦卿の天賦による凍結付加ダメージ
float YanqingGiftFrozenDmg(const Status* yanqing, const Enemy* enemy, float value){

    // 乱数生成 of 初期化
    float roll = RandomGen::getRandomFloat();
    bool isCrit = false;

    if(roll < yanqing->CritRate)
    {
        isCrit = true;    
    }

    Damage d;
    float finalDmg =d.Damage_calc
    (
        d.BaseDmg_calc(yanqing->RealAtk, value, 0),
        d.DamageCalc_critMultiplier(isCrit, yanqing->CritDmg),
        d.DamageCoefficient_calc(yanqing->Ice_DMG_Boost, yanqing->Additional_DMG_Boost),
        d.WeakMultiplier(yanqing->Weaken),
        d.DamageCalc_defMultiplier(enemy->status.Level,
        yanqing->Level,  enemy->status.Def, 0.0f, yanqing->def_Ignore),
        d.AttributeRes_calc(enemy->status.Ice_RES, yanqing->Ice_RES_PEN),
        d.DMGTaken_calc(yanqing->Ice_DMG_Taken, yanqing->Additional_DMG_Taken),
        d.DMG_Mitigation_Multiplier(enemy->buffs),
        d.BreakMulti_calc(enemy->status.Toughness),
        &enemy->status
    );

    return finalDmg;
}

float KafkaUltShockDoTDmg(const Status* kafka, const Status* enemy, float value){
    Damage d;
    float finalDmg =d.Sustain_calc(kafka->RealAtk * value,
        (1.0f + kafka->Lightning_DMG_Boost + kafka->Dot_DMG_Boost),
        d.DamageCalc_defMultiplier(enemy->Level,
        kafka->Level, enemy->Def, 0.0f, kafka->def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(enemy->Lightning_RES, kafka->Lightning_RES_PEN),
        d.DMGTaken_calc(kafka->Lightning_DMG_Taken, 0.0f),
        d.BreakMulti_calc(enemy->Toughness)
    );
    
    return finalDmg;
}

float SilvermaneGunnerSkillBleedDmg(const Status* silvermanegunner, const Status* character, float value){
    Damage d;
    float finalDmg =d.Sustain_calc(character->MaxHp * value,
        (1.0f + silvermanegunner->BreakEff),
        d.DamageCalc_defMultiplier(character->Level,
        silvermanegunner->Level, character->Def, 0.0f, silvermanegunner->def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(character->Fire_RES, silvermanegunner->Fire_RES_PEN),
        d.DMGTaken_calc(silvermanegunner->Fire_DMG_Taken, 0.0f),
        d.BreakMulti_calc(character->Toughness)
    );

    return finalDmg;
}


//-------------------------------------
//光円錐による持続ダメージ
//-------------------------------------
float TrendOfTheUniversalMarketBurnDmg(const Status* character, const Status* enemy, float value){
    Damage d;
    float finalDmg =d.Sustain_calc(character->RealDef * value,//倍率??%　防御力 
        (1.0f + character->Fire_DMG_Boost + character->Dot_DMG_Boost),
        d.DamageCalc_defMultiplier(enemy->Level,
        character->Level, enemy->Def, 0.0f, character->def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(enemy->Fire_RES, character->Fire_RES_PEN),
        d.DMGTaken_calc(character->Fire_DMG_Taken, 0.0f),
        d.BreakMulti_calc(enemy->Toughness)
    );
    
    return finalDmg;
}
