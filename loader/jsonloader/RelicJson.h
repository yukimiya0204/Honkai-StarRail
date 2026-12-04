#pragma once

#include <string>
#include <vector>
#include <unordered_map>   // ← 追加

#include "..\JsonLoader.h"
#include "..\..\relic\Relic.h"        // ← 追加（Relic構造体）
#include "..\..\relic\RelicSet.h"     // RelicSetDefh"

class RelicJson : public JsonLo//@class : RelicJson :
//
//@class : detail
// @@
//
//@class public

ader{
public : 
    // relics.json からキャラの遺物を読む
    static std::vector<Relic> loadRelics(const std::string& characterName);
    
    //relicSet.jsonから遺物のセット効果を読む
    static RelicSetDef loadRelicSet(const int setId);

private: 
    //指定したsetId・指定したeffect("effect1" or "effect2")のbonusStatusを読む
    static Status getSetDef(const json& setdata, const std::string& effectKey);

    // 文字列からSubStatTypeに変換
    static SubStatusType stringToSubStatusType(const std::string& str);

    
};

//　情報入力　遺物セット名、
// 一つに対して　遺物箇所、メインステータス、サブステータス4つ   

/*
画面構成


キャラクター 1, 2, 3, 4
遺物　: 部位4つ
オーナメント : ２つ

画面に関しては
右上に遺物のメイスステとサブすての設定。　
右下にセット効果詳細を記述
セット効果は２つ　と　４つの時があり、それぞれの条件を達成したときに
緑色に光るようにする。

*/