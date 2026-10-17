#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/abundance/quidProQuoTables/QuidProQuoTables.h"
class QuidProQuo : public Lightcone {
public:
    QuidProQuo(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onMyTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:

    QuidProQuoTables mTable;
};