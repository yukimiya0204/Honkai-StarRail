#include <random>

#include "AutomatonBeetle.h"
#include "..\..\..\..\common\EnemyIdGenerator.h"
#include "..\..\..\..\character\Character.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\..\loader\jsonloader\CharacterJson.h"
#include "..\..\..\..\battle\BattleContext.h"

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
    int idx = d.AggroTargetSelect(party);  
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
    if(!HaveShield){
        printf("[%s] シールドなし -> バリア付与\n", name.c_str());
        HaveShield = true;
        canBeTakenDamage = false;
    }
    target->takeDamage(static_cast<int>(dmg), id, enemy_id, ctx, ELEMENT_PHYSICAL);
    onAttack(*target, ctx, idx);

    for(int i = 0; i < party.size(); i++){
        if(party[i]->isSamePath){
            party[i]->lightCone->onHit(ctx, this);   // ← LightConeに追加
        }
    }
}


 //=======ダメージ・回復=======
void AutomatonBeetle::takeDamage(int dmg, Character* source,
    std::string type, BattleContext& ctx)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

        printf("[finalDmg]受け取り : %d\n", dmg);
        if(dmg < 0) dmg = 0;
        
        if(HaveShield){
            printf("[AutomatonBeetle]シールドをはがした\n");
            HaveShield = false;
            return;
        }

        onTakeDamage(*source, ctx);
        status.CurrentHp -= dmg;
        Status_ClampHp(&status);
        printf("current hp : %d\n", status.CurrentHp);
        if(status.CurrentHp == 0){
            IfKilledEnemy(ctx);
            for(Character* c : party)
            {
                c->onEnemyKilled(*this, ctx, 0);
            }

        }

        printf("[%s] %dダメージ -> HP %d / %d\n", 
            name.c_str(), dmg,
        status.CurrentHp, status.MaxHp);
}

void AutomatonBeetle::checkTargetable(BattleContext& ctx) 
{
    if(HaveShield){
        canBeTakenDamage = false;
    }
    else
    {
        canBeTakenDamage = true;
    }
}