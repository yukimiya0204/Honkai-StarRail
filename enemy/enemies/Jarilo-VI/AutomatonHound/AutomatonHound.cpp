#include "AutomatonHound.h"
#include "..\..\..\..\common\EnemyIdGenerator.h"
#include "..\..\..\..\character\Character.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\..\loader\jsonloader\CharacterJson.h"
#include "..\..\..\..\battle\BattleContext.h"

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

void AutomatonHound::act(BattleContext& ctx){
    srand((unsigned int) time(NULL));
    int selection = rand() % AUTOMATONHOUND_MAX;
    printf("[AutomatonHound act] select = %d\n", selection);
    
    if(selection == VERTICALSTRIKE){
        AutomatonHound::VerticalStrike(ctx);
        
    }else if(selection == SELEFHEALINGMODULE){
        AutomatonHound::SelfHealingModule(ctx);
    }
} 

void AutomatonHound::VerticalStrike(BattleContext& ctx){
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    Damage d;
    int idx = d.AggroTargetSelect(party);  
   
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

    BattleLog::addDamage
    (
        status.MaxHp, status.CurrentHp, 
        status.MaxToughness, status.Toughness, 
        status.MaxEP, status.CurrentEP,
        status.MaxShield, status.Shield,
        target->status.MaxHp, math.sub(target->status.CurrentHp, static_cast<int>(dmg)), 
        target->status.MaxToughness, target->status.Toughness, 
        target->status.MaxEP, target->status.CurrentEP,
        target->status.MaxShield, target->status.Shield,
        this->name, target->name, static_cast<int>(dmg), false,
        "EtoC",
        "enemy_basic"
    );
    target->takeDamage(static_cast<int>(dmg), id, enemy_id, ctx, ELEMENT_PHYSICAL);
    onAttack(*target, ctx, idx);

    for(int i = 0; i < party.size(); i++){
        party[i]->onTakeDamaged(*this, ctx, i);
        if(party[i]->isSamePath){
            party[i]->lightCone->onHit(ctx, this);   // ← LightConeに追加
        }
    }

    
}

void AutomatonHound::SelfHealingModule(BattleContext& ctx){
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    int heal = this->status.MaxHp * 0.25f;
    printf("[SelfHealingModule] 味方(敵)の全体ヒール\n");
    for(auto & enemy: enemies){
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp, 
            status.MaxToughness, status.Toughness, 
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            enemy->status.MaxHp, math.sub(enemy->status.CurrentHp, -heal), 
            enemy->status.MaxToughness, enemy->status.Toughness, 
            enemy->status.MaxEP, enemy->status.CurrentEP,
            enemy->status.MaxShield, enemy->status.Shield,
            this->name, enemy->name, static_cast<int>(heal), false,
            "EtoE",
            "heal"
        );
        enemy->status.CurrentHp += heal;
        Status_ClampHp(&(enemy->status));
        
    }
}

