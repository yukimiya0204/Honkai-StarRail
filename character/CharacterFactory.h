#pragma once

#include <vector>
#include <string>

class Character;
class Enemy;
class lightcone;

class CharacterFactory{
public:
    //単体生成
    static Character* create(const std::string& name);

    //パーティ生成
    static std::vector<Character*> createParty(
        const std::vector<std::string>& names
    );
    //lightcone generator
    static lightcone* createlightconeByKey(const std::string& key);
    //Enemy generator 
    static Enemy* createEnemy(const std::string& name);
    //Enemy party generator
    static std::vector<Enemy*> createEnemyParty(
        const std::vector<std::string>& names
    );
    //destroy party
    static void destroyParty(
        std::vector<Character*>& party
    );

private:
    CharacterFactory() = delete;
    static lightcone* createlightcone(
        const lightcone& data);
};