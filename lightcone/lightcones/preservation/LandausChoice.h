#pragma once

#include "..\..\LightCone.h"

class LandausChoice : public LightCone {
public:
    LandausChoice(int rank);
    void onEquip(BattleContext& ctx) override;
private:
    float getAggroAndMigrationBoost() const;
};