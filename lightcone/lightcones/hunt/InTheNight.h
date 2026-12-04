// include/lightcone/lightcones/InTheNight.h
#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/hunt/inTheNightTables/InTheNightTables.h"
//@class : InTheNight :
//
//@class : detail
// @@
//
//@class public
// @func : applyCritRateBuff
// @func : applyDmgBoost
// @func : applyUltCritDmgBoost
// @func : removeUltCritDmgBoost
// @func : applyDmgBoostBuff
// @func : applyDmgBoostIfDiffStacks
// @func : isOverThreshold
// @func : isDiffStacks
// @func : calcStacks
// @func : clampStacks

class InTheNight : public Lightcone {
public:
    InTheNight(int rank);
   

    // スキル・奥義使用時にATKブーストを付与
    void onEquip(CharacterID characterId)    override;
    void onTurnStart(CharacterID characterId) override;
    void onUltimate(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onUltimateEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;

private:

    void applyCritRateBuff();
    void applyDmgBoost();
    void applyUltCritDmgBoost(Character& character);
    void removeUltCritDmgBoost(Character& character);

    void applyDmgBoostBuff(Character& character, int newStacks);
    void applyDmgBoostIfDiffStacks(Character& character, int newStacks);
    bool isOverThreshold(Character& character);
    bool isDiffStacks(int newStacks);
    int calcStacks(Character& character);
    void clampStacks(int& stacks);

    
    int currentStacks = 0;
    bool isBuffActive = false;

    InTheNightTables mTable;
};