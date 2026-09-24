#pragma once

#include "../../LightCone.h"

class MakeTheWorldClamor : public LightCone {
public:
    MakeTheWorldClamor(int rank);
    void onEquip(Character* character) override;
    void onBattleStart(Character* character, BattleContext& ctx) override;
private:
    float getEP() const;
    float getUltDmgBoost() const;
};