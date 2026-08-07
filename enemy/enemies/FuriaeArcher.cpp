//=====================
//WarArmer isnot available to control in this program with another enemy once.
//you come here again after .
//==================

#include "FuriaeArcher.h"
#include "../../common/EnemyIdGenerator.h"
#include "../../character/Character.h"
#include "../../battle/BattleLog.h"
#include "../../battle/DamageCalc.h"
#include "../../loader/jsonloader/CharacterJson.h"


FuriaeArcher::FuriaeArcher(){
    name = "FuriaeArcher";
    id   = EnemyLoader::nameToId(name);
    enemy_id = get_next_enemyId();
    // JSONからステータスを読む
    status = CharacterJson::loadEnemyStatus(name);

    // JSONから弱点を読む
    CharacterJson::loadEnemyWeakness(name, weakList, weakCount);
    
    BuffEntry buff;
<<<<<<< HEAD
        buff.sourceId = this->id;
        buff.either   = BUFF;
=======
        buff.sourceId = id;
        buff.uniqueId = enemy_id;
>>>>>>> d5cb7d70e4f4b072b7567099eb79ab00370164df
        buff.duration = 3;
        buff.durationType = DURATION_TYPE_FOREVER;
        buff.stack = 3;
        buff.IsChar = false;
        buff.value = 0.10f;
        buff.type = BUFF_DMG_MIGRATION_UP;
    buffs.push_back(buff);

    skillHit = 5;
    
}

FuriaeArcher::~FuriaeArcher() {}

void FuriaeArcher::act(std::vector<Character*>& party, std::vector<Enemy*>& enemies) {
    Damage d;
    
    bool check = false;
    int count = 0;

    for(int i = 0; i < party.size(); i++){

        float dmg = d.Damage_calc(
            d.BaseDmg_calc(status.Atk, 1.0f, 0),
            d.DamageCalc_critMultiplier(check, status.CritDmg),
            d.DamageCoefficient_calc(status.Physical_DMG_Boost, 0.0f),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(party[i]->status.Level,
            status.Level, party[i]->status.RealDef, 0.0f, status.def_Ignore),
            //次は属性耐性係数から
            d.AttributeRes_calc(party[i]->status.Physical_RES, status.Physical_RES_PEN),
            d.DMGTaken_calc(status.Physical_DMG_Taken, 0.0f),
            d.DMG_Mitigation_Multiplier(party[i]->buffs),
            0.9f,
            &party[i]->status
        );
        count++;
        party[i]->takeDamage(dmg, ELEMENT_PHYSICAL);
        onAttack(*party[i], enemies, party, i);
        BattleLog::addDamage(this->name, party[i]->name, dmg, false, "enemy_basic");

        if(party[i]->path == party[i]->lightCone->path){
                party[i]->lightCone->onHit(party[i], enemies);   // ← LightConeに追加
        }
    }

    while(count < 5){
            // ランダムなキャラを攻撃
        srand((unsigned int) time(NULL));
        int idx = rand() % party.size();
        Character* target = party[idx];

        printf("[%s] %s に攻撃！\n",
            name.c_str(), target->name.c_str());
        
        
    bool check = false;

    float dmg = d.Damage_calc(
        d.BaseDmg_calc(status.Atk, 3.0f, 0),
        d.DamageCalc_critMultiplier(check, status.CritDmg),
        d.DamageCoefficient_calc(status.Physical_DMG_Boost, 0.0f),
        d.WeakMultiplier(status.Weaken),
        d.DamageCalc_defMultiplier(target->status.Level,
        status.Level, target->status.RealDef, 0.0f, status.def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(target->status.Physical_RES, status.Physical_RES_PEN),
        d.DMGTaken_calc(status.Physical_DMG_Taken, 0.0f),
        d.DMG_Mitigation_Multiplier(target->buffs),
        0.9f,
        &target->status
    );

    target->takeDamage(dmg, ELEMENT_PHYSICAL);
    onAttack(*target, enemies, party, idx);
    BattleLog::addDamage(this->name, target->name, dmg, false, "enemy_basic");

    if(target->path == target->lightCone->path){
            target->lightCone->onHit(target, enemies);   // ← LightConeに追加
        }
    }

}