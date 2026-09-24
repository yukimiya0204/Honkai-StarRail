#pragma once

#include "../../LightCone.h"

class QuidProQuo : public LightCone {
public:
    QuidProQuo(int rank);
    void onEquip(Character* character) override;
    void onMyTurnStart(Character* character, BattleContext& ctx) override;
private:
    float getEP() const;
};