#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/abundance/multiplicationTables/MultiplicationTables.h"
class Multiplication : public lightcone {
public:
    Multiplication(int rank);
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    MultiplicationTables mTable;
};
