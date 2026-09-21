#pragma once

#include "../../LightCone.h"

class Amber : public LightCone {
public:
    Amber(int rank);

    void onEquip(Character* character) override;
    void onTurnStart(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;

private:
    float getDefBoost() const;
    void updateLowHpBoost(Character* character);

    bool lowHpBoostActive;
};
