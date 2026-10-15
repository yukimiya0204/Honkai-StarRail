#pragma once

#include "..\..\LightCone.h"
#include "../../../common/tables/lightConeStatusTables/nihility/holidayThermaeEscapadeTables/HolidayThermaeEscapadeTables.h"
#include "..\..\..\battle\damage\DamageCalc.h"

class HolidayThermaeEscapade : public LightCone {
public:
    HolidayThermaeEscapade(int rank);
    void onEquip(BattleContext& ctx) override;
    void onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    
    HolidayThermaeEscapadeTables mTable;DamageCalc mDamageCalc;

    void applyDebuff(BattleContext& ctx, Enemy* enemy);
    bool isActivated = false;
};