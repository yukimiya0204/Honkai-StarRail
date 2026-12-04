#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : FlamesAfarTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDmgBoostTables
// @func : Get
// @func : getHealRateValue
// @func : getThresholdValue
// @func : getCurrentHpValue
// @func : getNecessaryTurnValue
// @func : getCurrentTurnValue
// @func : getHealRate
// @func : getThreshold
// @func : getCurrentHp
// @func : getNecessaryTurn
// @func : getCurrentTurn

class FlamesAfarTables : public lightconeTable {
public:
    FlamesAfarTables();
    ~FlamesAfarTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return flamesAfar_DmgBoostTable.Get(); }
    float getHealRateValue() const { return healRate; }
    float getThresholdValue() const { return threshold; }
    int getCurrentHpValue() const { return currentHp; }
    int getNecessaryTurnValue() const { return necessaryTurn; }
    int getCurrentTurnValue() const { return currentTurn; }

    float& getHealRate() { return healRate; }
    float& getThreshold() { return threshold; }
    int& getCurrentHp() { return currentHp; }
    int& getNecessaryTurn() { return necessaryTurn; }
    int& getCurrentTurn() { return currentTurn; }

private:
    LightconeTable flamesAfar_DmgBoostTable;
    float healRate = 0.15f;
    float threshold = 0.25f;
    int currentHp = 0;
    int necessaryTurn = 3;
    int currentTurn = 0;
};
