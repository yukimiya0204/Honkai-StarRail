#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/hunt/seeYouAtTheEndTables/SeeYouAtTheEndTables.h"
class SeeYouAtTheEnd : public Lightcone {
public:
    SeeYouAtTheEnd(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:

    SeeYouAtTheEndTables mTable;
};