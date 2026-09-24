#pragma once

#include "../../LightCone.h"

class DestinysThreadsForewoven : public LightCone {
public:
    DestinysThreadsForewoven(int rank);
    void onEquip(Character* character) override;
    void onBattleStart(Character* character, BattleContext& ctx) override;
    void onTurnStart(Character* character, BattleContext& ctx) override;
private:
    float getEffectRes() const;
    float getDmgBoost() const;
    float maxDmgBoost() const;
    int threshold = 100;
    int maxStack;
};