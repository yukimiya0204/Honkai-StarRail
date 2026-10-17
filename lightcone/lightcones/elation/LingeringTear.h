#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/elation/lingeringTearTables/LingeringTearTables.h"
class LingeringTear : public lightcone {
public:
    LingeringTear(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:
    

    LingeringTearTables mTable;
};
