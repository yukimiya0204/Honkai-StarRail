#pragma once

#include "../../../CharacterTable.h"
//@class : FuriaeArcherTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAttackRate1
// @func : getAttackRate2

class FuriaeArcherTables : public CharacterTable {
public:
    FuriaeArcherTables() = default;
    ~FuriaeArcherTables() = default;
    void Inititalize(Status*) override {}

    float getAttackRate1() const { return attackRate1; }
    float getAttackRate2() const { return attackRate2; }
private:
    float attackRate1 = 2.50f;
    float attackRate2 = 1.50f;
};

//まだ完成ではない。　ウォーアーマーの情報は追加する必要がある。