#pragma once

#include "../../LightCone.h"

class DestinysThreadsForewoven : public LightCone {
public:
    DestinysThreadsForewoven(int rank);
    void onEquip(BattleContext& ctx) override;
    void onBattleStart(BattleContext& ctx) override;
    void onTurnStart(BattleContext& ctx) override;
private:
    float getEffectRes() const;
    float getDmgBoost() const;
    float maxDmgBoost() const;
    int threshold = 100;
    int maxStack;
};