// include/lightcone/lightcones/InTheNight.h
#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/hunt/inTheNightTables/InTheNightTables.h"
class InTheNight : public Lightcone {
public:
    InTheNight(int rank);
   

    // スキル・奥義使用時にATKブーストを付与
    void onEquip(BattleContext& ctx, CharacterID characterId)    override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
    void onUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;

private:

    void applyCritRateBuff(BattleContext& ctx);
    void applyDmgBoost(BattleContext& ctx);
    void applyUltCritDmgBoost(BattleContext& ctx, Character& character);
    void removeUltCritDmgBoost(BattleContext& ctx, Character& character);

    void applyDmgBoostBuff(BattleContext& ctx, Character& character, int newStacks);
    void applyDmgBoostIfDiffStacks(BattleContext& ctx, Character& character, int newStacks);
    bool isOverThreshold(Character& character);
    bool isDiffStacks(int newStacks);
    int calcStacks(Character& character);
    void clampStacks(int& stacks);

    
    int currentStacks = 0;
    bool isBuffActive = false;

    InTheNightTables mTable;
};