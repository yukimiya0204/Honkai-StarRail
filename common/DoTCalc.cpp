#include "DoTCalc.h"
#include "Table.h"
#include "../battle/DamageCalc.h"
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
//燃焼　は持続ダメージのみ
int CalcBurnDmg(const Status* attacker, Status* defender){
    Damage d;
    float finalDmg =d.Sustain_calc(1 * levelStatusTable(attacker->Level - 1), 
        (1 + attacker->BreakEff),
        d.DamageCalc_defMultiplier(defender->Level,
        attacker->Level, defender->Def,0.0f, attacker->def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(defender->Fire_RES, attacker->Fire_RES_PEN),
        d.DMGTaken_calc(attacker->Fire_DMG_Taken, 0.0f),
        d.BreakMulti_calc(defender->Toughness)
    ); 

    return finalDmg;
}
//関電　は持続ダメージのみ
int CalcShockDmg(const Status* attacker, Status* defender){
    Damage d;
    float finalDmg =d.Sustain_calc(2 * levelStatusTable(attacker->Level - 1), 
        (1 + attacker->BreakEff),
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
int CalcWindshearDmg(const Status* attacker, const Status* defender, int &stack){
    Damage d;
    float finalDmg =d.Sustain_calc(1 * stack * levelStatusTable(attacker->Level - 1), 
        (1 + attacker->BreakEff),
        d.DamageCalc_defMultiplier(defender->Level,
        attacker->Level, defender->Def, 0.0f, attacker->def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(defender->Fire_RES, attacker->Fire_RES_PEN),
        d.DMGTaken_calc(attacker->Fire_DMG_Taken, 0.0f),
        d.BreakMulti_calc(defender->Toughness)
    );
    //ここで敵の判別をしてスタックの付与数を判別するが後で
    stack++;
    return finalDmg;

}


//------------------------------------
//キャラのスキルによる持続ダメージ
//-----------------------------------
//姫子用
int HimekoSkillBurnDmg(const Status* himeko, const Status* enemy, float value){
    Damage d;
    float finalDmg =d.Sustain_calc(himeko->RealAtk * value,//倍率30%　攻撃力 
        (1.0f + himeko->BreakEff),
        d.DamageCalc_defMultiplier(enemy->Level,
        himeko->Level, enemy->Def, 0.0f, himeko->def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(enemy->Fire_RES, himeko->Fire_RES_PEN),
        d.DMGTaken_calc(himeko->Fire_DMG_Taken, 0.0f),
        d.BreakMulti_calc(enemy->Toughness)
    );
    
    return finalDmg;
}

int SilvermaneGunnerSkillBleedDmg(const Status* silvermanegunner, const Status* character, float value){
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
