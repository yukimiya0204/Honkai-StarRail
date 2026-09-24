#pragma once

#include "../../LightCone.h"

class SubscribeForMore : public LightCone {
public:
    SubscribeForMore(int rank);
    void onEquip(Character* character) override;
    void onTurnStart(Character* character, BattleContext& ctx) override;
private:
    float getDmgBoost() const;
    bool isActivated = false;
};