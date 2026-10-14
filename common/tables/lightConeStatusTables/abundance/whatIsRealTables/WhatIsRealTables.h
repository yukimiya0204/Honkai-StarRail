/*
lightconeStatusのhファイルそれぞれの中身の例はこのようになる
以下に内容を文章の説明としてまとめておく。

#pragma once

#include "../../../LightConeTable.h"
class WhatIsRealTables : public LightConeTable {
public:
    WhatIsRealTables();
    ~WhatIsRealTables();

    void Inititalize(int* level) override;

    float getBreakEffectTable() const { return WhatIsReal_BreakEffectTable.Get(); };
    float getHealRateTable() const { return WhatIsReal_HealRateTable.Get(); };
    float getHealValue() const { return HealValue; };
    
private:
    TrajectoryTable WhatIsReal_BreakEffectTable;
    TrajectoryTable WhatIsReal_HealRateTable;

    float HealValue = 800.0f;
};

#pragma onceはすべてのlightConeStatusのhファイルで固定。
#include も同様。

派生クラス名はlightConeの名前Tables　にすること。
コンストラクタとデストラクタの名前もいうまでもなく同様である。
Initialize関数の宣言もすべてのhファイルで行う。

対象となるlightConeのhファイルを調べ（この場合はWhatIsReal.h）、
中に
float WhatIsReal::getHealRate() const
{
    const float table[] = {0.02f, 0.025f, 0.03f, 0.035f, 0.04f};
    return table[rank - 1];
}
上記のようなtableの要素を返す関数があるとき、
その関数名を用いて、
float getHealRateTables() const　と宣言し、
中身は{ return そのlightconeの名前_ 先ほどの関数名からgetとTablesを消した名前(今回はHealRate) Tables.Get();　}　とする。

privateには
さきほどreturn　の対象とした名前(.Get()が含まれない名前)を用いて、
TrajectoryTableのインスタンスとして作成する。

また、lightConeのhファイル(今回の場合はWhatIsReal.h)をみて、float や int で
ただ宣言されている変数があるかを調べる。
ある場合はその変数名をそのまま用いてprivateの中に初期化と初期値(変更はできない)を宣言する。
そして、この変数にもgetできる関数をさきほどの配列の要素を取得するための関数のしたにすべて
宣言するようにすること
*/
#pragma once

#include "../../../LightConeTable.h"
class WhatIsRealTables : public LightConeTable {
public:
    WhatIsRealTables();
    ~WhatIsRealTables();

    void Inititalize(int* level) override;

    float getBreakEffectTable() const { return WhatIsReal_BreakEffectTable.Get(); };
    float getHealRateTable() const { return WhatIsReal_HealRateTable.Get(); };
    float getHealValue() const { return HealValue; };
    
private:
    TrajectoryTable WhatIsReal_BreakEffectTable;
    TrajectoryTable WhatIsReal_HealRateTable;

    float HealValue = 800.0f;
};
