#include "BattleLog.h"
// staticメンバの定義
std::vector<DamageEvent> BattleLog::events;


void BattleLog::clear(){
    events.clear();
}

void BattleLog::addDamage(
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

void BattleLog::addFinalDamage(
    int damage
){
    
}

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