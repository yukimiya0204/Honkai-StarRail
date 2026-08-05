#pragma once

#include "../../Enemy.h"

enum{
    BARRAGE,
    COVERINGSUPPORT,
    SILVERMANECANNONEER_MAX
};

class SilvermaneCannoneer : public Enemy {
public:
    SilvermaneCannoneer();
    ~SilvermaneCannoneer() override;

    void act(std::vector<Character*>& party, std::vector<Enemy*>& enemies) override;
    void followUp(Character& target, std::vector<Character*>& party, std::vector<Enemy*>& enemies, int select) override;
    void Barrage(std::vector<Character*>& party, std::vector<Enemy*>& enemies, int idx);
    void CoveringSupport(std::vector<Character*>& party, std::vector<Enemy*>& enemies, int idx);

};

