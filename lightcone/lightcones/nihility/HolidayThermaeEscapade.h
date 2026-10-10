#pragma once

#include "..\..\LightCone.h"

class HolidayThermaeEscapade : public LightCone {
public:
    HolidayThermaeEscapade(int rank);
    void onEquip(BattleContext& ctx) override;
    void onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getDmgBoost() const;
    float getDmgTakenBoost() const;
    void applyDebuff(BattleContext& ctx, Enemy* enemy);
    bool isActivated = false;
    float baseRate = 100.0f;
};