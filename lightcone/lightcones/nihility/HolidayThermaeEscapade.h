#pragma once

#include "../../LightCone.h"

class HolidayThermaeEscapade : public LightCone {
public:
    HolidayThermaeEscapade(int rank);
    void onEquip(Character* character) override;
    void onInspectEnemy(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onInspectEnemyEnd(Character* character, BattleContext& ctx, Enemy* enemy) override;
private:
    float getDmgBoost() const;
    float getDmgTakenBoost() const;
    void applyDebuff(Character* character, BattleContext& ctx, Enemy* enemy);
    bool isActivated = false;
    float baseRate = 100.0f;
};