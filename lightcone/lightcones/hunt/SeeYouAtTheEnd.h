#pragma once

#include "..\..\LightCone.h"

class SeeYouAtTheEnd : public LightCone {
public:
    SeeYouAtTheEnd(int rank);
    void onEquip(BattleContext& ctx) override;
private:
    float getCritDmgBoost() const;
    float getDmgBoost() const;
};