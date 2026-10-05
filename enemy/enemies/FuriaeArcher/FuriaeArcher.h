#pragma once

#include "..\..\Enemy.h"

class FuriaeArcher : public Enemy {
public:
    FuriaeArcher();
    ~FuriaeArcher() override;

    void act(BattleContext& ctx) override;
    int skillHit;
    bool isArmer;
    int ArmerStack; 
};