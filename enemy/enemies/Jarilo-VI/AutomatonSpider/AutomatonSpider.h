#pragma once
#include "..\..\..\Enemy.h"
#include "..\..\..\..\common\parameters\enemyParameters\Normal\automatonSpider\AutomatonSpiderTables.h"
#include "..\..\..\..\battle\calcs\damageCalcs\enemiesCalc\Normal\AutomatonSpider\AutomatonSpiderDamageCalc.h"

enum{
    RAM,
    TIMEMODULE,
    AUTOMATONSPIDER_MAX
};
//@class : AutomatonSpider :
//
//@class : detail
// @@
//
//@class public
// @func : Ram_Act
// @func : SelfExplotionModule_Act

class AutomatonSpider : public Enemy {
public:
    AutomatonSpider();
    ~AutomatonSpider() override;
    AutomatonSpiderDamageCalc mDamageCalc;

    void act() override;
    void IfKilledEnemy()  override;
    void Ram_Act();
    void SelfExplotionModule_Act();
    
private:
    float ramPercent;//Ramの攻撃力の何パーセント使うか
    bool isModule;//自己爆発モジュール状態かどうか
    AutomatonSpiderTables mTable;
};
