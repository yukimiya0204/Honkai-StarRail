#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/destruction/flamesAfarTables/FlamesAfarTables.h"
class FlamesAfar : public LightCone {
public:
    FlamesAfar(int rank);
    void onWarmerHit(BattleContext& ctx, Enemy* enemy) override;
    void onEquip(BattleContext& ctx) override;
    void onMyTurnStart(BattleContext& ctx) override;
private:
    
    FlamesAfarTables mTable;bool available;
};