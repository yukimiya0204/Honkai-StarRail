#pragma once
#include <vector>
#include "../common/Types.h"
#include "../character/Character.h"
#include "../enemy/Enemy.h"



class BattleContext {
public:
    // コンストラクタでデータをセットする
    BattleContext(std::vector<Character*>& p, std::vector<Enemy*>& e) 
        : party(p), enemies(e) {}

    // 既存のメソッド
    Character* getCharacterById(Unit_ID id) const;
    Enemy* getEnemyById(Unit_ID id, Unit_ID enemy_id) const;
    Status* getCharStatusById(Unit_ID id) const;
    Status* getEnemyStatusById(Unit_ID id, Unit_ID enemy_id) const;

private:
    std::vector<Character*>& party;
    std::vector<Enemy*>& enemies;
};