#pragma once

#include "..\..\..\..\character\Status.h"
#include "..\..\Calc.h"

class Enemy;
//@class : DoTCalc :
//
//@class : detail
// @@
//
//@class public
// @func : CalcBleedDmg
// @func : CalcBurnDmg
// @func : CalcFrozenDmg
// @func : CalcShockDmg
// @func : CalcWindshearDmg
// @func : CalcEntanglementDmg
// @func : HimekoSkillBurnDmg
// @func : YanqingGiftFrozenDmg
// @func : KafkaUltShockDoTDmg
// @func : SilvermaneGunnerSkillBleedDmg
// @func : TrendOfTheUniversalMarketBurnDmg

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


