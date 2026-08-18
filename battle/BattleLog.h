#pragma once

#include <string>
#include <sstream>
#include <vector>

struct DamageEvent{
    std::string attackerName;
    std::string targetName;
    int damage;
    bool isCrit;
    int MaxHp;
    int currentHp;
    int MaxToughness;
    int currentToughness;
    float MaxEP;
    float currentEP;
    std::string type;
};


class BattleLog{
public: 

    static void clear();

    static void addDamage(
        const std::string& attacker,
        const std::string& target,
        int damage,
        bool isCrit,
        int MaxHp,
        int currentHp,
        int MaxToughness,
        int currentToughness,
        float MaxEP,
        float currentEP,
        const std::string& type
    );
    
    static void addFinalDamage(
        int damage
    );

    static std::string toJson();

private:
     static std::vector<DamageEvent> events;   // ← staticメンバの宣言

};