#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/abundance/quidProQuoTables/QuidProQuoTables.h"
class QuidProQuo : public LightCone {
public:
    QuidProQuo(int rank);
    void onEquip(BattleContext& ctx) override;
    void onMyTurnStart(BattleContext& ctx) override;
private:

    QuidProQuoTables mTable;
};