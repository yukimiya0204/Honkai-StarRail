#pragma once

#include "..\..\Lightcone.h"

lightcone
#include "../../../common/parlightconeightconeParameters/harmony/pastAndFutureTables/PastAndFutureTables.h"
class PastAndFuture : public LightCone {
public:
    PastAndFuture(int rank);
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    PastAndFutureTables mTable;Character* getNextAlly(BattleContext& ctx) const;
};