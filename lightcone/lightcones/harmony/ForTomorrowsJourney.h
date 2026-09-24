#pragma once

#include "../../LightCone.h"

class ForTomorrowsJourney : public LightCone {
public:
    ForTomorrowsJourney(int rank);
    void onEquip(Character* character) override;
    void onUltimate(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getAtkBoost() const;
    float getDmgBoost() const;
};