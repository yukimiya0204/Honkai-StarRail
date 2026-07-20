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

private:
    float RamPercent;

    int selection;
    
};
