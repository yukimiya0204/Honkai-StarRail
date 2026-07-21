#include "BattleLog.h"
// staticメンバの定義
std::vector<DamageEvent> BattleLog::events;


void BattleLog::clear(){
    events.clear();
}

void BattleLog::addDamage(
    const std::string& attackerName,
    const std::string& targetName,
    int damage,
    bool isCrit,
    const std::string& type){
        events.push_back({attackerName, targetName, damage, isCrit, type});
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
            << "\"damage\":"     << e.damage        << ","
            << "\"isCrit\":"     << (e.isCrit ? "true" : "false") << ","
            << "\"type\":\""     << e.type          << "\""
            << "}";
    }
    ss << "]";
    return ss.str();
}