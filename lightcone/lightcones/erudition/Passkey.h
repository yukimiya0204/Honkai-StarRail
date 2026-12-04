#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/erudition/passkeyTables/PasskeyTables.h"
//@class : Passkey :
//
//@class : detail
// @@
//
//@class public
// @func : onWarmerSkillEnd

class Passkey : public Lightcone {
public:
    Passkey(int rank);
    void onWarmerSkillEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onEquip(CharacterID characterId) override;
    void onMyTurnStart(CharacterID characterId) override;

private:
    
    PasskeyTables mTable;bool wasActivated;
};
