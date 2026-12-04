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
    void onEquip(CharacterID characterId) override;
    void onMyTurnStart(CharacterID characterId) override;
private:

    QuidProQuoTables mTable;
};