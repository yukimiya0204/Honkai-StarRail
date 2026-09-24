#pragma once

#include "../../LightCone.h"

class PoisedToBloom : public LightCone {
public:
    PoisedToBloom(int rank);
    void onEquip(Character* character) override;    
    void onBattleStart(Character* character, BattleContext& ctx) override;
private:
    float getAtkBoost() const;
    float getCritDmgBoost() const;
    int threshold = 2;
};