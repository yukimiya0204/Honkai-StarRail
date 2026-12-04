#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/harmony/danceDanceDanceTables/DanceDanceDanceTables.h"
//@class : DanceDanceDance :
//
//@class : detail
// @@
//
//@class public

class DanceDanceDance : public Lightcone {
public:
    DanceDanceDance(int rank);
    void onWarmerUltimate(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    DanceDanceDanceTables mTable;
};