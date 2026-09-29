#pragma once

#include "../../LightCone.h"

class DayOneOfMyNewLife : public LightCone {
public:
    DayOneOfMyNewLife(int rank);
    void onEquip(BattleContext& ctx) override;
    void onBattleStart(BattleContext& ctx) override;
private:
    float getDefBoost() const;
    float getElementRes() const;
};