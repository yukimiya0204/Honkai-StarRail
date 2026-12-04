#pragma once

#include <vector>
#include <string>

class Character;
class Enemy;
class Lightcone;
// @class : CharacterFactory :
//
// @class public
//@class : detail
// @@
//
//@class public
//@class : CharacterFactory :
//
//@class : detail
// @@
//
//@class public
// @func : create
// @func : createParty
// @func : createlightconeByKey
// @func : createEnemy
// @func : createEnemyParty
// @func : destroyParty
// @func : createlightcone

class CharacterFactory{
public:
    //単体生成
    static Character* create(const std::string& name);

    //パーティ生成
    static std::vector<Character*> createParty(
        const std::vector<std::string>& names
    );
    //lightcone generator
    static Lightcone* createlightconeByKey(const std::string& key);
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
    static Lightcone* createlightcone(
        const Lightcone& data);
};