#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/nihility/voidTables/VoidTables.h"
class Void : public Lightcone {
public:
    Void(int rank);
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;

private:

    VoidTables mTable;
};
