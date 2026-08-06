#pragma once

#include "../../Enemy.h"

enum{
    RAM,
    TIMEMODULE,
    AUTOMATONSPIDER_MAX
};

class AutomatonSpider : public Enemy {
public:
    AutomatonSpider();
    ~AutomatonSpider() override;

    void act(std::vector<Character*>& party, std::vector<Enemy*>& enemies) override;
    void IfKilledEnemy(std::vector<Character*>& party, std::vector<Enemy*>& enemies)  override;
    void Ram_Act(std::vector<Character*>& party, std::vector<Enemy*>& enemies);
    void SelfExplotionModule_Act(std::vector<Character*>& party, std::vector<Enemy*>& enemies);
    
private:
    float RamPercent;//Ramの攻撃力の何パーセント使うか
    bool isModule;//自己爆発モジュール状態かどうか

    
};
