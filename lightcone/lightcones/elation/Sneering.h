#pragma once

#include "..\..\LightCone.h"

class Sneering : public LightCone {
public:
    Sneering(int rank);
    void onEquip(BattleContext& ctx) override;
};
