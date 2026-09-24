#pragma once

#include "../../LightCone.h"

class DanceDanceDance : public LightCone {
public:
    DanceDanceDance(int rank);
    void onUltimate(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getAdvanceRate() const;
};