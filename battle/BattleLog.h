#pragma once

#include <string>
#include <sstream>
#include <vector>

struct DamageEvent{
    std::string attackerName;
    std::string targetName;
    int value;
    bool isCrit;
    int attackerMaxHp;
    int attackerCurrentHp;
    int attackerMaxToughness;
    int attackerCurrentToughness;
    float attackerMaxEP;
    float attackerCurrentEP;
    float attackerMaxShield;
    float attackerShield;
    int targetMaxHp;
    int targetCurrentHp;
    int targetMaxToughness;
    int targetCurrentToughness;
    float targetMaxEP;
    float targetCurrentEP;
    float targetMaxShield;
    float targetShield;
    std::string vector; // "CtoC", "CtoE", "EtoC", "EtoE" のいずれか（味方/敵の組み合わせ）
    std::string type;
};


class BattleLog{
public: 

    static void clear();

    static void addDamage(
        int attackerMaxHp,
        int attackerCurrentHp,
        int attackerMaxToughness,
        int attackerCurrentToughness,
        float attackerMaxEP,
        float attackerCurrentEP,
        float attackerMaxShield,
        float attackerShield,
        int targetMaxHp,
        int targetCurrentHp,
        int targetMaxToughness,
        int targetCurrentToughness,
        float targetMaxEP,
        float targetCurrentEP,
        float targetMaxShield,
        float targetShield,
        const std::string& attackerName,
        const std::string& targetName,
        int value,
        bool isCrit,
        const std::string& vector,
        const std::string& type
    );
    
    static void addFinalDamage(
        int damage
    );

    static std::string toJson();

private:
     static std::vector<DamageEvent> events;   // ← staticメンバの宣言

};