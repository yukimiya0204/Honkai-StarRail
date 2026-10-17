#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/hunt/arrowsTables/ArrowsTables.h"
class Arrows : public lightcone {
public:
    Arrows(int rank);

    // 戦闘開始時にCRIT率をブースト
    void onEquip(BattleContext& ctx, CharacterID characterId)    override;

private:


    ArrowsTables mTable;
};
