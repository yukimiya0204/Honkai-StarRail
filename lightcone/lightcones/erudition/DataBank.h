#pragma once

#include "../../LightCone.h"

class DataBank : public LightCone {
public:
    DataBank(int rank);

    void onEquip(BattleContext& ctx) override;

private:
    float getUltDmgBoost() const;

};
