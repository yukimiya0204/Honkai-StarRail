#pragma once

#include "../Enemy.h"

enum{
    Ram,
    SelfExplodingModule,
    TimedModule,
    ChainsOfDestruction
};

class AutomatonSpider : public Enemy {
public:
    AutomatonSpider();
    ~AutomatonSpider() override;

    void act(std::vector<Character*>& party, std::vector<Enemy*>& enemies) override;
    void IfKilledEnemy(std::vector<Character*>& party, std::vector<Enemy*>& enemies) override;
    void Ram_Act(std::vector<Character*>& party, std::vector<Enemy*>& enemies);
    void SelfExplotionModule_Act(std::vector<Character*>& party, std::vector<Enemy*>& enemies);
    
private:
    float RamPercent;//Ramの攻撃力の何パーセント使うか
    int selection;//選択肢の数
    bool isModule;//自己爆発モジュール状態かどうか

    
};
