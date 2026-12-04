#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/abundance/quidProQuoTables/QuidProQuoTables.h"
//@class : QuidProQuo :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class QuidProQuo : public Lightcone {
public:
    QuidProQuo(int rank);
    void onEquip(BattleContext& ct//@class : QuidProQuo :
//
//@class : detail
// @@
//
//@class public

x, CharacterID characterId) override;
    void onMyTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:

    QuidProQuoTables mTable;
};