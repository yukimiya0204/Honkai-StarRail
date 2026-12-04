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
// @func : oadCharacterStatus
// @func : loadEnemyStatus
// @func : loadEnemyWeakness

class CharacterJson : public JsonLoader{
public:
    // characters.json からステータスを読む
    static Status l//@class : CharacterJson :
//
//@class : detail
// @@
//
//@class public

oadCharacterStatus(const std::string& name);

    // enemies.json から敵データを読む
    static Status      loadEnemyStatus(const std::string& name);
    static void       loadEnemyWeakness(
                          const std::string& name,
                          std::vector<Element>& weakList,
                          int&     weakCount
                      );

private:
    
};