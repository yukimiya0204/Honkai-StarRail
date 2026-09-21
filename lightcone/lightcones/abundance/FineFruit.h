#pragma once

#include "../../LightCone.h"

class FineFruit : public LightCone {
public:
    FineFruit(int rank);
    void onBattleStart(Character* character, BattleContext& ctx) override;
private:
    float getEP() const;
};
