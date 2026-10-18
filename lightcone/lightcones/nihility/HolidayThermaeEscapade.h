#pragma once

#include "..\..\Lightcone.h"
#include "../../../common/parameters/lightconeParameters/nihility/holidayThermaeEscapadeTables/HolidayThermaeEscapadeTables.h"
#include "..\..\..\battle\calcs\Calc.h"
class HolidayThermaeEscapade : public Lightcone {
public:
    HolidayThermaeEscapade(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    HolidayThermaeEscapadeTables mTable;Calc mDamageCalc;

    void applyDebuff(BattleContext& ctx, Enemy* enemy);
    bool isActivated = false;
};