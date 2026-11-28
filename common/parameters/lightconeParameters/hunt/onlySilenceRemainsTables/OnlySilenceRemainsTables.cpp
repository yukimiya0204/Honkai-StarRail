#include "OnlySilenceRemainsTables.h"

OnlySilenceRemainsTables::OnlySilenceRemainsTables() = default;
OnlySilenceRemainsTables::~OnlySilenceRemainsTables() = default;

void OnlySilenceRemainsTables::Inititalize(int* level)
{
    onlySilenceRemains_AtkBoostTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
    onlySilenceRemains_CritRateBoostTable.Initialize({0.12f, 0.15f, 0.18f, 0.21f, 0.24f}, *level);
}
