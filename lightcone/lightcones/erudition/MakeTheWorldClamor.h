#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/erudition/makeTheWorldClamorTables/MakeTheWorldClamorTables.h"
class MakeTheWorldClamor : public Lightcone {
public:
    MakeTheWorldClamor(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
private:

    MakeTheWorldClamorTables mTable;
};