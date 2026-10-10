#pragma once

#include "..\..\LightCone.h"

class DanceDanceDance : public LightCone {
public:
    DanceDanceDance(int rank);
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getAdvanceRate() const;
};