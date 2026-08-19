#include "AutomatonBeetle.h"
#include "../../../common/EnemyIdGenerator.h"
#include "../../../character/Character.h"
#include "../../../battle/BattleLog.h"
#include "../../../battle/DamageCalc.h"
#include "../../../loader/jsonloader/CharacterJson.h"
#include "../../../battle/BattleContext.h"

/*class AutomatonBeetle : public Enemy {
public:
    AutomatonBeetle();
    ~AutomatonBeetle() override;

    void act(std::vector<Character*>& party) override;
};
*/

AutomatonBeetle::AutomatonBeetle(){
    name = "AutomatonBeetle";
    id   = EnemyLoader::nameToId(name);
    enemy_id = get_next_enemyId();
    HaveShield = false;
    // JSONからステータスを読む
    status = CharacterJson::loadEnemyStatus(name);

    // JSONから弱点を読む
    CharacterJson::loadEnemyWeakness(name, weakList, weakCount);
    
}

AutomatonBeetle::~AutomatonBeetle() {}

void AutomatonBeetle::act(BattleContext& ctx) {
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    
    Damage d;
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

    BattleLog::addDamage(this->name, target->name, dmg, false, 
        target->status.MaxHp, math.sub(target->status.CurrentHp, dmg), status.MaxToughness,
        status.Toughness, target->status.MaxEP, target->status.CurrentEP, "enemy_basic");
    if(!HaveShield){
        HaveShield = true;
    }
    target->takeDamage(static_cast<int>(dmg), id, enemy_id, ctx, ELEMENT_PHYSICAL);
    onAttack(*target, ctx, idx);

    for(int i = 0; i < party.size(); i++){
        if(party[i]->path == party[i]->lightCone->path){
            party[i]->lightCone->onHit(party[i], ctx);   // ← LightConeに追加
        }
    }
}


 //=======ダメージ・回復=======
void AutomatonBeetle::takeDamage(int dmg, Element attackElem, int id, float reduce,
        std::string type, BattleContext& ctx){
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

        printf("[finalDmg]受け取り : %d\n", dmg);
        if(dmg < 0) dmg = 0;
        
        if(HaveShield){
            printf("[AutomatonBeetle]シールドあり\n");
            HaveShield = false;
            return;
        }
        status.CurrentHp -= dmg;
        Status_ClampHp(&status);
        printf("current hp : %d\n", status.CurrentHp);
        if(status.CurrentHp == 0){
            printf("[takeDamage %s] currentHp : %d\n", name.c_str(), status.CurrentHp);
            IfKilledEnemy(ctx);

        }
        printf("[DEBUG] From takeDamage1\n");
        //靭性削りは靭性があるだけ
        printf("[toughness]%f / %f\n",status.Toughness, status.MaxToughness);
        printf("istouheness : %d", isToughnessBreak());
        if(!isToughnessBreak()){
            //靭性削り
            //printf("[DEBUG] From takeDamage2\n");
        reduceToughness(reduce, attackElem, id);
        }
       


        printf("[%s] %dダメージ -> HP %d / %d\n", 
            name.c_str(), dmg,
        status.CurrentHp, status.MaxHp);

}

bool AutomatonBeetle::isTargetable() const {
    return isTakenDamage && !HaveShield;
}