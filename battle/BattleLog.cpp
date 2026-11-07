#include "BattleLog.h"

#include "..\character\Character.h"
#include "..\enemy\Enemy.h"

// staticメンバの定義
std::vector<DamageEvent> BattleLog::events;


void BattleLog::clear(){
    events.clear();
}

// 数値イベント（ダメージ、回復など）を追加する
void BattleLog::addDamage(void* attacker, void* target, bool isCrit, int value, const std::string& vector, const std::string& type){
    BattleLog b;
    printf("Adding damage: attacker=%p, target=%p, value=%d, isCrit=%d, vector=%s, type=%s\n", attacker, target, value, isCrit, vector.c_str(), type.c_str());

    if(vector == "CtoC") {
        Character* atk = static_cast<Character*>(attacker);
        Character* tgt = static_cast<Character*>(target);
        b.addDamageCtoC(atk, tgt, value, isCrit, vector, type);
    }
    else if(vector == "CtoE") {
        Character* atk = static_cast<Character*>(attacker);
        Enemy* tgt = static_cast<Enemy*>(target);
        b.addDamageCtoE(atk, tgt, value, isCrit, vector, type);
    }
    else if(vector == "EtoC") {
        Enemy* atk = static_cast<Enemy*>(attacker);
        Character* tgt = static_cast<Character*>(target);
        b.addDamageEtoC(atk, tgt, value, isCrit, vector, type);
    }
    else if(vector == "EtoE") {
        Enemy* atk = static_cast<Enemy*>(attacker);
        Enemy* tgt = static_cast<Enemy*>(target);
        b.addDamageEtoE(atk, tgt, value, isCrit, vector, type);
    }
}

void BattleLog::addDamageCtoC(
    Character* attacker,
    Character* target,
    int value,
    bool isCrit,
    const std::string& vector,
    const std::string& type
){
    printf("%s deals %d damage to %s\n", attacker->status.name.c_str(), value, target->status.name.c_str());
    addFinalDamage
    (
        attacker->status.MaxHp,
        attacker->status.CurrentHp,
        attacker->status.MaxToughness,
        attacker->status.Toughness,
        attacker->status.MaxEP,
        attacker->status.CurrentEP,
        attacker->status.MaxShield,
        attacker->status.Shield,
        target->status.MaxHp,
        target->status.CurrentHp,
        target->status.MaxToughness,
        target->status.Toughness,
        target->status.MaxEP,
        target->status.CurrentEP,
        target->status.MaxShield,
        target->status.Shield,
        attacker->status.name,
        target->status.name,
        value,
        isCrit,
        vector,
        type
    );
}

void BattleLog::addDamageCtoE(
    Character* attacker,
    Enemy* target,
    int value,
    bool isCrit,
    const std::string& vector,
    const std::string& type
){  
    printf("%s deals %d damage to %s\n", attacker->status.name.c_str(), value, target->name.c_str());
    
    addFinalDamage(
        attacker->status.MaxHp,
        attacker->status.CurrentHp,
        attacker->status.MaxToughness,
        attacker->status.Toughness,
        attacker->status.MaxEP,
        attacker->status.CurrentEP,
        attacker->status.MaxShield,
        attacker->status.Shield,
        target->status.MaxHp,
        target->status.CurrentHp,
        target->status.MaxToughness,
        target->status.Toughness,
        target->status.MaxEP,
        target->status.CurrentEP,
        target->status.MaxShield,
        target->status.Shield,
        attacker->status.name,
        target->name,
        value,
        isCrit,
        vector,
        type
    );
}

void BattleLog::addDamageEtoC(
    Enemy* attacker,
    Character* target,
    int value,
    bool isCrit,
    const std::string& vector,
    const std::string& type
){
    printf("%s deals %d damage to %s\n", attacker->name.c_str(), value, target->status.name.c_str());
    addFinalDamage(
        attacker->status.MaxHp,
        attacker->status.CurrentHp,
        attacker->status.MaxToughness,
        attacker->status.Toughness,
        attacker->status.MaxEP,
        attacker->status.CurrentEP,
        attacker->status.MaxShield,
        attacker->status.Shield,
        target->status.MaxHp,
        target->status.CurrentHp,
        target->status.MaxToughness,
        target->status.Toughness,
        target->status.MaxEP,
        target->status.CurrentEP,
        target->status.MaxShield,
        target->status.Shield,
        attacker->name,
        target->status.name,
        value,
        isCrit,
        vector,
        type
    );
}

void BattleLog::addDamageEtoE(
    Enemy* attacker,
    Enemy* target,
    int value,
    bool isCrit,
    const std::string& vector,
    const std::string& type
){
    printf("%s deals %d damage to %s\n", attacker->name.c_str(), value, target->name.c_str());
    addFinalDamage(
        attacker->status.MaxHp,
        attacker->status.CurrentHp,
        attacker->status.MaxToughness,
        attacker->status.Toughness,
        attacker->status.MaxEP,
        attacker->status.CurrentEP,
        attacker->status.MaxShield,
        attacker->status.Shield,
        target->status.MaxHp,
        target->status.CurrentHp,
        target->status.MaxToughness,
        target->status.Toughness,
        target->status.MaxEP,
        target->status.CurrentEP,
        target->status.MaxShield,
        target->status.Shield,
        attacker->name,
        target->name,
        value,
        isCrit,
        vector,
        type
    );
}

void BattleLog::addFinalDamage(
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
    const std::string& type){
        events.push_back({
            attackerName, targetName, value, isCrit,
            attackerMaxHp, attackerCurrentHp, attackerMaxToughness, attackerCurrentToughness, attackerMaxEP, attackerCurrentEP, attackerMaxShield, attackerShield,
            targetMaxHp, targetCurrentHp, targetMaxToughness, targetCurrentToughness, targetMaxEP, targetCurrentEP, targetMaxShield, targetShield,
            vector, type
        });
    }


// eventsの内容を文字列形式に変換する
std::string BattleLog::toJson(){
    std::ostringstream ss;
    
    ss << "[";
    for(int i = 0; i < (int)events.size(); i++){
        if(i > 0) ss << ",";
        const auto& e = events[i];
        ss  << "{"
            << "\"attacker\":\"" << e.attackerName << "\","
            << "\"target\":\""   << e.targetName   << "\","
            << "\"damage\":"     << e.value        << ","
            << "\"isCrit\":"     << (e.isCrit ? "true" : "false") << ","
            << "\"attackerMaxHp\":"      << e.attackerMaxHp         << ","
            << "\"attackerCurrentHp\":"  << e.attackerCurrentHp     << ","
            << "\"attackerMaxToughness\":" << e.attackerMaxToughness << ","
            << "\"attackerCurrentToughness\":" << e.attackerCurrentToughness << ","
            << "\"attackerMaxEP\":"      << e.attackerMaxEP         << ","
            << "\"attackerCurrentEP\":"  << e.attackerCurrentEP     << ","
            << "\"attackerMaxShield\":"  << e.attackerMaxShield     << ","
            << "\"attackerShield\":"     << e.attackerShield        << ","
            << "\"targetMaxHp\":"      << e.targetMaxHp         << ","
            << "\"targetCurrentHp\":"  << e.targetCurrentHp     << ","
            << "\"targetMaxToughness\":" << e.targetMaxToughness << ","
            << "\"targetCurrentToughness\":" << e.targetCurrentToughness << ","
            << "\"targetMaxEP\":"      << e.targetMaxEP         << ","
            << "\"targetCurrentEP\":"  << e.targetCurrentEP     << ","
            << "\"targetMaxShield\":"  << e.targetMaxShield     << ","
            << "\"targetShield\":"     << e.targetShield        << ","
            << "\"vector\":\""   << e.vector        << "\","
            << "\"type\":\""     << e.type          << "\""
            << "}";
    }
    ss << "]";
    return ss.str();
}