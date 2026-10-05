#pragma once

#include "..\..\LightCone.h"

class MakeTheWorldClamor : public LightCone {
public:
    MakeTheWorldClamor(int rank);
    void onEquip(BattleContext& ctx) override;
    void onBattleStart(BattleContext& ctx) override;
private:
    float getEP() const;
    float getUltDmgBoost() const;
};