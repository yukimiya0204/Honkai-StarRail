#pragma once

#include "../../LightCone.h"

class QuidProQuo : public LightCone {
public:
    QuidProQuo(int rank);
    void onEquip(BattleContext& ctx) override;
    void onMyTurnStart(BattleContext& ctx) override;
private:
    float getEP() const;
};