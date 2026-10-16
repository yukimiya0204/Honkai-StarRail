#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/abundance/postOpConversationTables/PostOpConversationTables.h"
class PostOpConversation : public LightCone {
public:
    PostOpConversation(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    private:

    PostOpConversationTables mTable;
};