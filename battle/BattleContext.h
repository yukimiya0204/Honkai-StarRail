#pragma once
#include <vector>
#include "..\common\Types.h"
#include "..\character\Character.h"
#include "..\enemy\Enemy.h"

class BattleSimulator;
class ActionPoints;


class BattleContext {
public:
    // コンストラクタでデータをセットする
    BattleContext(std::vector<Character*>& p, std::vector<Enemy*>& e, BattleSimulator& sim, ActionPoints& ap) 
        : party(p), enemies(e), battleSimulator(sim), actionPoints(ap) {}

    // 既存のメソッド
    Character* getRightCharacterByIndex(int index) const;
    Character* getLeftCharacterByIndex(int index) const;
    Character* getCharacterById(CharacterID id) const;
    Character* getCharacterByName(std::string name, CharacterID character_id) const;
    Character* getCharacterByLightCone(const LightCone& lightCone) const;
    Character* getCharacterByLightConeId(LightConeID lightConeId) const;
    Enemy* getRightEnemyByIndex(int index) const;
    Enemy* getLeftEnemyByIndex(int index) const;
    Enemy* getEnemyById(CharacterID id, Unit_ID enemy_id) const;
    Enemy* getEnemyByName(std::string name, Unit_ID enemy_id) const;
    Status* getCharStatusById(CharacterID id) const;
    Status* getEnemyStatusById(CharacterID id, Unit_ID enemy_id) const;
    int getCharacterIndex(Character* c) const;
    int getEnemyIndex(Enemy* e) const;

    // 選択した敵とその隣接敵を返す
    std::vector<Enemy*>& getAdjacentTargets(Enemy* e, int selectEnemy);
    std::vector<Character*>& getAdjacentCharacters(Character* c, int selectCharacter);
    std::vector<Enemy*>& returnTarget(Character* c, int input, int selectEnemy);
    std::vector<Character*>& returnTargetCharacter(Character* c, int input, int selectCharacter);
    std::vector<Character*>& getParty() { return party; }
    std::vector<Enemy*>& getEnemies() { return enemies; } 
    BattleSimulator& getBattleSimulator() { return battleSimulator; }
    ActionPoints& getActionPoints() { return actionPoints; }

private:
    std::vector<Character*>& party;
    std::vector<Enemy*>& enemies;
    BattleSimulator& battleSimulator; // BattleSimulatorの参照を保持    
    ActionPoints& actionPoints; // ActionPointsの参照を保持


    //デバック関数
    void debugReturnTarget(std::vector<Enemy*>& targetEnemies, int selectEnemy);
};