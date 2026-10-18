// src/common/JsonLoader.cpp
#include "JsonLoader.h"   // ← 最初にJsonLoader.hをinclude
                           //   JsonLoader.hが他の全部をincludeしているので
                           //   以下は不要になる場合が多い

#include <fstream>
#include <cstdio>

// JsonLoader.h で既にincludeされているので重複しても問題ないが
// 念のため残しておいてもよい


// ===================================
// JSONファイルのパスを返す
// ===================================
std::string JsonLoader::dataPath(const std::string& filename) {
    return "loader/data/" + filename;
}

// ===================================
// 文字列 → Element
// ===================================
Element JsonLoader::stringToElement(const std::string& str) {
    if (str == "PHYSICAL")  return ELEMENT_PHYSICAL;
    if (str == "FIRE")      return ELEMENT_FIRE;
    if (str == "ICE")       return ELEMENT_ICE;
    if (str == "LIGHTNING") return ELEMENT_LIGHTNING;
    if (str == "WIND")      return ELEMENT_WIND;
    if (str == "QUANTUM")   return ELEMENT_QUANTUM;
    if (str == "IMAGINARY") return ELEMENT_IMAGINARY;
    return ELEMENT_PHYSICAL;  // デフォルト
}

// ==================================
//Elemennt -> 文字列
// ==================================
std::string JsonLoader::elementToString(const Element e){
    switch(e){
        case ELEMENT_PHYSICAL:  return "物理";
        case ELEMENT_FIRE    :  return "炎";
        case ELEMENT_ICE     :  return "氷";
        case ELEMENT_LIGHTNING: return "雷";
        case ELEMENT_QUANTUM :  return "虚数";
        case ELEMENT_WIND:      return "風";
        case ELEMENT_IMAGINARY: return "量子";
        default:                return "不明";
    }
}


// ==================================
//  BuffDebuffType -> 文字列
// ==================================
std::string JsonLoader::BuffDebuffTypeToString(const BuffType type){
    switch(type){
   //======基礎ステータス======
   //割合
    case BUFF_HP_UP: return "HP_UP";
    case BUFF_ATK_UP: return "ATK_UP";
    case BUFF_DEF_UP: return "DEF_UP";
    case BUFF_SPD_UP: return "SPD_UP";
    case DEBUFF_HP_DOWN: return "HP_DOWN";
    case DEBUFF_ATK_DOWN: return "ATK_DOWN";
    case DEBUFF_DEF_DOWN: return "DEF_DOWN";
    case DEBUFF_SPD_DOWN: return "SPD_DOWN";
   //実数値 //valueつける
    case BUFF_HP_VALUE_UP: return "HP_VALUE_UP";
    case BUFF_ATK_VALUE_UP: return "ATK_VALUE_UP";
    case BUFF_DEF_VALUE_UP: return "DEF_VALUE_UP";
    case BUFF_SPD_VALUE_UP: return "SPD_VALUE_UP";
    case DEBUFF_HP_VALUE_DOWN: return "HP_VALUE_DOWN";
    case DEBUFF_ATK_VALUE_DOWN: return "ATK_VALUE_DOWN";
    case DEBUFF_DEF_VALUE_DOWN: return "DEF_VALUE_DOWN";
    case DEBUFF_SPD_VALUE_DOWN: return "SPD_VALUE_DOWN";
    

    //=======会心============
    case BUFF_CRIT_RATE_UP: return "CRIT_RATE_UP";
    case BUFF_CRIT_DMG_UP: return "CRIT_DMG_UP";
    case DEBUFF_CRIT_RATE_DOWN: return "CRIT_RATE_DOWN";
    case DEBUFF_CRIT_DMG_DOWN: return "CRIT_DMG_DOWN";

    //======効果命中・抵抗======
    case BUFF_EFFECT_HIT_UP: return "EFFECT_HIT_UP";
    case BUFF_EFFECT_RES_UP: return "EFFECT_RES_UP";
    case DEBUFF_EFFECT_HIT_DOWN: return "EFFECT_HIT_DOWN";
    case DEBUFF_EFFECT_RES_DOWN: return "EFFECT_RES_DOWN";

    //=====治癒量=====
    case BUFF_HEALING_RATE_UP: return "HEALING_RATE_UP";
    case DEBUFF_HEALING_RATE_DOWN: return "HEALING_RATE_DOWN";
    case BUFF_INCOMING_HEALING_UP: return "INCOMING_HEALING_UP";
    case DEBUFF_INCOMING_HEALING_DOWN: return "INCOMING_HEALING_DOWN";

    //=====EP回復効率=====
    case BUFF_ENERGY_REGENE_UP: return "ENERGY_REGENE_UP";
    case DEBUFF_ENERGY_REGENE_DOWN: return "ENERGY_REGENE_DOWN";

    //=====シールド強化=====
    case BUFF_SHIELD_BOOST_UP: return "SHIELD_BOOST_UP";
    case DEBUFF_SHIELD_BOOST_DOWN: return "SHIELD_BOOST_DOWN";

    //=====撃破特効=====
    case BUFF_BREAK_EFFECT_UP: return "BREAK_EFFECT_UP";
    case DEBUFF_BREAK_EFFECT_DOWN: return "BREAK_EFFECT_DOWN";

    //=====属性与ダメージ=====
    case BUFF_PHYSICAL_DMG_UP: return "PHYSICAL_DMG_UP";
    case BUFF_FIRE_DMG_UP: return "FIRE_DMG_UP";
    case BUFF_ICE_DMG_UP: return "ICE_DMG_UP";
    case BUFF_LIGHTNING_DMG_UP: return "LIGHTNING_DMG_UP";
    case BUFF_WIND_DMG_UP: return "WIND_DMG_UP";
    case BUFF_QUANTUM_DMG_UP: return "QUANTUM_DMG_UP";
    case BUFF_IMAGINARY_DMG_UP: return "IMAGINARY_DMG_UP";
    case DEBUFF_PHYSICAL_DMG_DOWN: return "PHYSICAL_DMG_DOWN";
    case DEBUFF_FIRE_DMG_DOWN: return "FIRE_DMG_DOWN";
    case DEBUFF_ICE_DMG_DOWN: return "ICE_DMG_DOWN";
    case DEBUFF_LIGHTNING_DMG_DOWN: return "LIGHTNING_DMG_DOWN";
    case DEBUFF_WIND_DMG_DOWN: return "WIND_DMG_DOWN";
    case DEBUFF_QUANTUM_DMG_DOWN: return "QUANTUM_DMG_DOWN";
    case DEBUFF_IMAGINARY_DMG_DOWN: return "IMAGINARY_DMG_DOWN";

    //=====その他の与ダメージ=====
    case BUFF_BASIC_DMG_UP: return "BASIC_DMG_UP";
    case BUFF_SKILL_DMG_UP: return "SKILL_DMG_UP";
    case BUFF_ULT_DMG_UP: return "ULT_DMG_UP";
    case BUFF_FOLLOW_DMG_UP: return "FOLLOW_DMG_UP";
    case BUFF_DOT_DMG_UP: return "DOT_DMG_UP";
    case BUFF_ADDITIONAL_DMG_UP: return "ADDITIONAL_DMG_UP";
    case BUFF_ALL_DMG_UP: return "DMG_ALL_UP";
    case BUFF_ALL_ELEMENT_DMG_UP: return "ELEMENT_DMG_ALL_UP";
    case DEBUFF_BASIC_DMG_DOWN: return "BASIC_DMG_DOWN";
    case DEBUFF_SKILL_DMG_DOWN: return "SKILL_DMG_DOWN";
    case DEBUFF_ULT_DMG_DOWN: return "ULT_DMG_DOWN";
    case DEBUFF_FOLLOW_DMG_DOWN: return "FOLLOW_DMG_DOWN";
    case DEBUFF_DOT_DMG_DOWN: return "DOT_DMG_DOWN";
    case DEBUFF_ADDITIONAL_DMG_DOWN: return "ADDITIONAL_DMG_DOWN";
    case DEBUFF_ALL_DMG_DOWN: return "DMG_ALL_DOWN";
    case DEBUFF_ALL_ELEMENT_DMG_DOWN: return "ELEMENT_DMG_ALL_DOWN";

    //=====防御関連=====
    case BUFF_DEF_IGNORE_UP: return "DEF_IGNORE_UP";

    //=====属性耐性貫通=====
    case BUFF_PHYSICAL_RES: return "PHYSICAL_RES";
    case BUFF_FIRE_RES: return "FIRE_RES";
    case BUFF_ICE_RES: return "ICE_RES";
    case BUFF_LIGHTNING_RES: return "LIGHTNING_RES";
    case BUFF_WIND_RES: return "WIND_RES";
    case BUFF_QUANTUM_RES: return "QUANTUM_RES";
    case BUFF_IMAGINARY_RES: return "IMAGINARY_RES";
    case DEBUFF_PHYSICAL_RES_DOWN: return "PHYSICAL_RES_DOWN";
    case DEBUFF_FIRE_RES_DOWN: return "FIRE_RES_DOWN";
    case DEBUFF_ICE_RES_DOWN: return "ICE_RES_DOWN";
    case DEBUFF_LIGHTNING_RES_DOWN: return "LIGHTNING_RES_DOWN";
    case DEBUFF_WIND_RES_DOWN: return "WIND_RES_DOWN";
    case DEBUFF_QUANTUM_RES_DOWN: return "QUANTUM_RES_DOWN";
    case DEBUFF_IMAGINARY_RES_DOWN: return "IMAGINARY_RES_DOWN";

    //=====属性耐性=====
    case BUFF_PHYSICAL_RES_PEN_UP: return "PHYSICAL_RES_PEN_UP";
    case BUFF_FIRE_RES_PEN_UP: return "FIRE_RES_PEN_UP";
    case BUFF_ICE_RES_PEN_UP: return "ICE_RES_PEN_UP";
    case BUFF_LIGHTNING_RES_PEN_UP: return "LIGHTNING_RES_PEN_UP";
    case BUFF_WIND_RES_PEN_UP: return "WIND_RES_PEN_UP";
    case BUFF_QUANTUM_RES_PEN_UP: return "QUANTUM_RES_PEN_UP";
    case BUFF_IMAGINARY_RES_PEN_UP: return "IMAGINARY_RES_PEN_UP";
    case DEBUFF_PHYSICAL_RES_PEN_DOWN: return "PHYSICAL_RES_PEN_DOWN";
    case DEBUFF_FIRE_RES_PEN_DOWN: return "FIRE_RES_PEN_DOWN";
    case DEBUFF_ICE_RES_PEN_DOWN: return "ICE_RES_PEN_DOWN";
    case DEBUFF_LIGHTNING_RES_PEN_DOWN: return "LIGHTNING_RES_PEN_DOWN";
    case DEBUFF_WIND_RES_PEN_DOWN: return "WIND_RES_PEN_DOWN";
    case DEBUFF_QUANTUM_RES_PEN_DOWN: return "QUANTUM_RES_PEN_DOWN";
    case DEBUFF_IMAGINARY_RES_PEN_DOWN: return "IMAGINARY_RES_PEN_DOWN";

    //=====属性被ダメージ=====
    case BUFF_PHYSICAL_DMG_TAKEN_UP: return "PHYSICAL_DMG_TAKEN_UP";
    case BUFF_FIRE_DMG_TAKEN_UP: return "FIRE_DMG_TAKEN_UP";
    case BUFF_ICE_DMG_TAKEN_UP: return "ICE_DMG_TAKEN_UP";
    case BUFF_LIGHTNING_DMG_TAKEN_UP: return "LIGHTNING_DMG_TAKEN_UP";
    case BUFF_WIND_DMG_TAKEN_UP: return "WIND_DMG_TAKEN_UP";
    case BUFF_QUANTUM_DMG_TAKEN_UP: return "QUANTUM_DMG_TAKEN_UP";
    case BUFF_IMAGINARY_DMG_TAKEN_UP: return "IMAGINARY_DMG_TAKEN_UP";
    case DEBUFF_PHYSICAL_DMG_TAKEN_DOWN: return "PHYSICAL_DMG_TAKEN_DOWN";
    case DEBUFF_FIRE_DMG_TAKEN_DOWN: return "FIRE_DMG_TAKEN_DOWN";
    case DEBUFF_ICE_DMG_TAKEN_DOWN: return "ICE_DMG_TAKEN_DOWN";
    case DEBUFF_LIGHTNING_DMG_TAKEN_DOWN: return "LIGHTNING_DMG_TAKEN_DOWN";
    case DEBUFF_WIND_DMG_TAKEN_DOWN: return "WIND_DMG_TAKEN_DOWN";
    case DEBUFF_QUANTUM_DMG_TAKEN_DOWN: return "QUANTUM_DMG_TAKEN_DOWN";
    case DEBUFF_IMAGINARY_DMG_TAKEN_DOWN: return "IMAGINARY_DMG_TAKEN_DOWN";

    //=====その他の被ダメージ=====
    case BUFF_BASIC_DMG_TAKEN_UP: return "BASIC_DMG_TAKEN_UP";
    case BUFF_SKILL_DMG_TAKEN_UP: return "SKILL_DMG_TAKEN_UP";
    case BUFF_ULT_DMG_TAKEN_UP: return "ULT_DMG_TAKEN_UP";
    case BUFF_FOLLOW_DMG_TAKEN_UP: return "FOLLOW_DMG_TAKEN_UP";
    case BUFF_DOT_DMG_TAKEN_UP: return "DOT_DMG_TAKEN_UP";
    case BUFF_ADDITIONAL_DMG_TAKEN_UP: return "ADDITIONAL_DMG_TAKEN_UP";
    case BUFF_ALL_DMG_TAKEN_UP: return "DMG_TAKEN_ALL_UP";
    case DEBUFF_BASIC_DMG_TAKEN_DOWN: return "BASIC_DMG_TAKEN_DOWN";
    case DEBUFF_SKILL_DMG_TAKEN_DOWN: return "SKILL_DMG_TAKEN_DOWN";
    case DEBUFF_ULT_DMG_TAKEN_DOWN: return "ULT_DMG_TAKEN_DOWN";
    case DEBUFF_FOLLOW_DMG_TAKEN_DOWN: return "FOLLOW_DMG_TAKEN_DOWN";
    case DEBUFF_DOT_DMG_TAKEN_DOWN: return "DOT_DMG_TAKEN_DOWN";
    case DEBUFF_ADDITIONAL_DMG_TAKEN_DOWN: return "ADDITIONAL_DMG_TAKEN_DOWN";
    case DEBUFF_ALL_DMG_TAKEN_DOWN: return "DMG_TAKEN_ALL_DOWN";

    //==== 状態異常 ====
    case DEBUFF_BURN: return "BURN";
    case DEBUFF_FROZEN: return "FROZEN";
    case DEBUFF_SHOCK: return "SHOCK";
    case DEBUFF_WINDSHEAR: return "WINDSHEAR";
    case DEBUFF_ENTANGLEMENT: return "ENTANGLEMENT";
    case DEBUFF_IMPRISMONMENT: return "IMPRISMONMENT";
    default:  return "不明";
    }
}




// --- マスターリスト（ここを編集するだけですべて自動反映されます） ---
static const std::vector<CharInfo> masterList = {
    {"Trailblazer", "開拓者", CHARACTER_ID_TRAILBLAZER}, {"Himeko", "姫子", CHARACTER_ID_HIMEKO}, {"Welt", "ヴェルト", CHARACTER_ID_WELT},
    {"March 7th", "三月なのか", CHARACTER_ID_MARCH_7TH}, {"Dan Heng", "丹恒", CHARACTER_ID_DAN_HENG}, {"Arlan", "アーラン", CHARACTER_ID_ARLAN},
    {"Asta", "アスター", CHARACTER_ID_ASTA}, {"Herta", "ヘルタ", CHARACTER_ID_HERTA}, {"Bronya", "ブローニャ", CHARACTER_ID_BRONYA},
    {"Seele", "ゼーレ", CHARACTER_ID_SEELE}, {"Tingyun", "停雲", CHARACTER_ID_TINGYUN}, {"Pela", "ペラ", CHARACTER_ID_PELA},
    {"Sampo", "サンポ", CHARACTER_ID_SAMPO}, {"Jing Yuan", "景元", CHARACTER_ID_JING_YUAN}, {"Sushang", "素裳", CHARACTER_ID_SUSHANG},
    {"Bailu", "白露", CHARACTER_ID_BAILU}, {"Yanqing", "彦卿", CHARACTER_ID_YANQING}, {"Silver Wolf", "銀狼", CHARACTER_ID_SILVER_WOLF},
    {"Luocha", "羅刹", CHARACTER_ID_LUOCHA}, {"Yukong", "御空", CHARACTER_ID_YUKONG}, {"Blade", "刃", CHARACTER_ID_BLADE},
    {"Kafka", "カフカ", CHARACTER_ID_KAFKA}, {"Luka", "ルカ", CHARACTER_ID_LUKA}, {"Dan Heng Imbibitor Lunae", "丹恒・飲月", CHARACTER_ID_DAN_HENG_IMBIBITOR_LUNAE},
    {"Fu Xuan", "符玄", CHARACTER_ID_FU_XUAN}, {"Lynx", "リンクス", CHARACTER_ID_LYNX}, {"Jingliu", "鏡流", CHARACTER_ID_JINGLIU},
    {"Topaz & Numby", "トパーズ＆カブ", CHARACTER_ID_TOPAZ_NUMBY}, {"Guinaifen", "桂乃芬", CHARACTER_ID_GUINAIFEN},
    {"Huohuo", "フォフォ", CHARACTER_ID_HUOHUO}, {"Argenti", "アルジェンティ", CHARACTER_ID_ARGENTI}, {"Hanya", "寒鴉", CHARACTER_ID_HANYA},
    {"Ruan Mei", "ルアン・メェイ", CHARACTER_ID_RUAN_MEI}, {"Dr. Ratio", "Dr.レイシオ", CHARACTER_ID_DR_RATIO},
    {"Xueyi", "雪衣", CHARACTER_ID_XUEYI}, {"Black Swan", "ブラックスワン", CHARACTER_ID_BLACK_SWAN}, {"Misha", "ミーシャ", CHARACTER_ID_MISHA},
    {"Sparkle", "花火", CHARACTER_ID_SPARKLE}, {"Acheron", "黄泉", CHARACTER_ID_ACHERON}, {"Gallagher", "ギャラガー", CHARACTER_ID_GALLAGHER},
    {"Aventurine", "アベンチュリン", CHARACTER_ID_AVENTURINE}, {"Robin", "ロビン", CHARACTER_ID_ROBIN}, {"Boothill", "ブートヒル", CHARACTER_ID_BOOTHILL},
    {"Firefly", "ホタル", CHARACTER_ID_FIREFLY}, {"Jade", "ジェイド", CHARACTER_ID_JADE}, {"Yunli", "雲璃", CHARACTER_ID_YUNLI},
    {"Jiaoqiu", "椒丘", CHARACTER_ID_JIAOQIU}, {"Feixiao", "飛霄", CHARACTER_ID_FEIXIAO}, {"Lingsha", "霊砂", CHARACTER_ID_LINGSHA}, {"Clara", "クララ", CHARACTER_ID_CLARA},
    {"SilverWolf_Enhanced", "銀狼（強化）", CHARACTER_ID_SILVER_WOLF_ENHANCED}
};

// --- static メンバ変数の実体定義 ---
std::unordered_map<std::string, CharacterID> JsonLoader::enToIdMap;
std::unordered_map<std::string, CharacterID> JsonLoader::jpToIdMap;
std::unordered_map<Unit_ID, std::string> JsonLoader::idToJpMap;
std::unordered_map<Unit_ID, std::string> JsonLoader::idToEnMap;
bool JsonLoader::isInitialized = false;

// --- マップ構築関数 ---
void JsonLoader::initNameMaps() {
    if (isInitialized) return; // 既に構築済みなら何もしない

    for (const auto& item : masterList) {
        enToIdMap[item.en] = item.id;
        jpToIdMap[item.jp] = item.id;
        idToJpMap[item.id] = item.jp;
        idToEnMap[item.id] = item.en;
    }

    isInitialized = true;
}

// --- 検索・変換関数 ---
CharacterID JsonLoader::nameToId(const std::string& name) {
    initNameMaps();
    if (enToIdMap.count(name)) return enToIdMap.at(name);
    if (jpToIdMap.count(name)) return jpToIdMap.at(name);
    return CHARACTER_ID_UNKNOWN; // 見つからない場合
}

std::string JsonLoader::enToJp(const std::string& enName) {
    initNameMaps();
    if (enToIdMap.count(enName)) {
        Unit_ID id = enToIdMap.at(enName);
        return idToJpMap.at(id);
    }
    return "不明";
}

std::string JsonLoader::jpToEn(const std::string& jpName) {
    initNameMaps();
    if (jpToIdMap.count(jpName)) {
        Unit_ID id = jpToIdMap.at(jpName);
        return idToEnMap.at(id);
    }
    return "Unknown";
}

std::string JsonLoader::idToNameEn(const Unit_ID id) {
    initNameMaps();
    if (idToEnMap.count(id)) return idToEnMap.at(id);
    return "Unknown";
}

std::string JsonLoader::idToNameJp(const Unit_ID id) {
    initNameMaps();
    if (idToJpMap.count(id)) return idToJpMap.at(id);
    return "不明";
}

// --- マスターリスト（ここを編集して敵を追加・変更します） ---
const std::vector<EnemyInfo> EnemyLoader::masterList = {
    {"AutomatonBeetle", "オートマトン・ビートル", ENEMY_ID_AUTOMATON_BEETLE},
    {"AutomatonHound", "オートマトン・ホウンド", ENEMY_ID_AUTOMATON_HOUND},
    {"AutomatonSpider", "オートマトン・スパイダー", ENEMY_ID_AUTOMATON_SPIDER},
    {"SilvermaneCannoneer", "シルバーメイン・キャノニア", ENEMY_ID_SILVERMANE_CANNONEER},
    {"SilvermaneGunner", "シルバーメイン・ガンナー", ENEMY_ID_SILVERMANE_GUNNER},
    {"SilvermaneSoldier", "シルバーメイン戦士", ENEMY_ID_SILVERMANE_SOLDIER},
    {"FuriaeArcher", "フリアエ・アーチャー", ENEMY_ID_FURIAE_ARCHER},
    {"Test", "テスト", ENEMY_ID_TEST}
    // 必要に応じてここに追加していく
};

// --- static メンバ変数の実体定義 ---
std::unordered_map<std::string, CharacterID> EnemyLoader::keyToIdMap;
std::unordered_map<std::string, CharacterID> EnemyLoader::jpToIdMap;
std::unordered_map<int, std::string> EnemyLoader::idToJpMap;
std::unordered_map<int, std::string> EnemyLoader::idToKeyMap;
bool EnemyLoader::isInitialized = false;

// --- マップ構築関数 ---
void EnemyLoader::initNameMaps() {
    if (isInitialized) return; // 既に構築済みなら何もしない

    for (const auto& item : masterList) {
        keyToIdMap[item.key] = item.id;
        jpToIdMap[item.jp] = item.id;
        idToJpMap[item.id] = item.jp;
        idToKeyMap[item.id] = item.key;
    }

    isInitialized = true;
}

// --- 検索・変換関数 ---
CharacterID EnemyLoader::nameToId(const std::string& name) {
    initNameMaps();
    if (keyToIdMap.count(name)) return keyToIdMap.at(name);
    if (jpToIdMap.count(name)) return jpToIdMap.at(name);
    return CHARACTER_ID_UNKNOWN; // 見つからない場合
}

std::string EnemyLoader::keyToJp(const std::string& keyName) {
    initNameMaps();
    if (keyToIdMap.count(keyName)) {
        int id = keyToIdMap.at(keyName);
        return idToJpMap.at(id);
    }
    return "不明な敵";
}

std::string EnemyLoader::jpToKey(const std::string& jpName) {
    initNameMaps();
    if (jpToIdMap.count(jpName)) {
        int id = jpToIdMap.at(jpName);
        return idToKeyMap.at(id);
    }
    return "UnknownEnemy";
}

std::string EnemyLoader::idToNameKey(const int id) {
    initNameMaps();
    if (idToKeyMap.count(id)) return idToKeyMap.at(id);
    return "UnknownEnemy";
}

std::string EnemyLoader::idToNameJp(const int id) {
    initNameMaps();
    if (idToJpMap.count(id)) return idToJpMap.at(id);
    return "不明な敵";
}
