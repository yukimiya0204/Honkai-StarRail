#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/harmony/chorusTables/ChorusTables.h"
class Chorus : public lightcone {
public:
    Chorus(int rank);

    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;

private:

    ChorusTables mTable;
};
