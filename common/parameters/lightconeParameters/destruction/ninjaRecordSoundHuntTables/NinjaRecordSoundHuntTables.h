#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class NinjaRecordSoundHuntTables : public lightconeTable {
public:
    NinjaRecordSoundHuntTables();
    ~NinjaRecordSoundHuntTables();

    void Inititalize(int* level) override;
    float getHpRateTables() const { return NinjaRecordSoundHunt_HpRateTable.Get(); }
    float getCritDmgBoostTables() const { return NinjaRecordSoundHunt_CritDmgBoostTable.Get(); }
    int getCurrentTurnValue() const { return currentTurn; }
    int getNecessaryTurnValue() const { return necessaryTurn; }

    int& getCurrentTurn() { return currentTurn; }
    int& getNecessaryTurn() { return necessaryTurn; }

private:
    LightconeTable NinjaRecordSoundHunt_HpRateTable;
    LightconeTable NinjaRecordSoundHunt_CritDmgBoostTable;
    int currentTurn = 0;
    int necessaryTurn = 2;
};
