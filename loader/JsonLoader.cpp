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
    case BUFF_ATK_UP: return "ATK_UP";
    case BUFF_DEF_UP: return "DEF_UP";
    case BUFF_SPD_UP: return "SPD_UP";
    case BUFF_CRIT_UP: return "CRIT_UP";
    case BUFF_CRITDMG_UP: return "CRITDMG_UP";
    case BUFF_BASIC_DMG_UP: return "BASIC_DMG_UP";
    case BUFF_SKILL_DMG_UP: return "SKILL_DMG_UP";
    case BUFF_ULT_DMG_UP: return "ULT_DMG_UP";
    case BUFF_DMG_ALL_UP: return "DMG_ALL_UP";      
    case DEBUFF_ATK_DOWN: return "ATK_DOWN"; // UPからDOWNに変更
    case DEBUFF_DEF_DOWN: return "DEF_DOWN"; // UPからDOWNに変更
    case DEBUFF_SPD_DOWN: return "SPD_DOWN"; // UPからDOWNに変更
    case DEBUFF_CRIT_DONW: return "CRIT_DOWN"; // UPからDOWNに変更
    case DEBUFF_CRITDMG_DONW: return "CRITDMG_DOWN"; // UPからDOWNに変更
    case DEBUFF_BURN: return "BURN";
    case DEBUFF_FREEZE: return "FREEZE";
    case DEBUFF_SHOCK: return "SHOCK";
    case DEBUFF_WINDSHEAR: return "WINDSHEAR";
    case DEBUFF_ENTANGLE: return "ENTANGLE";
    case DEBUFF_IMPRISMONMENT: return "IMPRISMONMENT";
    default:  return "不明";
    }
}

// --- マスターデータ構造体 ---
struct CharInfo {
    std::string en;
    std::string jp;
    Unit_ID id;
};

// --- マスターリスト（ここを編集するだけですべて自動反映されます） ---
static const std::vector<CharInfo> masterList = {
    {"Trailblazer", "開拓者", 0}, {"Himeko", "姫子", 1}, {"Welt", "ヴェルト", 2},
    {"March 7th", "三月なのか", 3}, {"Dan Heng", "丹恒", 4}, {"Arlan", "アーラン", 5},
    {"Asta", "アスター", 6}, {"Herta", "ヘルタ", 7}, {"Bronya", "ブローニャ", 8},
    {"Seele", "ゼーレ", 9}, {"Tingyun", "停雲", 10}, {"Pela", "ペラ", 11},
    {"Sampo", "サンポ", 12}, {"Jing Yuan", "景元", 13}, {"Sushang", "素裳", 14},
    {"Bailu", "白露", 15}, {"Yanqing", "彦卿", 16}, {"Silver Wolf", "銀狼", 17},
    {"Luocha", "羅刹", 18}, {"Yukong", "御空", 19}, {"Blade", "刃", 20},
    {"Kafka", "カフカ", 21}, {"Luka", "ルカ", 22}, {"Dan Heng Imbibitor Lunae", "丹恒・飲月", 23},
    {"Fu Xuan", "符玄", 24}, {"Lynx", "リンクス", 25}, {"Jingliu", "鏡流", 26},
    {"Topaz & Numby", "トパーズ＆カブ", 27}, {"Guinaifen", "桂乃芬", 28},
    {"Huohuo", "フォフォ", 29}, {"Argenti", "アルジェンティ", 30}, {"Hanya", "寒鴉", 31},
    {"Ruan Mei", "ルアン・メェイ", 32}, {"Dr. Ratio", "Dr.レイシオ", 33},
    {"Xueyi", "雪衣", 34}, {"Black Swan", "ブラックスワン", 35}, {"Misha", "ミーシャ", 36},
    {"Sparkle", "花火", 37}, {"Acheron", "黄泉", 38}, {"Gallagher", "ギャラガー", 39},
    {"Aventurine", "アベンチュリン", 40}, {"Robin", "ロビン", 41}, {"Boothill", "ブートヒル", 42},
    {"Firefly", "ホタル", 43}, {"Jade", "ジェイド", 44}, {"Yunli", "雲璃", 45},
    {"Jiaoqiu", "椒丘", 46}, {"Feixiao", "飛霄", 47}, {"Lingsha", "霊砂", 48}
};

// --- static メンバ変数の実体定義 ---
std::unordered_map<std::string, Unit_ID> JsonLoader::enToIdMap;
std::unordered_map<std::string, Unit_ID> JsonLoader::jpToIdMap;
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
Unit_ID JsonLoader::nameToId(const std::string& name) {
    initNameMaps();
    if (enToIdMap.count(name)) return enToIdMap.at(name);
    if (jpToIdMap.count(name)) return jpToIdMap.at(name);
    return -1; // 見つからない場合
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


