#pragma once

#include "../../LightCone.h"

class LingeringTear : public LightCone {
public:
    LingeringTear(int rank);
    void onEquip(BattleContext& ctx) override;
private:
    
};
