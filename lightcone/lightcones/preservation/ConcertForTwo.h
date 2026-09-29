#pragma once

#include "../../LightCone.h"

class ConcertForTwo : public LightCone {
public:
    ConcertForTwo(int rank);
    void onEquip(BattleContext& ctx) override;
    void onTurnStart(BattleContext& ctx) override;
private:
    float getDefBoost() const;
    float getDmgBoost() const;
    int count = 0;
};