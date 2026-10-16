#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/elation/lingeringTearTables/LingeringTearTables.h"
class LingeringTear : public LightCone {
public:
    LingeringTear(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:
    

    LingeringTearTables mTable;
};
