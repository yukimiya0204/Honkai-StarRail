#include "AutomatonSpider.h"
#include "../../../common/EnemyIdGenerator.h"
#include "../../../character/Character.h"
#include "../../../battle/BattleLog.h"
#include "../../../battle/BattleSimulator.h"
#include "../../../battle/DamageCalc.h"
#include "../../../loader/jsonloader/CharacterJson.h"
#include "../../../battle/BattleContext.h"

AutomatonSpider::AutomatonSpider()
{
    name = "AutomatonSpider";
    id = EnemyLoader::nameToId(name);
    enemy_id = get_next_enemyId();
    RamPercent = 2.0f;
    isModule = false;
    
    status = CharacterJson::loadEnemyStatus(name);

    CharacterJson::loadEnemyWeakness(name, weakList,weakCount);
}

AutomatonSpider::~AutomatonSpider()
{
}


void AutomatonSpider::act(BattleContext& ctx) {
    //自己爆発モジュール状態なら自爆
    if(isModule){
        AutomatonSpider::SelfExplotionModule_Act(ctx);
        return;
    }
    srand((unsigned int) time(NULL));
    int select = rand() % AUTOMATONSPIDER_MAX;
    printf("[AutmatonSpider] select = %d\n", select);
    if(select == RAM){
     AutomatonSpider::Ram_Act(ctx);
     return;
    }else if(select == TIMEMODULE){
        if(isModule){
            printf("[AutomatonSpider] 自己爆発モジュール状態\n");
        }else{
            printf("isModuleをtrue\n");
            isModule = true;
        }
        return;
    }
}

//通常攻撃
void AutomatonSpider::Ram_Act(BattleContext& ctx){

    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    Damage d;
    int idx;
    do{
         // ランダムなキャラを攻撃
        srand((unsigned int) time(NULL));
        idx = rand() % party.size();
    }while(party[idx]->isAlive() == false);
   
    Character* target = party[idx];

    printf("[%s] %s に攻撃！\n",
    name.c_str(), target->name.c_str());

    float dmg = d.Damage_calc(
        d.BaseDmg_calc(status.Atk, 2.0f, 0),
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

    BattleLog::addDamage(this->name, target->name, dmg, false,
        target->status.MaxHp, math.sub(target->status.CurrentHp, dmg), target->status.MaxToughness,
        target->status.Toughness, status.MaxEP, status.CurrentEP, "enemy_basic");
    target->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_PHYSICAL);
    onAttack(*target, ctx, idx);

    for(int i = 0; i < party.size(); i++){
        party[i]->onTakeDamaged(*this, ctx, i);
        if(party[i]->path == party[i]->lightCone->path){
            party[i]->lightCone->onHit(party[i], ctx);   // ← LightConeに追加
        }
    }
}

//自爆モジュール
void AutomatonSpider::SelfExplotionModule_Act(BattleContext& ctx){
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    BattleSimulator& sim = ctx.getBattleSimulator();
    
    Damage d;
    int idx;
    do{
         // ランダムなキャラを攻撃
        srand((unsigned int) time(NULL));
        idx = rand() % party.size();
    }while(party[idx]->isAlive() == false);
    printf("[SelfExplotionModule_Act] select = %d\n", idx);
    Character* target = party[idx];
    std::vector<Character*> targets = ctx.getAdjacentCharacters(target, ctx, idx);

    printf("[%s] %s に攻撃！\n",
    name.c_str(), target->name.c_str());
    
     float dmg = d.Damage_calc(
        d.BaseDmg_calc(status.Atk, 5.0f, 0),
        d.DamageCalc_critMultiplier(false, status.CritDmg),
        d.DamageCoefficient_calc(status.Fire_DMG_Boost, 0.0f),
        d.WeakMultiplier(status.Weaken),
        d.DamageCalc_defMultiplier(target->status.Level,
        status.Level, target->status.RealDef, 0.0f, status.def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(target->status.Fire_RES, status.Fire_RES_PEN),
        d.DMGTaken_calc(status.Fire_DMG_Taken, 0.0f),
        d.DMG_Mitigation_Multiplier(target->buffs),
        1.0f,
        &target->status
        );

        BattleLog::addDamage(this->name, target->name, dmg, false,
            target->status.MaxHp, math.sub(target->status.CurrentHp, dmg), target->status.MaxToughness,
            target->status.Toughness, status.MaxEP, status.CurrentEP, "splash");
        target->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_FIRE);
        printf("爆発モジュール起動\n");

        for(int i = 0; i < party.size(); i++){
            party[i]->onTakeDamaged(*this, ctx, i);
            if(party[i]->path == party[i]->lightCone->path){
                party[i]->lightCone->onHit(party[i], ctx);   // ← LightConeに追加
            }
        }


    for(auto & t : targets){
        printf("[SelfExplotionModule_Act] %s\n", t->name.c_str());
    float dmg = d.Damage_calc(
        d.BaseDmg_calc(status.Atk, 5.0f, 0),
        d.DamageCalc_critMultiplier(false, status.CritDmg),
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

        BattleLog::addDamage(this->name, t->name, dmg, false,
            t->status.MaxHp, math.sub(t->status.CurrentHp, dmg), t->status.MaxToughness,
            t->status.Toughness, status.MaxEP, status.CurrentEP, "splash");
        t->takeDamage((int)dmg, id, enemy_id, ctx, ELEMENT_FIRE);
        printf("爆発モジュール起動\n");

        for(int i = 0; i < party.size(); i++){
            party[i]->onTakeDamaged(*this, ctx, i);
            if(party[i]->path == party[i]->lightCone->path){
                party[i]->lightCone->onHit(party[i], ctx);   // ← LightConeに追加
            }
        }
    }

    status.CurrentHp = 0;

}




//死んだらモジュール
void AutomatonSpider::IfKilledEnemy(BattleContext& ctx) {
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    // 1. 自身のインデックス（idx）を見つける
    printf("IfKilledEnemy\n");
    printf("status currenthp : %d\n", status.CurrentHp);
    int myIndex = -1;
    for (size_t i = 0; i < enemies.size(); ++i) {
        // enemies[i] と自分自身 (this) のアドレスが一致するか比較
        if (enemies[i] == this) {
            myIndex = static_cast<int>(i);
            break;
        }
    }
    int left_search;
    int right_search;
    if(myIndex == 2){//中央の時
        left_search = 2;
        right_search = 2;
    }else if(myIndex == 1){
        left_search = 1;
        right_search = 3;
    }else if(myIndex == 0){
        left_search = 0;
        right_search = 4;
    }else if(myIndex == 3){
        left_search = 3;
        right_search = 1;
    }else if(myIndex == 4){
        left_search = 4;
        right_search = 0;
    }
    

    

    // 2. 隣接する敵（例: 左右のインデックス）にダメージを与える
    // 左側の敵がいる場合 (myIndex - 1)

    for(int i = 1; i <= left_search; i++){
        if (myIndex - i >= 0) {
            Enemy* leftEnemy = enemies[myIndex - i];
            if (leftEnemy != nullptr && leftEnemy->isAlive()) {

                Damage d;
                float dmg = d.Damage_calc(
                d.BaseDmg_calc(status.MaxHp, 1.2f, 0),
                d.DamageCalc_critMultiplier(false, status.CritDmg),
                d.DamageCoefficient_calc(status.Fire_DMG_Boost, 0.0f),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(leftEnemy->status.Level,
                status.Level, leftEnemy->status.RealDef, 0.0f, status.def_Ignore),
                //次は属性耐性係数から
                d.AttributeRes_calc(leftEnemy->status.Fire_RES, status.Fire_RES_PEN),
                d.DMGTaken_calc(status.Fire_DMG_Taken, 0.0f),
                d.DMG_Mitigation_Multiplier(leftEnemy->buffs),
                1.0f,
                &leftEnemy->status
                );
                BattleLog::addDamage(this->name, leftEnemy->name, dmg, false,
                    leftEnemy->status.MaxHp, math.sub(leftEnemy->status.CurrentHp, dmg), leftEnemy->status.MaxToughness,
                    leftEnemy->status.Toughness, status.MaxEP, status.CurrentEP, "splash");
                leftEnemy->takeDamage((int)dmg, ELEMENT_FIRE, leftEnemy->id ,20.0f,"splash", ctx);
                break;
            }
        }
    }
    for(int i = 1; i <= right_search; i++){
        // 右側の敵がいる場合 (myIndex + 1)
        if (myIndex + 1 < (int)enemies.size()) {
            Enemy* rightEnemy = enemies[myIndex + 1];
            if (rightEnemy != nullptr && rightEnemy->isAlive()) {
                Damage d;
                float dmg = d.Damage_calc(
                d.BaseDmg_calc(status.MaxHp, 1.2f, 0),
                d.DamageCalc_critMultiplier(false, status.CritDmg),
                d.DamageCoefficient_calc(status.Fire_DMG_Boost, 0.0f),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(rightEnemy->status.Level,
                status.Level, rightEnemy->status.RealDef, 0.0f, status.def_Ignore),
                //次は属性耐性係数から
                d.AttributeRes_calc(rightEnemy->status.Fire_RES, status.Fire_RES_PEN),
                d.DMGTaken_calc(status.Fire_DMG_Taken, 0.0f),
                d.DMG_Mitigation_Multiplier(rightEnemy->buffs),
                1.0f,
                &rightEnemy->status
                );
                BattleLog::addDamage(this->name, rightEnemy->name, dmg, false,
                    rightEnemy->status.MaxHp, math.sub(rightEnemy->status.CurrentHp, dmg), rightEnemy->status.MaxToughness,
                    rightEnemy->status.Toughness, status.MaxEP, status.CurrentEP, "splash");
                rightEnemy->takeDamage((int)dmg, ELEMENT_FIRE, rightEnemy->id ,20,"splash", ctx);
                break;
            }
        }
    }
}
