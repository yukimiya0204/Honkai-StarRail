#pragma once

#include "../../LightCone.h"

class DayOneOfMyNewLife : public LightCone {
public:
    DayOneOfMyNewLife(int rank);
    void onEquip(Character* character) override;
    void onBattleStart(Character* character, BattleContext& ctx) override;
private:
    float getDefBoost() const;
    float getElementRes() const;
};