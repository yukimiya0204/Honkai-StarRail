#include <fstream>

#include "CharacterJson.h"



// ===================================
// キャラのステータスを読む
// ===================================
Status CharacterJson::loadCharacterStatus(const std::string& name) {

    Status s = Status_init();

    // ファイルを開く
    std::ifstream file(dataPath("characters.json"));
    if (!file.is_open()) {
        printf("[JsonLoader] characters.json が開けない\n");
        return s;
    }

    // パース
    json j;
    try {
        file >> j;
    } catch (...) {
        printf("[JsonLoader] characters.json のパース失敗\n");
        return s;
    }

    // キャラ名が存在するか確認
    if (!j.contains(name)) {
        printf("[JsonLoader] %s が見つからない\n", name.c_str());
        return s;
    }

    // ステータスを読み込む
    const json& data = j[name];
    s.MaxHp     = data.value("MaxHp",    0);
    s.CurrentHp = s.MaxHp;
    s.Level     = data.value("level",    1);
    s.Atk       = data.value("Atk",      0);
    s.Def       = data.value("Def",      0);
    s.Spd       = data.value("Spd",      0);
    s.CritRate  = data.value("CritRate", 0.05f);
    s.CritDmg   = data.value("CritDmg",  0.50f);
    s.MaxEP     = data.value("MaxEP",    0.0f);
    s.AbleEP    = data.value("AbleEP",   0.0f);
    printf("[JsonLoader] %s のステータスを読み込みました\n",
        name.c_str());

      // ★デバッグ：Statusに代入された後の値を出力
    printf("[DEBUG] 代入後 MaxHp=%d Atk=%d Def=%d Spd=%d CritRate=%5f,CritDmg=%5f. MaxEP = %5f\n",
        s.MaxHp, s.Atk, s.Def, s.Spd, s.CritRate, s.CritDmg, s.MaxEP);


    return s;
}



// ===================================
// 敵のステータスを読む
// ===================================
Status CharacterJson::loadEnemyStatus(const std::string& name) {

    Status s = Status_init();

    std::ifstream file(dataPath("enemies.json"));
    if (!file.is_open()) {
        printf("[JsonLoader] enemies.json が開けない\n");
        return s;
    }

    json j;
    try {
        file >> j;
    } catch (...) {
        printf("[JsonLoader] enemies.json のパース失敗\n");
        return s;
    }

    if (!j.contains(name)) {
        printf("[JsonLoader] 敵 %s が見つからない\n", name.c_str());
        return s;
    }

    const json& data = j[name];
    s.MaxHp        = data.value("MaxHp",     0);
    s.CurrentHp    = s.MaxHp;
    s.Level        = data.value("level",    1);
    s.Atk          = data.value("Atk",       0);
    s.Def          = data.value("Def",       0);
    s.Spd          = data.value("Spd",       0);
    s.Toughness    = data.value("toughness", 0);
    s.MaxToughness = s.Toughness;

    printf("[JsonLoader] 敵 %s のステータスを読み込みました\n",
        name.c_str());

    return s;
}

// ===================================
// 敵の弱点属性を読む
// ===================================
void CharacterJson::loadEnemyWeakness(
    const std::string& name,
    Element* weakList,
    int&     weakCount
) {
    weakCount = 0;

    std::ifstream file(dataPath("enemies.json"));
    if (!file.is_open()) return;

    json j;
    try { file >> j; } catch (...) { return; }
    if (!j.contains(name)) return;

    const json& elems = j[name]["weakElements"];
    for (const auto& e : elems) {
        if (weakCount >= ELEMENT_MAX) break;
        weakList[weakCount++] = stringToElement(e.get<std::string>());
    }

    printf("[JsonLoader] 敵 %s の弱点を %d 個読み込みました\n",
        name.c_str(), weakCount);
}
