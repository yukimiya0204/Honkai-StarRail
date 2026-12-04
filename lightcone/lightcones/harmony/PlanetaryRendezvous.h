#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/harmony/planetaryRendezvousTables/PlanetaryRendezvousTables.h"
//@class : PlanetaryRendezvous :
//
//@class : detail
// @@
//
//@class public

class PlanetaryRendezvous : public Lightcone {
public:
    PlanetaryRendezvous(int rank);
  void onEquip(CharacterID characterId) override;
    void onAttackEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    PlanetaryRendezvousTables mTable;bool isActivated = false;
};