#pragma once

#include "..\..\LightCone.h"

class PoisedToBloom : public LightCone {
public:
    PoisedToBloom(int rank);
    void onEquip(BattleContext& ctx) override;    
    void onBattleStart(BattleContext& ctx) override;
private:
    float getAtkBoost() const;
    float getCritDmgBoost() const;
    int threshold = 2;
};