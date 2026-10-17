#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/hunt/adversarialTables/AdversarialTables.h"
class Adversarial : public LightCone {
public:
    Adversarial(int rank);

    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;

private:

    AdversarialTables mTable;
};
