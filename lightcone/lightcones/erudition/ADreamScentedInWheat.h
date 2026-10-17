#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/erudition/aDreamScentedInWheatTables/ADreamScentedInWheatTables.h"
class ADreamScentedInWheat : public LightCone {
public:
    ADreamScentedInWheat(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:

    ADreamScentedInWheatTables mTable;
};