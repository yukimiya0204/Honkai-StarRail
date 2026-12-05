#pragma once

#include <vector>
//@class : LightconeTable :
//
//@class : detail
// @@
//
//@class public
// @func : Initialize : 重層が1から5の中に含まれるか判定
// @func : level : 重層数
// @func : Get : パラメーター抽出関数

class LightconeTable
{
public:

    void Initialize(std::initializer_list<float> initList, int level) const {
        table = initList;
        if(level < 1 || level > static_cast<int>(initList.size()))
            throw std::out_of_range("Level is out of range");
        mlevel = level;
    }
    float Get() const {
        return table[mlevel - 1];
    };
private:
    mutable int mlevel;
    mutable std::vector<float> table;
};