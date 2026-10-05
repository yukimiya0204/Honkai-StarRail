#pragma once

#include "..\..\LightCone.h"

class PlanetaryRendezvous : public LightCone {
public:
    PlanetaryRendezvous(int rank);
    void onEquip(BattleContext& ctx) override;
    void onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getDmgBoost() const;
    bool isActivated = false;
};