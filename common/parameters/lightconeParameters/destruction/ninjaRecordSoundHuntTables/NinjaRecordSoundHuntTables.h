#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : NinjaRecordSoundHuntTables :
//
//@class : detail
// @@
//
//@class public
// @func : getHpRateTables
// @func : Get
// @func : getCritDmgBoostTables
// @func : getCurrentTurnValue
// @func : getNecessaryTurnValue
// @func : getCurrentTurn
// @func : getNecessaryTurn

class NinjaRecordSoundHuntTables : public lightconeTable {
public:
    NinjaRecordSoundHuntTables();
    ~NinjaRecordSoundHuntTables();

    void Inititalize(int* level) override;
    float getHpRateTables() const { return ninjaRecordSoundHunt_HpRateTable.Get(); }
    float getCritDmgBoostTables() const { return ninjaRecordSoundHunt_CritDmgBoostTable.Get(); }
    int getCurrentTurnValue() const { return currentTurn; }
    int getNecessaryTurnValue() const { return necessaryTurn; }

    int& getCurrentTurn() { return currentTurn; }
    int& getNecessaryTurn() { return necessaryTurn; }

private:
    LightconeTable ninjaRecordSoundHunt_HpRateTable;
    LightconeTable ninjaRecordSoundHunt_CritDmgBoostTable;
    int currentTurn = 0;
    int necessaryTurn = 2;
};
