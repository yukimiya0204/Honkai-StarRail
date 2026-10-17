#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/harmony/pastAndFutureTables/PastAndFutureTables.h"
class PastAndFuture : public Lightcone {
public:
    PastAndFuture(int rank);
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    PastAndFutureTables mTable;Character* getNextAlly(BattleContext& ctx) const;
};