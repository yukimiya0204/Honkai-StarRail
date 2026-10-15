#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/hunt/seeYouAtTheEndTables/SeeYouAtTheEndTables.h"
class SeeYouAtTheEnd : public LightCone {
public:
    SeeYouAtTheEnd(int rank);
    void onEquip(BattleContext& ctx) override;
private:

    SeeYouAtTheEndTables mTable;
};