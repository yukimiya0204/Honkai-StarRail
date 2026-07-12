#pragma once
#include <vector>
#include "../common/Types.h"

class Character;
class Enemy;
struct Status;


class BattleContext {
public:
    // コンストラクタでデータをセットする
    BattleContext(std::vector<Character*>& p, std::vector<Enemy*>& e) 
        : party(p), enemies(e) {}

    // 既存のメソッド
    Character* getCharacterById(Unit_ID id) const;
    Enemy* getEnemyById(Unit_ID id) const;
    Status* getStatusById(Unit_ID id) const;

private:
    std::vector<Character*>& party;
    std::vector<Enemy*>& enemies;
};