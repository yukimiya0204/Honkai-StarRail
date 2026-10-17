#pragma once

#include "../../../../DamageCalc.h"
#include "../../../../../../common/parameters/enemyParameters/Normal/automatonSpider/AutomatonSpiderTables.h"

class AutomatonSpiderDamageCalc : public DamageCalc {
public:
	AutomatonSpiderDamageCalc();
	~AutomatonSpiderDamageCalc();

	AutomatonSpiderTables mTable;

    float EnemyDamage(Character* c, Enemy* e, ActType type, int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
private:
    float SelfExplodingModule(Character* c, Enemy* e, 
        int HitCount, 
        bool isCrit, BattleContext& ctx);
    float Ram(Character* c, Enemy* e, 
        int HitCount, 
        bool isCrit, BattleContext& ctx);
    float ChainsOfDestruction_Left(Character* c, Enemy* e, 
        int HitCount, 
        bool isCrit, BattleContext& ctx);
    float ChainsOfDestruction_Right(Character* c, Enemy* e, 
        int HitCount, 
        bool isCrit, BattleContext& ctx);
};
