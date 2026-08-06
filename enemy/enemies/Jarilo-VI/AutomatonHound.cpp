#include "AutomatonHound.h"
#include "../../../common/EnemyIdGenerator.h"
#include "../../../character/Character.h"
#include "../../../battle/BattleLog.h"
#include "../../../battle/BattleSimulator.h"
#include "../../../battle/DamageCalc.h"
#include "../../../loader/jsonloader/CharacterJson.h"

AutomatonHound::AutomatonHound()
{
    name = "AutomatonHound";
    id = EnemyLoader::nameToId(name);
    enemy_id = get_next_enemyId();
    status = CharacterJson::loadEnemyStatus(name);

    CharacterJson::loadEnemyWeakness(name, weakList,weakCount);
}

AutomatonHound::~AutomatonHound()
{
}

void AutomatonHound::act(std::vector<Character*>& party, std::vector<Enemy*>& enemies){
    srand((unsigned int) time(NULL));
    int selection = rand() % AUTOMATONHOUND_MAX;
    printf("[AutomatonHound act] select = %d\n", selection);
    
    if(selection == VERTICALSTRIKE){
        AutomatonHound::VerticalStrike(party, enemies);
        
    }else if(selection == SELEFHEALINGMODULE){
        
    }
} 

void AutomatonHound::VerticalStrike(std::vector<Character*>& party, std::vector<Enemy*>& enemies){
    Damage d;
    srand((unsigned int) time(NULL));
    int idx = rand() % party.size();
    Character* target = party[idx];

    printf("[%s] %s に攻撃！\n",
    name.c_str(), target->name.c_str());

    float dmg = d.Damage_calc(
        d.BaseDmg_calc(status.Atk, 2.5f, 0),
        d.DamageCalc_critMultiplier(false, status.CritDmg),
        d.DamageCoefficient_calc(status.Physical_DMG_Boost, 0.0f),
        d.WeakMultiplier(status.Weaken),
        d.DamageCalc_defMultiplier(target->status.Level,
        status.Level, target->status.RealDef, 0.0f, status.def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(target->status.Physical_RES, status.Physical_RES_PEN),
        d.DMGTaken_calc(status.Physical_DMG_Taken, 0.0f),
        d.DMG_Mitigation_Multiplier(target->buffs),
        1.0f,
        &target->status
    );

    target->takeDamage(dmg, ELEMENT_PHYSICAL);
    onAttack(*target, enemies, party, idx);
    BattleLog::addDamage(this->name, target->name, dmg, false, "enemy_basic");

    if(target->path == target->lightCone->path){
        target->lightCone->onHit(target, enemies);   // ← LightConeに追加
    }
}

void AutomatonHound::SelfHealingModule(std::vector<Character*>& party, std::vector<Enemy*>& enemies){
    int heal = this->status.MaxHp * 0.25f;
    printf("[SelfHealingModule] 味方(敵)の全体ヒール\n");
    for(auto & enemy: enemies){
        printf("[SelfHealingModule] for文の中\n");
        enemy->status.CurrentHp += heal;
        Status_ClampHp(&(enemy->status));
        BattleLog::addDamage(this->name, enemy->name, heal, false, "heal");
    }
}

