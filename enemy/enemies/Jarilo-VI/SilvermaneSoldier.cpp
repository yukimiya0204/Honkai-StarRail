#include "SilvermaneSoldier.h"
#include "../../../common/EnemyIdGenerator.h"
#include "../../../character/Character.h"
#include "../../../battle/BattleLog.h"
#include "../../../battle/DamageCalc.h"
#include "../../../loader/jsonloader/CharacterJson.h"

SilvermaneSoldier::SilvermaneSoldier(){
    name = "SilvermaneSoldier";
    id   = EnemyLoader::nameToId(name);
    enemy_id = get_next_enemyId();
    // JSONからステータスを読む
    status = CharacterJson::loadEnemyStatus(name);

    // JSONから弱点を読む
    CharacterJson::loadEnemyWeakness(name, weakList, weakCount);
    
}

SilvermaneSoldier::~SilvermaneSoldier() {}

void SilvermaneSoldier::act(std::vector<Character*>& party, std::vector<Enemy*>& enemies) {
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
    
    TirelessCharge(*target, enemies);

    target->takeDamage(dmg, ELEMENT_PHYSICAL);
    onAttack(*target, enemies, party, idx);
    BattleLog::addDamage(this->name, target->name, dmg, false, "enemy_basic");

    if(target->path == target->lightCone->path){
            target->lightCone->onHit(target, enemies);   // ← LightConeに追加
        }
}


void SilvermaneSoldier::TirelessCharge(Character& c, std::vector<Enemy*>& enemies){
    
    float realchance = CalcRealChance(1.0f, status.EffectHit, c.status.EffectRes, 0.0f);
    srand((unsigned int) time(NULL));
    float roll = (float)rand()/(float)RAND_MAX;

    if(roll <= realchance){
        BuffEntry buff;
<<<<<<< HEAD
        buff.sourceId = this->id;
        buff.either = DEBUFF;
        buff.buffId = DEBUFFID_SILVERMANESOLDIER_DEF_BOOST_DOWN;
=======
        buff.buffId = DEBUFFID_SILVERMANESOLDIER_DEF_BOOST_DOWN;
        buff.sourceId = id;
        buff.uniqueId = enemy_id;
        buff.duration = 2;
        buff.either = DEBUFF;
        buff.durationType = DURATION_TYPE_TURN;
        buff.IsSkill = false;
        buff.IsChar = false;
        buff.stack = 0;
>>>>>>> d5cb7d70e4f4b072b7567099eb79ab00370164df
        buff.type = DEBUFF_DEF_DOWN;
        buff.IsSkill = false;
        buff.value = 0.15f;
        buff.duration = 2;
        buff.stack = 0;
        buff.durationType = DURATION_TYPE_TURN;
  



        c.removeBuffByBuffId(buff.buffId);
        c.addBuff(buff);
    }
}