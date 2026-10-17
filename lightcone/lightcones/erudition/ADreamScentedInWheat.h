#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/erudition/aDreamScentedInWheatTables/ADreamScentedInWheatTables.h"
class ADreamScentedInWheat : public lightcone {
public:
    ADreamScentedInWheat(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:

    ADreamScentedInWheatTables mTable;
};