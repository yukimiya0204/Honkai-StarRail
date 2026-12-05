#pragma once

#include <string>
#include <vector>
#include <unordered_map>   // ← 追加


#include "..\JsonLoader.h"
#include "..\..\character\Status.h"
//@class : CharacterJson :
//
//@class : detail
// @@
//
//@class public
// @func : oadCharacterStatus : characters.json からステータスを読む
// @func : loadEnemyStatus : enemies.json から敵データを読む
// @func : loadEnemyWeakness : enemies.jsonから弱点だけを読む

class CharacterJson : public JsonLoader{
public:
    static Status loadCharacterStatus(const std::string& name);

    static Status      loadEnemyStatus(const std::string& name);
    static void       loadEnemyWeakness(
                          const std::string& name,
                          std::vector<Element>& weakList,
                          int&     weakCount
                      );

private:
    
};