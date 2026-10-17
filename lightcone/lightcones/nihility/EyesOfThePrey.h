#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/nihility/eyesOfThePreyTables/EyesOfThePreyTables.h"
class EyesOfThePrey : public lightcone {
public:
    EyesOfThePrey(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:

    EyesOfThePreyTables mTable;
};