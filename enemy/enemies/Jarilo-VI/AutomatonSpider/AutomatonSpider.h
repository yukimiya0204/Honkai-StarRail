#pragma once

#include "..\..\..\Enemy.h"

enum{
    RAM,
    TIMEMODULE,
    AUTOMATONSPIDER_MAX
};

class AutomatonSpider : public Enemy {
public:
    AutomatonSpider();
    ~AutomatonSpider() override;

    void act(BattleContext& ctx) override;
    void IfKilledEnemy(BattleContext& ctx)  override;
    void Ram_Act(BattleContext& ctx);
    void SelfExplotionModule_Act(BattleContext& ctx);
    
private:
    float RamPercent;//Ramの攻撃力の何パーセント使うか
    bool isModule;//自己爆発モジュール状態かどうか

    
};
