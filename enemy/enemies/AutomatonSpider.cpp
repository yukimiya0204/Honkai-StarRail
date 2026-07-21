#include "AutomatonSpider.h"
#include "../../character/Character.h"
#include "../../battle/BattleLog.h"
#include "../../battle/BattleSimulator.h"
#include "../../battle/DamageCalc.h"
#include "../../loader/jsonloader/CharacterJson.h"

AutomatonSpider::AutomatonSpider()
{
    name = "AutomatonSpider";
    id = EnemyLoader::nameToId(name);
    RamPercent = 2.0f;
    isModule = false;
    
    status = CharacterJson::loadEnemyStatus(name);

    CharacterJson::loadEnemyWeakness(name, weakList,weakCount);
}

AutomatonSpider::~AutomatonSpider()
{
}

void AutomatonSpider::act(std::vector<Character*>& party, std::vector<Enemy*>& enemies){
    //自己爆発モジュール状態なら自爆
    if(isModule){
        AutomatonSpider::SelfExplotionModule_Act(party, enemies);
        return;
    }

    int select = rand() % AUTOMATONSPIDER_MAX;

    if(select == RAM){
     AutomatonSpider::Ram_Act(party, enemies);
     return;
    }
    if(select == TIMEMODULE){
        if(isModule){
            printf("自己爆発モジュール状態");
        }else{
            isModule = true;
        }
        return;
    }
}

//通常攻撃
void AutomatonSpider::Ram_Act(std::vector<Character*>& party, std::vector<Enemy*>& enemies){
        Damage d;
        int idx = rand() % party.size();
        Character* target = party[idx];

        printf("[%s] %s に攻撃！\n",
        name.c_str(), target->name.c_str());

        int dmg = d.Damage_calc(
        d.BaseDmg_calc(status.Atk, 2.0f, 0),
        d.DamageCalc_critMultiplier(status.CritRate, status.CritDmg),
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
        BattleLog::addDamage(this->name, target->name, dmg, false, "enemy_basic");

        if(target->path == target->lightCone->path){
                target->lightCone->onHit(target, enemies);   // ← LightConeに追加
        }
    }

//自爆モジュール
void AutomatonSpider::SelfExplotionModule_Act(std::vector<Character*>& party, std::vector<Enemy*>& enemies){

    Damage d;
    BattleSimulator AutomatonSpider_bt;
    int idx = rand() % party.size();
    Character* target = party[idx];
    std::vector<Character*> targets = AutomatonSpider_bt.getAdjacentCharacters(target, party, idx);

    printf("[%s] %s に攻撃！\n",
    name.c_str(), target->name.c_str());

    for(auto & t : targets){

    int dmg = d.Damage_calc(
        d.BaseDmg_calc(status.Atk, 5.0f, 0),
        d.DamageCalc_critMultiplier(status.CritRate, status.CritDmg),
        d.DamageCoefficient_calc(status.Fire_DMG_Boost, 0.0f),
        d.WeakMultiplier(status.Weaken),
        d.DamageCalc_defMultiplier(t->status.Level,
        status.Level, t->status.RealDef, 0.0f, status.def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(t->status.Fire_RES, status.Fire_RES_PEN),
        d.DMGTaken_calc(status.Fire_DMG_Taken, 0.0f),
        d.DMG_Mitigation_Multiplier(t->buffs),
        1.0f,
        &t->status
        );

        t->takeDamage(dmg, ELEMENT_FIRE);
        BattleLog::addDamage(this->name, target->name, dmg, false, "splash");

        if(t->path == t->lightCone->path){
                t->lightCone->onHit(t, enemies);   // ← LightConeに追加
        }
    }

    status.CurrentHp = 0;

}


//死んだらモジュール
void AutomatonSpider::IfKilledEnemy(std::vector<Character*>& party, std::vector<Enemy*>& enemies) {
    /*Damage d;
    BattleSimulator AutomatonSpider;
     for(int i = 0; i < (int)enemies.size(); i++){
        if(enemies[i] == )
    }  int OwnIdx;
   */
    //自身のidxを取得してその隣の配列にもし敵がいる場合は、ダメージを与える関数にしたい。そのため自身のidxを知りたい

};

