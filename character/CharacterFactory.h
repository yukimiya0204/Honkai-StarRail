#pragma once

#include <vector>
#include <string>

class Character;
class Enemy;
class LightCone;

class CharacterFactory{
public:
    //単体生成
    static Character* create(const std::string& name);

    //パーティ生成
    static std::vector<Character*> createParty(
        const std::vector<std::string>& names
    );

    static LightCone* createLightConeByKey(const std::string& key);

    static Enemy* createEnemy(const std::string& name);
    
    static std::vector<Enemy*> createEnemyParty(
        const std::vector<std::string>& names
    );

    static void destroyParty(
        std::vector<Character*>& party
    );

private:
    CharacterFactory() = delete;
    static LightCone* createLightCone(
        const LightCone& data);
};