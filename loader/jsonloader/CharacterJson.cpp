#include <fstream>

#include "CharacterJson.h"



// ===================================
// キャラのステータスを読む
// ===================================
Status CharacterJson::loadCharacterStatus(const std::string& name) {

    Status s = Status_init();
    s.name = name;

    // ファイルを開く
    std::ifstream file(dataPath("characters.json"));
    if (!file.is_open()) {
        //printf("[JsonLoader] characters.json が開けない\n");
        return s;
    }

    // パース
    json j;
    try {
        file >> j;
    } catch (...) {
        //printf("[JsonLoader] characters.json のパース失敗\n");
        return s;
    }

    // キャラ名が存在するか確認
    if (!j.contains(name)) {
        //printf("[JsonLoader] %s が見つからない\n", name.c_str());
        return s;
    }

    // ステータスを読み込む
    const json& data = j[name];
    s.hp     = data.value("Hp",    0);
    s.MaxHp = s.hp;
    s.CurrentHp = s.hp;
    s.Level     = data.value("level",    1);
    s.Atk       = data.value("Atk",      0);
    s.Def       = data.value("Def",      0);
    s.spd       = data.value("Spd",      0);
    s.critRate  = data.value("CritRate", 0.05f);
    s.CritDmg   = data.value("CritDmg",  0.50f);
    s.maxEP     = data.value("MaxEP",    0.0f);
    s.ableEP    = data.value("AbleEP",   0.0f);

        // 基本ステータス・アドバンス系
    s.breakEff      = data.value("BreakEff", 0.0f);
    s.outGoingHealingBoost = data.value("OutGoingHealingBoost", data.value("HealingBoost", 0.0f));
    s.inComingHealingBoost = data.value("InComingHealingBoost", 0.0f);
    s.inComingHealingReduction = data.value("InComingHealingReduction", 0.0f);
    s.energyRegene  = data.value("EnergyRegene", 1.0f); // 初期値1.0fのためそのまま維持
    s.EffectHit     = data.value("EffectHit", 0.0f);
    s.effectRes     = data.value("EffectRes", 0.0f);
    s.bleed_RES      = data.value("Bleed_RES", 0.0f);
    s.burn_RES       = data.value("Burn_RES", 0.0f);
    s.frozen_RES     = data.value("Frozen_RES", 0.0f);
    s.shock_RES      = data.value("Shock_RES", 0.0f);
    s.windShear_RES  = data.value("WindSheer_RES", 0.0f);
    s.entanglement_RES = data.value("Entanglement_RES", 0.0f);
    s.imprisonment_RES = data.value("Imprisonment_RES", 0.0f);
    s.controlEffects_RES = data.value("ControlEffects_RES", 0.0f);
    s.elation       = data.value("Elation", 0.0f);

    s.shield        = data.value("Shield", 0.0f);
    s.maxShield     = s.MaxHp;

    s.atkBoost      = data.value("AtkBoost", 0.0f);
    s.defBoost      = data.value("DefBoost", 0.0f);
    s.hpBoost       = data.value("HpBoost", 0.0f);
    s.spdBoost      = data.value("SpdBoost", 0.0f);

    // 属性与ダメージ％
    s.fire_DMG_Boost      = data.value("Fire_DMG_Boost", 0.0f);
    s.ice_DMG_Boost       = data.value("Ice_DMG_Boost", 0.0f);
    s.lightning_DMG_Boost = data.value("Lightning_DMG_Boost", 0.0f);
    s.wind_DMG_Boost      = data.value("Wind_DMG_Boost", 0.0f);
    s.imaginary_DMG_Boost = data.value("Imaginary_DMG_Boost", 0.0f);
    s.quantum_DMG_Boost   = data.value("Quantum_DMG_Boost", 0.0f);
    s.physical_DMG_Boost  = data.value("Physical_DMG_Boost", 0.0f);

    // 与ダメージバフ％
    s.basic_DMG_Boost      = data.value("Basic_DMG_Boost", 0.0f);
    s.skill_DMG_Boost      = data.value("Skill_DMG_Boost", 0.0f);
    s.ult_DMG_Boost        = data.value("Ult_DMG_Boost", 0.0f);
    s.follow_DMG_Boost     = data.value("Follow_DMG_Boost", 0.0f);
    s.dot_DMG_Boost        = data.value("Dot_DMG_Boost", 0.0f);
    s.additional_DMG_Boost = data.value("Additional_DMG_Boost", 0.0f);

    // 防御無視
    s.def_Ignore = data.value("def_Ignore", 0.0f);

    // 属性耐性貫通％
    s.fire_RES_PEN      = data.value("Fire_RES_PEN", 0.0f);
    s.ice_RES_PEN       = data.value("Ice_RES_PEN", 0.0f);
    s.lightning_RES_PEN = data.value("Lightning_RES_PEN", 0.0f);
    s.wind_RES_PEN      = data.value("Wind_RES_PEN", 0.0f);
    s.imaginary_RES_PEN = data.value("Imaginary_RES_PEN", 0.0f);
    s.quantum_RES_PEN   = data.value("Quantum_RES_PEN", 0.0f);
    s.physical_RES_PEN  = data.value("Physical_RES_PEN", 0.0f);

    // 属性耐性
    s.fire_RES      = data.value("Fire_RES", 0.0f);
    s.ice_RES       = data.value("Ice_RES", 0.0f);
    s.lightning_RES = data.value("Lightning_RES", 0.0f);
    s.wind_RES      = data.value("Wind_RES", 0.0f);
    s.imaginary_RES = data.value("Imaginary_RES", 0.0f);
    s.quantum_RES   = data.value("Quantum_RES", 0.0f);
    s.physical_RES  = data.value("Physical_RES", 0.0f);

    // 属性被ダメージボーナス
    s.fire_DMG_Taken      = data.value("Fire_DMG_Taken", 0.0f);
    s.ice_DMG_Taken       = data.value("Ice_DMG_Taken", 0.0f);
    s.lightning_DMG_Taken = data.value("Lightning_DMG_Taken", 0.0f);
    s.wind_DMG_Taken      = data.value("Wind_DMG_Taken", 0.0f);
    s.imaginary_DMG_Taken = data.value("Imaginary_DMG_Taken", 0.0f);
    s.quantum_DMG_Taken   = data.value("Quantum_DMG_Taken", 0.0f);
    s.physical_DMG_Taken  = data.value("Physical_DMG_Taken", 0.0f);

    // そのほかの被ダメージボーナス
    s.basic_DMG_Taken      = data.value("Basic_DMG_Taken", 0.0f);
    s.skill_DMG_Taken      = data.value("Skill_DMG_Taken", 0.0f);
    s.ult_DMG_Taken        = data.value("Ult_DMG_Taken", 0.0f);
    s.follow_DMG_Taken     = data.value("Follow_DMG_Taken", 0.0f);
    s.dot_DMG_Taken        = data.value("Dot_DMG_Taken", 0.0f);
    s.additional_DMG_Taken = data.value("Additional_DMG_Taken", 0.0f);

    s.dmg_Migration = data.value("Dmg_Migration", 0.0f);
    s.weaken        = data.value("Weaken", 0.0f);

    s.AggroModifier = data.value("AggroModifier", 0.0f);

    printf("[JsonLoader] %s のステータスを読み込みました\n",
        name.c_str());

      // ★デバッグ：Statusに代入された後の値を出力
    printf("[aaaaa] 代入後 MaxHp=%d Atk=%d Def=%d Spd=%d CritRate=%5f,CritDmg=%5f. MaxEP = %5f\n",
       s.MaxHp, s.Atk, s.Def, s.spd, s.critRate, s.CritDmg, s.maxEP);


    return s;
}



// ===================================
// 敵のステータスを読む
// ===================================
Status CharacterJson::loadEnemyStatus(const std::string& name) {

    Status s = Status_init();

    std::ifstream file(dataPath("enemies.json"));
    if (!file.is_open()) {
        //printf("[JsonLoader] enemies.json が開けない\n");
        return s;
    }

    json j;
    try {
        file >> j;
    } catch (...) {
        //printf("[JsonLoader] enemies.json のパース失敗\n");
        return s;
    }

    if (!j.contains(name)) {
        //printf("[JsonLoader] 敵 %s が見つからない\n", name.c_str());
        return s;
    }

    const json& data = j[name];
    s.hp            = data.value("Hp",     0);
    s.MaxHp         = s.hp;
    s.CurrentHp     = s.hp;
    s.Level         = data.value("level",    1);
    s.Atk           = data.value("Atk",       0);
    s.Def           = 200 + 10 * s.Level;
    s.spd           = data.value("Spd",       0);
    s.Toughness     = data.value("toughness", 0.0f);
    s.MaxToughness  = s.Toughness;

    s.EffectHit     = data.value("EffectHit", 0.0f);
    s.effectRes     = data.value("EffectRes", 0.0f);
    s.bleed_RES      = data.value("Bleed_RES",  0.0f);
    s.burn_RES       = data.value("Burn_RES", 0.0f);
    s.frozen_RES     = data.value("Frozen_RES", 0.0f);
    s.shock_RES      = data.value("Shock_RES", 0.0f);
    s.windShear_RES  = data.value("WindSheer_RES", 0.0f);
    s.entanglement_RES = data.value("Entanglement_RES", 0.0f);
    s.imprisonment_RES = data.value("Imprisonment_RES", 0.0f);
    s.controlEffects_RES = data.value("ControlEffects_RES", 0.0f);

    // 属性耐性
    s.fire_RES      = data.value("Fire_RES", 0.0f);
    s.ice_RES       = data.value("Ice_RES", 0.0f);
    s.lightning_RES = data.value("Lightning_RES", 0.0f);
    s.wind_RES      = data.value("Wind_RES", 0.0f);
    s.imaginary_RES = data.value("Imaginary_RES", 0.0f);
    s.quantum_RES   = data.value("Quantum_RES", 0.0f);
    s.physical_RES  = data.value("Physical_RES", 0.0f);

    printf("[JsonLoader] 敵 %s のステータスを読み込みました\n",
       name.c_str());

    return s;
}

// ===================================
// 敵の弱点属性を読む
// ===================================
void CharacterJson::loadEnemyWeakness(
    const std::string& name,
    std::vector<Element>& weakList,
    int&     weakCount
) {
    weakList.clear();
    weakCount = 0;

    std::ifstream file(dataPath("enemies.json"));
    if (!file.is_open()) return;

    json j;
    try { file >> j; } catch (...) { return; }
    if (!j.contains(name)) return;

    const json& elems = j[name]["weakElements"];
    for (const auto& e : elems) {
        weakList.push_back(stringToElement(e.get<std::string>()));
        ++weakCount;
    }

    printf("[JsonLoader] 敵 %s の弱点を %d 個読み込みました\n",
        name.c_str(), weakCount);
}
