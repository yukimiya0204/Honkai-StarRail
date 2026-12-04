#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/hunt/adversarialTables/AdversarialTables.h"
//@class : Adversarial :
//
//@class : detail
// @@
//
//@class public
// @func : onWarmerKill

class Adversarial : public Lightcone {
public:
    Adversarial(int rank);

    void onWarmerKill(BattleConte//@class : Adversarial :
//
//@class : detail
// @@
//
//@class public

xt& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;

private:

    AdversarialTables mTable;
};
