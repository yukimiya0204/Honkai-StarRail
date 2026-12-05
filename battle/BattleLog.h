#pragma once

class Character;
class Enemy;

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


// @class BattleLog : 画面ログを作成・管理
//@class : BattleLog :
//
//@class : detail
// @@
//
//@class public
// @func : clear : event配列の中身を空っぽにする
// @func : addDamage : 数値イベント（ダメージ、回復など）を追加する
// @@
    //----------------------------------------
    // CはCharacterを指し、EはEnemyを指す
    // vectorは攻撃の方向を示す（CtoC, CtoE, EtoC, EtoE）
    //----------------------------------------
// @@
// @func : addDamageCtoC : CtoCのダメージログを追加
// @func : addDamageCtoE : CtoEのダメージログを追加
// @func : addDamageEtoC : EtoCのダメージログを追加
// @func : addDamageEtoE : EtoEのダメージログを追加
// @func : addFinalDamage : 
// @func : toJson : 

class BattleLog{
public: 

    static void clear();

    static void addDamage(void* attacker, void* target, bool isCrit, int value, const std::string& vector, const std::string& type);
    
    void addDamageCtoC(
        Character* attacker,
        Character* target,
        int value,
        bool isCrit,
        const std::string& vector,
        const std::string& type
    );
    void addDamageCtoE(
        Character* attacker,
        Enemy* target,
        int value,
        bool isCrit,
        const std::string& vector,
        const std::string& type
    );

    void addDamageEtoC(
        Enemy* attacker,
        Character* target,
        int value,
        bool isCrit,
        const std::string& vector,
        const std::string& type
    );

    void addDamageEtoE(
        Enemy* attacker,
        Enemy* target,
        int value,
        bool isCrit,
        const std::string& vector,
        const std::string& type
    );

    //----------------------------------------
    // 最終的なダメージイベントを追加する
    //----------------------------------------
    void addFinalDamage(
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
    


    static std::string toJson();

private:
     static std::vector<DamageEvent> events;   // ← staticメンバの宣言

};