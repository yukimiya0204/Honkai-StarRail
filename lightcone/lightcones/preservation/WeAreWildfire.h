#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/preservation/weAreWildfireTables/WeAreWildfireTables.h"
class WeAreWildfire : public Lightcone {
public:
    WeAreWildfire(int rank);
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
private:

    WeAreWildfireTables mTable;
};