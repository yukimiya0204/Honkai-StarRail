#pragma once

#include <vector>
//@class : TrajectoryTable :
//
//@class : detail
// @@
//
//@class public
// @func : Initialize
// @func : Get

class TrajectoryTable
{
public:

    void Initialize(std::initializer_list<float> initList, int level) {
        table = initList;
        mlevel = level;
    }
    float Get() const {
        return table[mlevel - 1];
    };
private:
    int mlevel;
    std::vector<float> table;
};