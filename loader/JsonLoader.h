#pragma once

#include <string>
#include <vector>
#include <unordered_map>  

#include "json.hpp"
#include "..\common\type\Types.h"      
#include "..\common\type\Element.h"  

using json = nlohmann::json;

// @class JsonLoader : パラメータ読み込み・文字列変換
//@class : JsonLoader :
//
//@class : detail
// @@
//
//@class public
// @func : elementToString : Elementから文字列に変換
// @func : stringToElement : 文字列からElementに変換
// @func : BuffDebuffTypeToString : BuffDebuffTypeから文字列に変換
// @func : nameToId : --- IDと名前の相互変換 ---
// @func : idToNameEn :
// @func : idToNameJp : 
// @func : enToJp : 
// @func : jpToEn
// @func : dataPath
// @func : initNameMaps

class JsonLoader {
public:


    static std::string elementToString(const Element e); 
    static Element stringToElement(const std::string& str);
  
    static std::string BuffDebuffTypeToString(const  BuffType type);


    static CharacterID nameToId(const std::string& name);
    static std::string idToNameEn(const Unit_ID id);
    static std::string idToNameJp(const Unit_ID id);
     
    static std::string enToJp(const std::string& enName);
    static std::string jpToEn(const std::string& jpName);


    
protected:
    static std::string dataPath(const std::string& filename);

    
    static std::unordered_map<std::string, CharacterID> enToIdMap;
    static std::unordered_map<std::string, CharacterID> jpToIdMap;
    static std::unordered_map<Unit_ID, std::string> idToJpMap;
    static std::unordered_map<Unit_ID, std::string> idToEnMap;

    
    
    static bool isInitialized;
    static void initNameMaps();
};


struct CharInfo {
    std::string en;
    std::string jp;
    CharacterID id;
};

struct EnemyInfo {
    std::string key; // 内部識別名（例: "AutomatonBeetle"）
    std::string jp;  // 日本語名（例: "スライム"）
    CharacterID id;      // 数値ID
};

//@class : EnemyLoader :
//
//@class : detail
// @@
//
//@class public
// @func : initNameMaps
// @func : nameToId
// @func : keyToJp
// @func : jpToKey
// @func : idToNameKey
// @func : idToNameJp

class EnemyLoader {
private:
    static const std::vector<EnemyInfo> masterList;

    static std::unordered_map<std::string, CharacterID> keyToIdMap;
    static std::unordered_map<std::string, CharacterID> jpToIdMap;
    static std::unordered_map<int, std::string> idToJpMap;
    static std::unordered_map<int, std::string> idToKeyMap;
    static bool isInitialized;

    static void initNameMaps();

public:
    static CharacterID nameToId(const std::string& name);
    static std::string keyToJp(const std::string& keyName);
    static std::string jpToKey(const std::string& jpName);
    static std::string idToNameKey(const int id);
    static std::string idToNameJp(const int id);
};