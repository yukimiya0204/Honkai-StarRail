#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/destruction/ninjaRecordSoundHuntTables/NinjaRecordSoundHuntTables.h"
//@class : NinjaRecordSoundHunt :
//
//@class : detail
// @@
//
//@class public
// @func : applyCritDmgBuff

class NinjaRecordSoundHunt : public Lightcone {
public:
    NinjaRecordSoundHunt(int rank);

    void onEquip(CharacterID characterId) override;
    void onWarmerHit(Enemy* enemy, CharacterID characterId) override;
    void onHealEnd(std::vector<Character*>& targetCharacters, int select, CharacterID characterId) override;
    void onMyTurnStart(CharacterID characterId) override;
private:
    
    NinjaRecordSoundHuntTables mTable;void applyCritDmgBuff();
    bool available = true;
};