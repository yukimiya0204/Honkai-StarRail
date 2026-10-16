#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/abundance/multiplicationTables/MultiplicationTables.h"
class Multiplication : public LightCone {
public:
    Multiplication(int rank);
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    MultiplicationTables mTable;
};
