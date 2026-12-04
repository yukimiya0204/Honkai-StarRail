#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/abundance/dreamsMontageTables/DreamsMontageTables.h"
//@class : DreamsMontage :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class DreamsMontage : public Lightcone {
public:
    DreamsMontage(int rank);
    void onEquip(CharacterID characterId) override;
    void onMyTurnStart(CharacterID characterId) override;
    void onWarmerInspectEnemyEnd(Enemy* enemy, CharacterID characterId) override;
private:    

    DreamsMontageTables mTable;
};