#pragma once

#include <string>
#include <sstream>
#include <vector>

struct DamageEvent{
    std::string attackerName;
    std::string targetName;
    int damage;
    bool isCrit;
    std::string type;
};


class BattleLog{
public: 

    static std::vector<DamageEvent> events;
    static void clear();

    static void addDamage(
        const std::string& attacker,
        const std::string& target,
        int damage,
        bool isCrit,
        const std::string& type
    );

    static std::string toJson();

};