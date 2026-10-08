#pragma once

#include "..\..\..\..\character\Status.h"
#include "..\..\DamageCalc.h"

class Enemy;

class DoTCalc : public DamageCalc
{
public:
    DoTCalc() {}
    ~DoTCalc() {}

    //デバフ付与確率
    float CalcRealChance(const float basechance, const float effectHit, const float effectRes, const float DebuffRes);

    // 各DoTのダメージ計算
    float CalcBleedDmg(const Status* attacker, const Status* defender, bool isElite);
    float CalcBurnDmg(const Status* attacker, Status* defender);
    float CalcFrozenDmg(const Status* attacker, const Status* defender);
    float CalcShockDmg(const Status* attacker, Status* defender);
    float CalcWindshearDmg(const Status* attacker, const Status* defender, int &stack, bool isElite);
    float CalcEntanglementDmg(const Status* attacker, Status* defender, int &stack);
    // キャラスキルによる持続ダメージ
    float HimekoSkillBurnDmg(const Status* himeko, const Status* enemy, float value);
    float YanqingGiftFrozenDmg(const Status* yanqing, const Enemy* enemy, float value);
    float KafkaUltShockDoTDmg(const Status* kafka, const Status* enemy, float value);
    float SilvermaneGunnerSkillBleedDmg(const Status* silvermanegunner, const Status* character, float value);
    //光円錐による持続ダメージ
    float TrendOfTheUniversalMarketBurnDmg(const Status* character, const Status* enemy, float value);
};


