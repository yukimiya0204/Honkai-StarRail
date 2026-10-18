#include <fstream>

#include "RelicJson.h"



// ===================================
// 文字列 → SubStatType
// ===================================
SubStatusType RelicJson::stringToSubStatusType(const std::string& str) {
    if (str == "HP_FLAT")      return SUBSTAT_HP_FLAT;
    if (str == "HP_PERCENT")   return SUBSTAT_HP_PERCENT;
    if (str == "ATK_FLAT")     return SUBSTAT_ATK_FLAT;
    if (str == "ATK_PERCENT")  return SUBSTAT_ATK_PERCENT;
    if (str == "DEF_FLAT")     return SUBSTAT_DEF_FLAT;
    if (str == "DEF_PERCENT")  return SUBSTAT_DEF_PERCENT;
    if (str == "SPD")          return SUBSTAT_SPD;
    if (str == "CRIT_RATE")    return SUBSTAT_CRIT_RATE;
    if (str == "CRIT_DMG")     return SUBSTAT_CRIT_DMG;
    if (str == "BREAK_EFF")    return SUBSTAT_BREAK_EFF;
    return SUBSTAT_HP_FLAT;
}

// ===================================
// 遺物を読む
// ===================================
std::vector<Relic> RelicJson::loadRelics(
    const std::string& characterName
) {
    std::vector<Relic> relics;

    std::ifstream file(dataPath("relics.json"));
    if (!file.is_open()) {
        printf("[JsonLoader] relics.json が開けない\n");
        return relics;
    }

    json j;
    try { file >> j; } catch (...) { return relics; }

    for (const auto& item : j["relics"]) {
        
        if(item.value("owner", "") != characterName) continue;
        Relic r = Relic_init();


        r.name          = item.value("name",  "");
        r.slot          = (RelicSlot)item.value("slot",  0);
        r.setId         = item.value("setId", -1);
        r.mainStatusType  = stringToSubStatusType(
                              item.value("mainStatusType", "HP_FLAT"));
        r.mainStatusValue = item.value("mainStatusValue", 0.0f);

        // サブステータス
        r.subStatusCount  = 0;
        for (const auto& sub : item["subStats"]) {
            if (r.subStatusCount >= 4) break;
            r.subStatus[r.subStatusCount].type  =
                stringToSubStatusType(sub.value("type", "HP_FLAT"));
            r.subStatus[r.subStatusCount].value =
                sub.value("value", 0.0f);
            r.subStatusCount++;
        }

        relics.push_back(r);
    }

    printf("[JsonLoader] %zu個の遺物を読み込みました\n",
        relics.size());

    return relics;
}

Status RelicJson::getSetDef(const json& setdata, const std::string& effectKey){
    Status effect = Status_zero();

    if(!setdata.contains(effectKey)){
        return effect;//effect1またはeffect2が存在しないときにeffectを返す
    }

    const json& e = setdata[effectKey];

    effect.MaxHp        = e.value("MaxHp", 0);
    effect.CurrentHp     = effect.MaxHp;
    effect.Atk            = e.value("Atk", 0);
    effect.Def             = e.value("Def", 0);
    effect.Spd             = e.value("Spd", 0);
    effect.CritRate     = e.value("CritRate", 0.0f);
    effect.CritDmg       = e.value("CritDmg", 0.0f);
    effect.BreakEff      = e.value("BreakEff", 0.0f);
    effect.outGoingHealingBoost = e.value("OutGoingHealingBoost", e.value("HealingBoost", 0.0f));
    effect.inComingHealingBoost = e.value("InComingHealingBoost", 0.0f);
    effect.inComingHealingReduction = e.value("InComingHealingReduction", 0.0f);
    effect.AtkBoost       = e.value("AtkBoost", 0.0f);
    effect.EnergyRegene = e.value("EnergyRegene", 0.0f);
    effect.EffectHit      = e.value("EffectHit", 0.0f);
    effect.EffectRes      = e.value("EffectRes", 0.0f);
    effect.Level             = e.value("Level", 0);
    effect.AbleEP         = e.value("AbleEP", 0.0f);
    effect.MaxEP          = e.value("MaxEP", 0.0f);
    effect.CurrentEP      = effect.MaxEP;

    return effect;

}

//遺物のセット情報を読む
RelicSetDef RelicJson::loadRelicSet(
    const int setId
){
    RelicSetDef set;


    std::ifstream file(dataPath("relicSet.json"));
    if(!file.is_open()){
        //printf("[JsonLoader] relicSet.jsonが開けない\n");
        return set;
    }

    json j;
    try { file >> j; } catch(...) {return set; }

    for(const auto& setdata : j["relicSet"]){

        if(setdata.value("setId", -1) != setId) continue;

        set.setName         = setdata.value("setName", "");
        set.effect1.requireCount = setdata.value("e1_requireCount", 0);
        set.effect2.requireCount = setdata.value("e2_requireCount", 0);
        
        set.effect1.bonusStatus = getSetDef(setdata, "effect1");
        set.effect2.bonusStatus = getSetDef(setdata, "effect2");

        break;
    }

    return set;
}
