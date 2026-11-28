#include "DoTCalc.h"
#include "..\..\..\..\common\type\Types.h"
#include "..\..\..\..\enemy\Enemy.h"



//------------------------------------------------
//弱点撃破による持続ダメージまたは付加ダメージ
//------------------------------------------------
//出血　は持続ダメージのみ
float DoTCalc::CalcBleedDmg(const Status* attacker, const Status* defender, bool isElite)
{
    DoTCalc calculator;
    float value = isElite ? DEBUFF_BLEED_ELITE_DAMAGE : DEBUFF_BLEED_NOMAL_DAMAGE;
    float finalDmg = calculator.Sustain_calc(value * defender->MaxHp, 
        (1.0f + attacker->physical_DMG_Boost + attacker->dot_DMG_Boost),
        calculator.DamageCalc_defMultiplier(defender->Level,
        attacker->Level, defender->Def, 0.0f, attacker->def_Ignore),
        calculator.AttributeRes_calc(defender->physical_RES, attacker->physical_RES_PEN),
        calculator.DMGTaken_calc(attacker->physical_DMG_Taken, 0.0f),
        calculator.BreakMulti_calc(defender->Toughness)
    );
    return finalDmg;
}

//燃焼　は持続ダメージのみ
float DoTCalc::CalcBurnDmg(const Status* attacker, Status* defender){
    DoTCalc calculator;
    float finalDmg =calculator.Sustain_calc(DEBUFF_BURN_BASE * levelStatusTable(attacker->Level - 1), 
        (1.0f + attacker->fire_DMG_Boost + attacker->dot_DMG_Boost),
        calculator.DamageCalc_defMultiplier(defender->Level,
        attacker->Level, defender->Def,0.0f, attacker->def_Ignore),
        calculator.AttributeRes_calc(defender->fire_RES, attacker->fire_RES_PEN),
        calculator.DMGTaken_calc(attacker->fire_DMG_Taken, 0.0f),
        calculator.BreakMulti_calc(defender->Toughness)
    ); 

    return finalDmg;
}

//凍結の持続ダメージ計算
float DoTCalc::CalcFrozenDmg(const Status* attacker, const Status* defender)
{
    DoTCalc calculator;
    float finalDmg =calculator.Sustain_calc(DEBUFF_FROZEN_BASE * levelStatusTable(attacker->Level - 1), 
        (1.0f + attacker->ice_DMG_Boost + attacker->dot_DMG_Boost),
        calculator.DamageCalc_defMultiplier(defender->Level,
        attacker->Level, defender->Def, 0.0f, attacker->def_Ignore),
        calculator.AttributeRes_calc(defender->ice_RES, attacker->ice_RES_PEN),
        calculator.DMGTaken_calc(attacker->ice_DMG_Taken, 0.0f),
        calculator.BreakMulti_calc(defender->Toughness)
    );
    
    return finalDmg;
}


//感電　は持続ダメージのみ
float DoTCalc::CalcShockDmg(const Status* attacker, Status* defender){
    DoTCalc calculator;
    float finalDmg =calculator.Sustain_calc(DEBUFF_SHOCK_BASE * levelStatusTable(attacker->Level - 1), 
        (1.0f + attacker->lightning_DMG_Boost + attacker->dot_DMG_Boost),
        calculator.DamageCalc_defMultiplier(defender->Level,
        attacker->Level, defender->Def, 0.0f, attacker->def_Ignore),
        //次は属性耐性係数から
        calculator.AttributeRes_calc(defender->lightning_RES, attacker->lightning_RES_PEN),
        calculator.DMGTaken_calc(attacker->lightning_DMG_Taken, 0.0f),
        calculator.BreakMulti_calc(defender->Toughness)
    );
    return finalDmg;
}
//風化 は通常的に１スタック、精鋭/ボスに3スタック付与(最大5スタック)
float DoTCalc::CalcWindshearDmg(const Status* attacker, const Status* defender, int &stack, bool isElite){
    DoTCalc calculator;
    float finalDmg =calculator.Sustain_calc(DEBUFF_WINDSHEAR_BASE * stack * levelStatusTable(attacker->Level - 1), 
        (1.0f + attacker->wind_DMG_Boost + attacker->dot_DMG_Boost),
        calculator.DamageCalc_defMultiplier(defender->Level,
        attacker->Level, defender->Def, 0.0f, attacker->def_Ignore),
        //次は属性耐性係数から
        calculator.AttributeRes_calc(defender->wind_RES, attacker->wind_RES_PEN),
        calculator.DMGTaken_calc(attacker->wind_DMG_Taken, 0.0f),
        calculator.BreakMulti_calc(defender->Toughness)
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


float DoTCalc::CalcEntanglementDmg(const Status* attacker, Status* defender, int &stack)
{
    DoTCalc calculator;
    float finalDmg =calculator.Sustain_calc(DEBUFF_ENTANGLEMENT_BASE * stack * levelStatusTable(attacker->Level - 1) * calculator.ToughnessMultiplier_calc(defender->MaxToughness), 
        (1.0f + attacker->quantum_DMG_Boost + attacker->dot_DMG_Boost),
        calculator.DamageCalc_defMultiplier(defender->Level,
        attacker->Level, defender->Def, 0.0f, attacker->def_Ignore),
        //次は属性耐性係数から
        calculator.AttributeRes_calc(defender->quantum_RES, attacker->quantum_RES_PEN),
        calculator.DMGTaken_calc(attacker->quantum_DMG_Taken, 0.0f),
        calculator.BreakMulti_calc(defender->Toughness)
    );
    return finalDmg;
}


//------------------------------------
//キャラのスキルによる持続ダメージ
//-----------------------------------
//姫子用
float DoTCalc::HimekoSkillBurnDmg(const Status* himeko, const Status* enemy, float value){
    DoTCalc calculator;
    float finalDmg =calculator.Sustain_calc(himeko->realAtk * value,//倍率30%　攻撃力 
        (1.0f + himeko->fire_DMG_Boost + himeko->dot_DMG_Boost),
        calculator.DamageCalc_defMultiplier(enemy->Level,
        himeko->Level, enemy->Def, 0.0f, himeko->def_Ignore),
        //次は属性耐性係数から
        calculator.AttributeRes_calc(enemy->fire_RES, himeko->fire_RES_PEN),
        calculator.DMGTaken_calc(himeko->fire_DMG_Taken, 0.0f),
        calculator.BreakMulti_calc(enemy->Toughness)
    );
    
    return finalDmg;
}

//彦卿の天賦による凍結付加ダメージ
float DoTCalc::YanqingGiftFrozenDmg(const Status* yanqing, const Enemy* enemy, float value){
    DoTCalc calculator;

    // 乱数生成 of 初期化
    float roll = RandomGen::getRandomFloat();
    bool isCrit = false;

    if(roll < yanqing->critRate)
    {
        isCrit = true;    
    }

    float finalDmg = calculator.Damage_calc
    (
        calculator.BaseDmg_calc(yanqing->realAtk, value, 0),
        calculator.DamageCalc_critMultiplier(isCrit, yanqing->CritDmg),
        calculator.DamageCoefficient_calc(yanqing->ice_DMG_Boost, yanqing->additional_DMG_Boost),
        calculator.WeakMultiplier(yanqing->weaken),
        calculator.DamageCalc_defMultiplier(enemy->status.Level,
        yanqing->Level,  enemy->status.Def, 0.0f, yanqing->def_Ignore),
        calculator.AttributeRes_calc(enemy->status.ice_RES, yanqing->ice_RES_PEN),
        calculator.DMGTaken_calc(yanqing->ice_DMG_Taken, yanqing->additional_DMG_Taken),
        calculator.DMG_Mitigation_Multiplier(enemy->buffs),
        calculator.BreakMulti_calc(enemy->status.Toughness),
        &enemy->status
    );

    return finalDmg;
}

float DoTCalc::KafkaUltShockDoTDmg(const Status* kafka, const Status* enemy, float value){
    DoTCalc calculator;
    float finalDmg =calculator.Sustain_calc(kafka->realAtk * value,
        (1.0f + kafka->lightning_DMG_Boost + kafka->dot_DMG_Boost),
        calculator.DamageCalc_defMultiplier(enemy->Level,
        kafka->Level, enemy->Def, 0.0f, kafka->def_Ignore),
        //次は属性耐性係数から
        calculator.AttributeRes_calc(enemy->lightning_RES, kafka->lightning_RES_PEN),
        calculator.DMGTaken_calc(kafka->lightning_DMG_Taken, 0.0f),
        calculator.BreakMulti_calc(enemy->Toughness)
    );
    
    return finalDmg;
}

float DoTCalc::SilvermaneGunnerSkillBleedDmg(const Status* silvermanegunner, const Status* character, float value){
    DoTCalc calculator;

    float finalDmg =calculator.Sustain_calc(character->MaxHp * value,
        (1.0f + silvermanegunner->breakEff),
        calculator.DamageCalc_defMultiplier(character->Level,
        silvermanegunner->Level, character->Def, 0.0f, silvermanegunner->def_Ignore),
        //次は属性耐性係数から
        calculator.AttributeRes_calc(character->fire_RES, silvermanegunner->fire_RES_PEN),
        calculator.DMGTaken_calc(silvermanegunner->fire_DMG_Taken, 0.0f),
        calculator.BreakMulti_calc(character->Toughness)
    );

    return finalDmg;
}


//-------------------------------------
//光円錐による持続ダメージ
//-------------------------------------
float DoTCalc::TrendOfTheUniversalMarketBurnDmg(const Status* character, const Status* enemy, float value){
    DoTCalc calculator;
    
    float finalDmg =calculator.Sustain_calc(character->realDef * value,//倍率??%　防御力 
        (1.0f + character->fire_DMG_Boost + character->dot_DMG_Boost),
        calculator.DamageCalc_defMultiplier(enemy->Level,
        character->Level, enemy->Def, 0.0f, character->def_Ignore),
        //次は属性耐性係数から
        calculator.AttributeRes_calc(enemy->fire_RES, character->fire_RES_PEN),
        calculator.DMGTaken_calc(character->fire_DMG_Taken, 0.0f),
        calculator.BreakMulti_calc(enemy->Toughness)
    );
    
    return finalDmg;
}
