#pragma once

#include "..\..\..\..\character\Status.h"
#include "..\..\Calc.h"

class Enemy;
//@class : DoTCalc : 持続ダメージ計算
//
//@class : detail 
// @@靭性破壊による持続ダメージ計算とキャラクタースキルによる持続ダメージ計算
//
//@class public
// @func : CalcBleedDmg : 出血ダメージ計算
// @func : CalcBurnDmg : 燃焼ダメージ計算
// @func : CalcFrozenDmg : 凍結ダメージ計算
// @func : CalcShockDmg : 感電ダメージ計算
// @func : CalcWindshearDmg : 風化ダメージ計算
// @func : CalcEntanglementDmg : もつれダメージ計算
// @func : HimekoSkillBurnDmg : 姫子持続ダメージ計算
// @func : YanqingGiftFrozenDmg : 彦卿持続ダメージ計算
// @func : KafkaUltShockDoTDmg : カフカ持続ダメージ計算
// @func : SilvermaneGunnerSkillBleedDmg : シルバーメインガンナー持続ダメージ計算
// @func : TrendOfTheUniversalMarketBurnDmg : 星間市場のトレンドによる持続ダメージ計算

class DoTCalc : public Calc
{
public:
    DoTCalc() {}
    ~DoTCalc() {}

    
    // 各DoTのダメージ計算
    static float CalcBleedDmg(const Status* attacker, const Status* defender, bool isElite);
    static float CalcBurnDmg(const Status* attacker, Status* defender);
    static float CalcFrozenDmg(const Status* attacker, const Status* defender);
    static float CalcShockDmg(const Status* attacker, Status* defender);
    static float CalcWindshearDmg(const Status* attacker, const Status* defender, int &stack, bool isElite);
    static float CalcEntanglementDmg(const Status* attacker, Status* defender, int &stack);
    // キャラスキルによる持続ダメージ
    static float HimekoSkillBurnDmg(const Status* himeko, const Status* enemy, float value);
    static float YanqingGiftFrozenDmg(const Status* yanqing, const Enemy* enemy, float value);
    static float KafkaUltShockDoTDmg(const Status* kafka, const Status* enemy, float value);
    static float SilvermaneGunnerSkillBleedDmg(const Status* silvermanegunner, const Status* character, float value);
    //光円錐による持続ダメージ
    static float TrendOfTheUniversalMarketBurnDmg(const Status* character, const Status* enemy, float value);
};


