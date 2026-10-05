#pragma once

#include "..\..\Enemy.h"

class Test : public Enemy {
public:
    Test();
    ~Test() override;

    void act(BattleContext& ctx) override;

};