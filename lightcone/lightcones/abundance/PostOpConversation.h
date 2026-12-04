#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/abundance/postOpConversationTables/PostOpConversationTables.h"
//@class : PostOpConversation :
//
//@class : detail
// @@
//
//@class public

class PostOpConversation : public Lightcone {
public:
    PostOpConversation(int rank);
  void onEquip(CharacterID characterId) override;
    void onWarmerUltimate(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onWarmerUltimateEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    private:

    PostOpConversationTables mTable;
};