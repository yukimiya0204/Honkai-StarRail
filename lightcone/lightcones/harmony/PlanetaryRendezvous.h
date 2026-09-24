#pragma once

#include "../../LightCone.h"

class PlanetaryRendezvous : public LightCone {
public:
    PlanetaryRendezvous(int rank);
    void onEquip(Character* character) override;
    void onAttackEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getDmgBoost() const;
    bool isActivated = false;
};