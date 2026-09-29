#pragma once

#include "../../LightCone.h"

class ADreamScentedInWheat : public LightCone {
public:
    ADreamScentedInWheat(int rank);
    void onEquip(BattleContext& ctx) override;
private:
    float getCritRateBoost() const;
    float getUltAndFollowUpBoost() const;
};