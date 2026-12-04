#pragma once

#include "..\..\Lightcone.h"
#include "../../../common/parameters/lightconeParameters/nihility/holidayThermaeEscapadeTables/HolidayThermaeEscapadeTables.h"
#include "..\..\..\battle\calcs\Calc.h"
//@class : HolidayThermaeEscapade :
//
//@class : detail
// @@
//
//@class public
// @func : applyDebuff

class HolidayThermaeEscapade : public Lightcone {public:
    HolidayThermaeEscapade(int rank);
    void onEquip(CharacterID characterId) override;
    void onAttackEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    HolidayThermaeEscapadeTables mTable;Calc mDamageCalc;

    void applyDebuff(Enemy* enemy);
    bool isActivated = false;
};