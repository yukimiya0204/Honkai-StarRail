#pragma once


#include "../character/Status.h"

//デバフ付与確率
float CalcRealChance(const float basechance, const float effectHit, const float effectRes, const float DebuffRes);

// 各DoTのダメージ計算
int CalcBurnDmg(const Status* attacker, Status* defender);
int CalcShockDmg(const Status* attacker, Status* defender);
int CalcWindshearDmg(const Status* attacker, const Status* defender, int &stack);
//一旦炎だけ
int HimekoSkillBurnDmg(const Status* himeko, const Status* enemy, float value);

int SilvermaneGunnerSkillBleedDmg(const Status* silvermanegunner, const Status* character, float value);

