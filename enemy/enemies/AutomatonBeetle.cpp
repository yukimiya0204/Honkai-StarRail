#include "AutomatonBeetle.h"
#include "../../character/Character.h"
#include "../../battle/BattleLog.h"
#include "../../battle/DamageCalc.h"
#include "../../loader/jsonloader/CharacterJson.h"

/*class AutomatonBeetle : public Enemy {
public:
    AutomatonBeetle();
    ~AutomatonBeetle() override;

    void act(std::vector<Character*>& party) override;
};
*/

AutomatonBeetle::AutomatonBeetle(){
    name = "AutomatonBeetle";
    id   = 0;
    // JSONからステータスを読む
    status = CharacterJson::loadEnemyStatus(name);

    // JSONから弱点を読む
    CharacterJson::loadEnemyWeakness(name, weakList, weakCount);
    
    /*BuffEntry buff;
        buff.sourceId = id;
        buff.duration = 3;
        buff.durationType = DURATION_TYPE_FOREVER;
        buff.stack = 3;
        buff.value = 0.10f;
        buff.type = BUFF_DMG_MIGRATION_UP;
    buffs.push_back(buff);
    */
}

AutomatonBeetle::~AutomatonBeetle() {}

void AutomatonBeetle::act(std::vector<Character*>& party, std::vector<Enemy*>& enemies) {
    Damage d;
    // ランダムなキャラを攻撃
    int idx = rand() % party.size();
    Character* target = party[idx];

    printf("[%s] %s に攻撃！\n",
        name.c_str(), target->name.c_str());

    bool check = false;

     int dmg = d.Damage_calc(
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
    BattleLog::addDamage(this->name, target->name, dmg, false, "enemy_basic");

    if(target->path == target->lightCone->path){
            target->lightCone->onHit(target, enemies);   // ← LightConeに追加
        }
}