#pragma once

#include "../../LightCone.h"

class ConcertForTwo : public LightCone {
public:
    ConcertForTwo(int rank);
    void onEquip(Character* character) override;
    void onTurnStart(Character* character, BattleContext& ctx) override;
private:
    float getDefBoost() const;
    float getDmgBoost() const;
    int count = 0;
};