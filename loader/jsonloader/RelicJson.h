#pragma once

#include <string>
#include <vector>
#include <unordered_map>   // ← 追加

#include "../JsonLoader.h"
#include "../../relic/Relic.h"        // ← 追加（Relic構造体）
#include "../../relic/RelicSet.h"     // RelicSetDefh"

class RelicJson : public JsonLoader{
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