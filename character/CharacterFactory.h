#pragma once

#include <vector>
#include <string>

class Character;
class LightCone;

class CharacterFactory{
public:
    //単体生成
    static Character* create(const std::string& name);

    //パーティ生成
    static std::vector<Character*> createParty(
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