#pragma once


#include "../character/Status.h"

//デバフ付与確率
float CalcRealChance(const float basechance, const float effectHit, const float effectRes, const float DebuffRes);

// 各DoTのダメージ計算
int CalcBleedDmg(const Status* attacker, const Status* defender, bool isElite);
int CalcBurnDmg(const Status* attacker, Status* defender);
int CalcFrozenDmg(const Status* attacker, const Status* defender);
int CalcShockDmg(const Status* attacker, Status* defender);
int CalcWindshearDmg(const Status* attacker, const Status* defender, int &stack, bool isElite);
int CalcEntanglementDmg(const Status* attacker, Status* defender, int &stack);
// キャラスキルによる持続ダメージ
int HimekoSkillBurnDmg(const Status* himeko, const Status* enemy, float value);
int YanqingGiftFrozenDmg(const Status* yanqing, const Enemy* enemy, float value);
int SilvermaneGunnerSkillBleedDmg(const Status* silvermanegunner, const Status* character, float value);
//光円錐による持続ダメージ
int TrendOfTheUniversalMarketBurnDmg(const Status* character, const Status* enemy, float value);

