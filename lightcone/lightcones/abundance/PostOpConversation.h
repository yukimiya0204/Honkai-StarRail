#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/abundance/postOpConversationTables/PostOpConversationTables.h"
class PostOpConversation : public LightCone {
public:
    PostOpConversation(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    private:

    PostOpConversationTables mTable;
};