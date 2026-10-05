#pragma once

#include "..\..\LightCone.h"

class Passkey : public LightCone {
public:
    Passkey(int rank);
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onEquip(BattleContext& ctx) override;
    void onMyTurnStart(BattleContext& ctx) override;

private:
    float getEP() const;
    bool wasActivated;
};
