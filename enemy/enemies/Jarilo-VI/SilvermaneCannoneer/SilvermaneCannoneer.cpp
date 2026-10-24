#include "SilvermaneCannoneer.h"
#include "..\..\..\..\common\EnemyIdGenerator.h"
#include "..\..\..\..\character\Character.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\calcs\Calc.h"
#include "..\..\..\..\loader\jsonloader\CharacterJson.h"
#include "..\..\..\..\battle\BattleContext.h"

SilvermaneCannoneer::SilvermaneCannoneer(){
    name = "SilvermaneCannoneer";
    id   = EnemyLoader::nameToId(name);
    enemy_id = get_next_enemyId();
    // JSONからステータスを読む
    status = CharacterJson::loadEnemyStatus(name);

    // JSONから弱点を読む
    CharacterJson::loadEnemyWeakness(name, weakList, weakCount);
}

SilvermaneCannoneer::~SilvermaneCannoneer() {}

void SilvermaneCannoneer::act(BattleContext& ctx) {
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    srand((unsigned int) time(NULL));
    int select = rand() % SILVERMANECANNONEER_MAX;

    if(select == BARRAGE){ 
        Barrage(ctx);
    }else if(select == COVERINGSUPPORT){
        srand((unsigned int) time(NULL));
        int idx = rand() % enemies.size();
        CoveringSupport(ctx, idx);

    }    

}

void SilvermaneCannoneer::Barrage(BattleContext& ctx) {
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg = 0.0f;
    int idx = mDamageCalc.AggroTargetSelect(party);  
    Character* target = party[idx];
    Character* leftCharacter = (idx - 1 >= 0) ? party[idx - 1] : nullptr;
    Character* rightCharacter = (idx + 1 < (int)party.size()) ? party[idx + 1] : nullptr;
    printf("[%s] %s に攻撃！\n",
        name.c_str(), target->status.name.c_str());
;
    dmg = mDamageCalc.EnemyDamage(target, this, ActType_1, -1, false, 0.0f, 0.0f, ctx);
    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(target), static_cast<int>(dmg), false, "EtoC", "enemy");
    target->takeDamage(static_cast<int>(dmg), id, enemy_id, ctx, ELEMENT_PHYSICAL);
    
    if(leftCharacter != nullptr) {
        dmg = mDamageCalc.EnemyDamage(leftCharacter, this, ActType_2, -1, false, 0.0f, 0.0f, ctx);
        BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(leftCharacter), static_cast<int>(dmg), false, "EtoC", "enemy");
        leftCharacter->takeDamage(static_cast<int>(dmg), id, enemy_id, ctx, ELEMENT_PHYSICAL);
    }
    if(rightCharacter != nullptr) {
        dmg = mDamageCalc.EnemyDamage(rightCharacter, this, ActType_2, -1, false, 0.0f, 0.0f, ctx);
        BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(rightCharacter), static_cast<int>(dmg), false, "EtoC", "enemy");
        rightCharacter->takeDamage(static_cast<int>(dmg), id, enemy_id, ctx, ELEMENT_PHYSICAL);
    }


}

void SilvermaneCannoneer::CoveringSupport(BattleContext& ctx, int idx) {
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    Enemy* target = enemies[idx];

    printf("[%s] %s にカバーリングサポート！\n",
        name.c_str(), target->name.c_str());

    // カバーリングサポートの効果を適用する処理をここに追加
    BuffEntry buff;
    buff.sourceId   = this->id;
    buff.uniqueId   = enemy_id;
    buff.either     = BUFF;
    buff.buffId     = BUFFID_SILVERMANECANNONEER_SUPPORT;
    buff.type       = BUFF_DEBUFF_MAX;
    buff.isChar     = false;
    buff.isSkill    = true;
    buff.isDoT  = false;
    buff.value      = 0.0f; 
    buff.duration   = -1; 
    buff.stack      = 0;
    buff.durationType = DURATION_TYPE_FOREVER;
    
    target->removeBuffByBuffId(buff.buffId);
    target->addBuff(buff);
}

void SilvermaneCannoneer::followUp(Character& target, BattleContext& ctx, int select) {
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies(); 
    Character* leftCharacter = ctx.getLeftCharacterByIndex(select);
    Character* rightCharacter = ctx.getRightCharacterByIndex(select);
    float dmg = 0.0f;

    dmg = mDamageCalc.EnemyDamage(&target, this, ActType_3,-1, false, 0.0f, 0.0f, ctx);
    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(&target), static_cast<int>(dmg), false, "EtoC", "enemy");
    target.takeDamage(static_cast<int>(dmg), id, enemy_id, ctx, ELEMENT_PHYSICAL);


    if(leftCharacter != nullptr) {
        dmg = mDamageCalc.EnemyDamage(leftCharacter, this, ActType_3, -1, false, 0.0f, 0.0f, ctx);
        BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(leftCharacter), static_cast<int>(dmg), false, "EtoC", "enemy");
        leftCharacter->takeDamage(static_cast<int>(dmg), id, enemy_id, ctx, ELEMENT_PHYSICAL);
    }
    if(rightCharacter != nullptr) {
        dmg = mDamageCalc.EnemyDamage(rightCharacter, this, ActType_3, -1, false, 0.0f, 0.0f, ctx);
        BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(rightCharacter), static_cast<int>(dmg), false, "EtoC", "enemy");
        rightCharacter->takeDamage(static_cast<int>(dmg), id, enemy_id, ctx, ELEMENT_PHYSICAL);
    }
    
}