#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/preservation/landausChoiceTables/LandausChoiceTables.h"
class LandausChoice : public Lightcone {
public:
    LandausChoice(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:

    LandausChoiceTables mTable;
};