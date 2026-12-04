#pragma once
#include <vector>
#include "..\common\type\Types.h"
#include "..\character\Status.h"

class Lightcone;
class Character;
class Enemy;
class BattleSimulator;
class ActionPoints;

// @class : BattleContext : 戦闘に必要な情報管理
//@class : BattleContext :
//
//@class : detail
// @@
//
//@class public
// @func : party
// @func : enemies
// @func : battleSimulator
// @func : actionPoints
// @func : getRightCharacterByIndex
// @func : getLeftCharacterByIndex
// @func : getCharacterById
// @func : getCharacterByName
// @func : getCharacterBylightcone
// @func : getCharacterBylightconeId
// @func : getRightEnemyByIndex
// @func : getLeftEnemyByIndex
// @func : getEnemyById
// @func : getEnemyByName
// @func : getCharStatusById
// @func : getEnemyStatusById
// @func : getCharacterIndex
// @func : getEnemyIndex
// @func : getAdjacentTargets
// @func : getAdjacentCharacters
// @func : returnTarget
// @func : getParty
// @func : getEnemies
// @func : getBattleSimulator
// @func : getActionPoints
// @func : debugReturnTarget

class BattleContext {
public:
    // コンストラクタでデータをセットする
    BattleContext(std::vector<Character*>& p, std::vector<Enemy*>& e, BattleSimulator& sim, ActionPoints& ap) 
        : party(p), enemies(e), battleSimulator(sim), actionPoints(ap) {}

    // キャラクターや敵の取得に関するメソッド
    Character* getRightCharacterByIndex(int index) const;                           // 右側のキャラクターを取得
    Character* getLeftCharacterByIndex(int index) const;                            // 左側のキャラクターを取得
    Character* getCharacterById(CharacterID id) const;                              // IDでキャラクターを取得
    Character* getCharacterByName(std::string name, CharacterID character_id) const;// 名前でキャラクターを取得
    Character* getCharacterBylightcone(const Lightcone& lightcone) const;           // 装備しているLightconeでキャラクターを取得
    Character* getCharacterBylightconeId(lightconeID lightconeId) const;            // LightconeのIDでキャラクターを取得
    Enemy* getRightEnemyByIndex(int index) const;                                   // 右側の敵を取得
    Enemy* getLeftEnemyByIndex(int index) const;                                    // 左側の敵を取得
    Enemy* getEnemyById(CharacterID id, Unit_ID enemy_id) const;                    // IDで敵を取得
    Enemy* getEnemyByName(std::string name, Unit_ID enemy_id) const;                // 名前で敵を取得
    Status* getCharStatusById(CharacterID id) const;                                // キャラクターのステータスをIDで取得
    Status* getEnemyStatusById(CharacterID id, Unit_ID enemy_id) const;             // 敵のステータスをIDで取得
    int getCharacterIndex(Character* c) const;                                      // キャラクターのインデックスを取得
    int getEnemyIndex(Enemy* e) const;                                              // 敵のインデックスを取得

    // 選択した敵とその隣接敵を返す
    std::vector<Enemy*>& getAdjacentTargets(Enemy* e, int selectEnemy);              // 選択した敵とその隣接敵を取得
    std::vector<Character*>& getAdjacentCharacters(Character* c, int selectCharacter); // 選択したキャラクターとその隣接キャラクターを取得
    std::vector<Enemy*>& returnTarget(Character* c, int input, int selectEnemy);     // ターゲットを返す
    std::vector<Character*>& getParty() { return party; }                            // パーティーのキャラクターを取得
    std::vector<Enemy*>& getEnemies() { return enemies; }                            // 敵のリストを取得
    BattleSimulator& getBattleSimulator() { return battleSimulator; }                // BattleSimulatorを取得
    ActionPoints& getActionPoints() { return actionPoints; }                         // ActionPointsを取得

private:
    std::vector<Character*>& party;
    std::vector<Enemy*>& enemies;
    BattleSimulator& battleSimulator;   // BattleSimulatorの参照を保持    
    ActionPoints& actionPoints;         // ActionPointsの参照を保持


    //デバック関数
    void debugReturnTarget(std::vector<Enemy*>& targetEnemies, int selectEnemy);
};