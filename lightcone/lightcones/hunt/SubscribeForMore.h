#pragma once

#include "..\..\LightCone.h"

class SubscribeForMore : public LightCone {
public:
    SubscribeForMore(int rank);
    void onEquip(BattleContext& ctx) override;
    void onTurnStart(BattleContext& ctx) override;
private:
    float getDmgBoost() const;
    bool isActivated = false;
};