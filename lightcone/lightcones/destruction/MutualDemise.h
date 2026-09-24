#pragma once

#include "../../LightCone.h"

class MutualDemise : public LightCone {
public:
    MutualDemise(int rank);
    
    void onTurnStart(Character* character, BattleContext& ctx) override;

private:
    float getCritRate() const;
    bool critRateActive;
    float standardHp;
};
