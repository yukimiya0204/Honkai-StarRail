#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/nihility/eyesOfThePreyTables/EyesOfThePreyTables.h"
class EyesOfThePrey : public LightCone {
public:
    EyesOfThePrey(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:

    EyesOfThePreyTables mTable;
};