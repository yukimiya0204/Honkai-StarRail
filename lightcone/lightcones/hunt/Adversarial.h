#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/hunt/adversarialTables/AdversarialTables.h"
class Adversarial : public Lightcone {
public:
    Adversarial(int rank);

    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;

private:

    AdversarialTables mTable;
};
