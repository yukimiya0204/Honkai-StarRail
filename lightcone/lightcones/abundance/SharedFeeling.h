#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/abundance/sharedFeelingTables/SharedFeelingTables.h"
class SharedFeeling : public lightcone {
public:
    SharedFeeling(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    SharedFeelingTables mTable;
};