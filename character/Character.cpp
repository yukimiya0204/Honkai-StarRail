#include <cstdio>
#include <algorithm>


#include "Character.h"
#include "characters\nihility\Welt\Welt.h"
#include "characters\harmony\Tingyun\Tingyun.h"
#include "characters\abundance\Bailu\Bailu.h"
#include "..\enemy\Enemy.h"
#include "..\battle\BattleLog.h"
#include "..\battle\calcs\damageCalcs\DotCalc\DoTCalc.h"
#include "..\loader\JsonLoader.h"
#include "..\battle\BattleContext.h"
#include "..\battle\ActionPoints.h"




Character::Character()
    :id(CHARACTER_ID_UNKNOWN)
    ,element(ELEMENT_PHYSICAL)
    ,path(PATH_THEHUNT)
    ,isSamePath(false)
    ,isTurnSkip(false)
    ,lightcone(nullptr) 
    ,notUseTurn(false)
    ,oneMore(false)
    ,isAdditionalTurn(false)
    ,isCritOnAttack(false)
    ,remainingExtraTurn(0)
    {
        
    }
Character::~Character(){

};



void Character::gainEP(float amount){
    status.currentEP += amount * (1.0f + status.energyRegene);
    Status_ClampEP(&status);
}

bool Character::canUseUltimate()const{
    return status.currentEP >= status.ableEP;
}

void Character::consumeEP(){
    status.currentEP -= status.ableEP;
    if(status.currentEP < 0){
        printf("ERROR: Because of the minus CurrentEP\n");
    }
}



bool Character::isCritical(){

    // 乱数の初期化と会心判定
    float roll = RandomGen::getRandomFloat();
    bool isCrit = false;

    if(roll < status.critRate)
    {
        isCrit = true;    
        if(isCritOnAttack == false) isCritOnAttack = true;
    }     
    return isCrit;
}

void Character::reductionToughness(Enemy& enemy, float amount, Element element, BattleContext& ctx)
{
    if(!enemy.isToughnessBreak())
    {
        enemy.reduceToughness(ctx, amount, element, id);
    }   
}


void Character::takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
    Enemy* enemy = ctx.getEnemyById(id, enemy_id);
     if(status.shield > 0)
    {
        status.shield -= dmg;
        if(status.shield < 0)
        {
            int dmgToHp = std::abs(status.shield);
            status.shield = 0;
            status.CurrentHp -= dmgToHp;
        }
    }
    else
    {
        status.CurrentHp -= dmg;
    }
    onTakeDamaged(*enemy, ctx, ctx.getEnemyIndex(enemy));
    lightcone->onHitlightcone(ctx, enemy, id);
    
    applyBuffsByDamageTaken(*this, ctx);
    Status_ClampHp(&status);
    if(!isAlive())
    {
        onDead(ctx);
        lightcone->onDeathlightcone(ctx, enemy, id);
        applyBuffsByDeath(*this, ctx);
    }

    printf("[%s] %dダメージ -> %d/%d\n",
    status.name.c_str(), dmg, 
    status.CurrentHp, status.MaxHp);
}

// デバフを受ける処理 Enemyとの差があるかわからないため記述
void Character::takeDebuff(int dmg, CharacterID id, Unit_ID enemy_id, Element element, BattleContext& ctx){
    printf("[finalDmg]受け取り : %d\n", dmg);
    if(dmg < 0) dmg = 0;

    status.CurrentHp -= dmg;
    Status_ClampHp(&status);

    if(!isAlive())
    {
        onDead(ctx);
        lightcone->onDeathlightcone(ctx, ctx.getEnemyById(id, enemy_id), id);
        applyBuffsByDeath(*this, ctx);
    }
    
    printf("[%s] %dダメージ -> HP %d / %d\n", 
        status.name.c_str(), dmg,
        status.CurrentHp, status.MaxHp);

}

void Character::checkTargetableForEnemies(std::vector<Enemy*>& enemies, BattleContext& ctx)
{
   for(auto& enemy : enemies)
   {
    enemy->checkTargetable(ctx);
   }
}



// ターン開始時に特定のバフの状態をチェックし、条件に応じて削除する処理
void Character::onTurnStartToCheckBuffs(BattleContext& ctx)
{
    std::vector<Character*>& party = ctx.getParty();

    for(auto & buff : buffs)
    {
        // ここが問題
        if(buff.buffId == BUFFID_BAILU_MIGRATION_UP)
        {
            bool hasUltBuff = std::none_of(buffs.begin(), buffs.end(),
                [](const BuffEntry& b){ return b.buffId == BUFFID_BAILU_ULT_BUFF; });
            if(hasUltBuff){
                removeBuffByBuffId(BUFFID_BAILU_MIGRATION_UP);
            }
        }
    }

}


//--------------------------
//DoT処理 味方がうける処理
//-------------------------
void Character::tickDebuffs(BattleContext& ctx) {
    for(auto & buff : buffs){
        if(buff.isDoT)
        {
            if(buff.isSkill)
            {
                tickSkillDebuffs(ctx, buff);
                buff.duration--;
                continue;
            }        
            switch(buff.type)
            {
                //出血デバフ
                case DEBUFF_BLEED:
                {
                    // sourceId からアタッカーのステータスを取得
                    Enemy* attacker = ctx.getEnemyById(buff.sourceId, buff.uniqueId);
                    float dmg = DoTCalc::CalcBleedDmg(&attacker->status, &status, attacker->isEliteEnemy);
                    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(attacker), false, static_cast<int>(dmg), "EtoC", "dot");
                    takeDebuff(static_cast<int>(dmg), buff.sourceId, buff.uniqueId, ELEMENT_PHYSICAL, ctx);
                    buff.duration--;
                    printf("[出血] %s に %d ダメージ (残り%dターン)\n",//デバック用
                        JsonLoader::idToNameJp(id).c_str(), (int)dmg, buff.duration);
                    break;
                }
                //燃焼デバフ
                case DEBUFF_BURN:
                {
                    // sourceId からアタッカーのステータスを取得
                    Enemy* attacker = ctx.getEnemyById(buff.sourceId, buff.uniqueId);
                    float dmg = DoTCalc::CalcBurnDmg(&attacker->status, &status);
                    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(attacker), false, static_cast<int>(dmg), "EtoC", "dot");
                    takeDebuff(static_cast<int>(dmg), buff.sourceId, buff.uniqueId, ELEMENT_FIRE, ctx);
                    buff.duration--;
                    printf("[火傷] %s に %d ダメージ (残り%dターン)\n",//デバック用
                        JsonLoader::idToNameJp(id).c_str(), (int)dmg, buff.duration);
                    break;
                }

                //凍結デバフ
                case DEBUFF_FROZEN:
                {
                    Enemy* attacker = ctx.getEnemyById(buff.sourceId, buff.uniqueId);
                    float dmg = DoTCalc::CalcFrozenDmg(&attacker->status, &status);
                    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(attacker), false, static_cast<int>(dmg), "EtoC", "dot");
                    takeDebuff(static_cast<int>(dmg), buff.sourceId, buff.uniqueId, ELEMENT_ICE, ctx);
                    buff.duration--;
                    isTurnSkip = true;
                    ActionPoints& ap = ctx.getActionPoints();
                    TurnUnit* tu = ap.getSearchUnit(this);
                    ap.ActionPoint_reset(tu);
                    ap.ActionPoints_plus_percent(tu, 0.50f);
                    printf("[凍結] %s に %d ダメージ (残り%dターン)\n",//デバック用
                        JsonLoader::idToNameJp(id).c_str(), (int)dmg, buff.duration);
                    break;
                }

                //感電デバフ
                case DEBUFF_SHOCK:
                {
                    // sourceId からアタッカーのステータスを取得
                    Enemy* attacker = ctx.getEnemyById(buff.sourceId, buff.uniqueId);
                    float dmg = DoTCalc::CalcShockDmg(&attacker->status, &status);
                    BattleLog::addDamage(static_cast<void*>(this), static_cast<void*>(attacker), false, static_cast<int>(dmg), "EtoC", "dot");
                    takeDebuff(static_cast<int>(dmg), buff.sourceId, buff.uniqueId,  ELEMENT_LIGHTNING, ctx);
                    buff.duration--;
                    printf("[感電] %s に %d ダメージ (残り%dターン)\n",//デバック用
                        JsonLoader::idToNameJp(id).c_str(), (int)dmg, buff.duration);
                    break;
                }
                //風化デバフ
                case DEBUFF_WINDSHEAR:
                {
                    // sourceId からアタッカーのステータスを取得
                    Enemy* attacker = ctx.getEnemyById(buff.sourceId, buff.uniqueId);
                    float dmg = DoTCalc::CalcWindshearDmg(&attacker->status, &status, buff.stack, buff.stack);
                    BattleLog::addDamage(static_cast<void*>(attacker), static_cast<void*>(this), false, static_cast<int>(dmg), "EtoC", "dot");
                    takeDebuff(static_cast<int>(dmg), buff.sourceId, buff.uniqueId, ELEMENT_WIND, ctx);
                    buff.duration--;
                    printf("[風化] %s に %d ダメージ (残り%dターン)\n",//デバック用
                        JsonLoader::idToNameJp(id).c_str(), (int)dmg, buff.duration);
                    break;
                }
                //もつれデバフ
                case DEBUFF_ENTANGLEMENT:
                {
                    buff.duration--;
                    printf("[もつれ] %s に残り%dターン\n",//デバック用
                        JsonLoader::idToNameJp(id).c_str(), buff.duration);
                    break;
                }
               
                case DEBUFF_IMPRISMONMENT:
                {
                    buff.duration--;
                    printf("[監禁] %s に残り%dターン\n",//デバック用
                        JsonLoader::idToNameJp(id).c_str(), buff.duration);
                    break;
                }

                default: break;
            }
        }
    }
}

//出血のデバフ適用
void Character::applyBleedDebuff(BattleContext& ctx, Enemy& enemy) 
{
    BuffEntry bleedDebuff;
    bleedDebuff.sourceId = id; // アタッカーのIDを設定
    bleedDebuff.uniqueId = enemy.enemy_id;
    bleedDebuff.either = DEBUFF;
    bleedDebuff.buffId = BUFFID_MAX;
    bleedDebuff.type = DEBUFF_BLEED; // 出血デバフのタイプを設定
    bleedDebuff.isOwnBuff = false;
    bleedDebuff.isChar = true;
    bleedDebuff.isSkill = true;
    bleedDebuff.isDoT = true;
    bleedDebuff.value = 0.0f;
    bleedDebuff.duration = 2; // 出血のターン数を設定
    bleedDebuff.durationType = DURATION_TYPE_SUSTAIN;
    addBuff(bleedDebuff);
}


//燃焼のデバフ適用
void Character::applyBurnDebuff(BattleContext& ctx, Enemy& enemy)
{
    BuffEntry burnDebuff;
    burnDebuff.sourceId = id; // アタッカーのIDを設定
    burnDebuff.uniqueId = enemy.enemy_id;
    burnDebuff.either = DEBUFF;
    burnDebuff.buffId = BUFFID_MAX;
    burnDebuff.type = DEBUFF_BURN; // 燃焼デバフのタイプを設定
    burnDebuff.isOwnBuff = false;
    burnDebuff.isChar = true;
    burnDebuff.isSkill = true;
    burnDebuff.isDoT = true;
    burnDebuff.value = 0.0f;
    burnDebuff.duration = 2; // 燃焼のターン数を設定
    burnDebuff.durationType = DURATION_TYPE_SUSTAIN;
    addBuff(burnDebuff);
}

//凍結のデバフ適用
void Character::applyFrozenDebuff(BattleContext& ctx, Enemy& enemy)
{
    // 凍結デバフの適用処理をここに実装
    BuffEntry freezeDebuff;
    freezeDebuff.sourceId = id; // アタッカーのIDを設定
    freezeDebuff.uniqueId = enemy.enemy_id;
    freezeDebuff.either = DEBUFF;
    freezeDebuff.buffId = BUFFID_MAX;
    freezeDebuff.type = DEBUFF_FROZEN; // 凍結デバフのタイプを設定
    freezeDebuff.isOwnBuff = false;
    freezeDebuff.isChar = true;
    freezeDebuff.isSkill = true;
    freezeDebuff.isDoT = true;
    freezeDebuff.value = 0.0f;
    freezeDebuff.duration = 1; // 凍結のターン数を設定
    freezeDebuff.durationType = DURATION_TYPE_SUSTAIN;
    addBuff(freezeDebuff);
}

//感電のデバフ適用
void Character::applyShockDebuff(BattleContext& ctx, Enemy& enemy)
{
    BuffEntry shockDebuff;
    shockDebuff.sourceId = id; // アタッカーのIDを設定
    shockDebuff.uniqueId = enemy.enemy_id;
    shockDebuff.either = DEBUFF;
    shockDebuff.buffId = BUFFID_MAX;
    shockDebuff.type = DEBUFF_SHOCK; // 感電デバフのタイプを設定
    shockDebuff.isOwnBuff = false;
    shockDebuff.isChar = true;
    shockDebuff.isSkill = true;
    shockDebuff.isDoT = true;
    shockDebuff.value = 0.0f;
    shockDebuff.duration = 2; // 感電のターン数を設定
    shockDebuff.durationType = DURATION_TYPE_SUSTAIN;
    addBuff(shockDebuff);
}

//風化のデバフ適用
void Character::applyWindShearDebuff(BattleContext& ctx, Enemy& enemy)
{
    BuffEntry windshearDebuff;
    windshearDebuff.sourceId = id; // アタッカーのIDを設定
    windshearDebuff.uniqueId = enemy.enemy_id;
    windshearDebuff.either = DEBUFF;
    windshearDebuff.buffId = BUFFID_MAX;
    windshearDebuff.type = DEBUFF_WINDSHEAR; 
    windshearDebuff.isOwnBuff = false;
    windshearDebuff.isChar = true;
    windshearDebuff.isSkill = true;
    windshearDebuff.isDoT = true;
    windshearDebuff.value = 0.0f;
    windshearDebuff.duration = 2; 
    windshearDebuff.stack = 1;
    windshearDebuff.durationType = DURATION_TYPE_SUSTAIN;
    addBuff(windshearDebuff);
}

//もつれのデバフ適用
void Character::applyEntanglementDebuff(BattleContext& ctx, Enemy& enemy)
{
    BuffEntry entangleDebuff;
    entangleDebuff.sourceId = id; // アタッカーのIDを設定   
    entangleDebuff.uniqueId = enemy.enemy_id;
    entangleDebuff.either = DEBUFF;
    entangleDebuff.buffId = BUFFID_MAX;
    entangleDebuff.type = DEBUFF_ENTANGLEMENT; 
    entangleDebuff.isOwnBuff = false;
    entangleDebuff.isChar = true;
    entangleDebuff.isSkill = true;
    entangleDebuff.isDoT = true;
    entangleDebuff.value = 0.0f;
    entangleDebuff.duration = 1; 
    entangleDebuff.stack = 1;
    entangleDebuff.durationType = DURATION_TYPE_SUSTAIN;
    addBuff(entangleDebuff);
    
}

//もつれの行動ポイントデバフ適用
void Character::applyEntanglementActionPointDebuff(BattleContext& ctx, Enemy& enemy)
{
    ActionPoints& ap = ctx.getActionPoints();
    ap.ActionPoints_minus_percent(ap.getSearchUnit(this), 0.20f * (1.0f + enemy.status.breakEff));
}

void Character::applyImprisonmentDebuff(BattleContext& ctx, Enemy& enemy){
    BuffEntry imprisonDebuff;
    imprisonDebuff.sourceId = id; // アタッカーのIDを設定
    imprisonDebuff.uniqueId = enemy.enemy_id;
    imprisonDebuff.either = DEBUFF;
    imprisonDebuff.buffId = DEBUFFID_IMPRISMONMENT;
    imprisonDebuff.type = DEBUFF_SPD_DOWN; 
    imprisonDebuff.isOwnBuff = false;
    imprisonDebuff.isChar = true;
    imprisonDebuff.isSkill = true;
    imprisonDebuff.isDoT = true;
    imprisonDebuff.value = 0.10f;
    imprisonDebuff.duration = 1; 
    imprisonDebuff.durationType = DURATION_TYPE_SUSTAIN;
    addBuff(imprisonDebuff);
    applyImprisonmentActionPointDebuff(ctx, enemy);
}


void Character::applyImprisonmentActionPointDebuff(BattleContext& ctx, Enemy& enemy)
{
    ActionPoints& ap = ctx.getActionPoints();
    ap.ActionPoints_minus_percent(ap.getSearchUnit(this), 0.30f * (1.0f + enemy.status.breakEff));
}



void Character::tickSkillDebuffs(BattleContext& ctx, const BuffEntry& buff){

    switch(buff.buffId){
        case DEBUFFID_SILVERMANEGUNNER_BLEED:
        {
            Enemy* attacker = ctx.getEnemyById(buff.sourceId, buff.uniqueId);
            float dmg = DoTCalc::SilvermaneGunnerSkillBleedDmg(&attacker->status, &status, buff.value);
            BattleLog::addDamage(static_cast<void*>(attacker), static_cast<void*>(this), false, static_cast<int>(dmg), "EtoC", "dot");
            takeDebuff(static_cast<int>(dmg), buff.sourceId, buff.uniqueId, ELEMENT_PHYSICAL, ctx); 
            printf("[物理持続] %s に %d ダメージ (残り%dターン)\n",//デバック用
                JsonLoader::idToNameJp(id).c_str(), (int)dmg, buff.duration);
            break;
        }
        default : break;
    }
    
}




float Character::getBaseAggro(Path path) const {
    switch(path){
        case PATH_ABUNDANCE: return 4.0f;
        case PATH_DESTRUCTION: return 5.0f;
        case PATH_ERUDITION: return 3.0f;
        case PATH_HARMONY: return 4.0f;
        case PATH_NIHILITY: return 4.0f;
        case PATH_PRESERVATION: return 6.0f;
        case PATH_REMEMBRANCE: return 4.0f;
        case PATH_THEHUNT: return 3.0f;
        default: { printf("[警告] 未知の運命: %d\n", path); return 0.0f; }
    }
}


void Character::equiplightcone(Lightcone* lc, BattleContext& ctx){
    if(lightcone != nullptr){
        printf("[%s]%sを外す", status.name.c_str(), lightcone->name.c_str());
        lightcone = nullptr;
    }
  
    if(lc == nullptr){
        printf("[%s] 光円錐を外した\n", status.name.c_str());
        return;
    }

    lightcone = lc;

    // 基礎ステータスは常に加算
    status = status + lc->baseStatus;
    printf("[%s] 光円錐 %s を装備しました\n",
        status.name.c_str(), lc->name.c_str());
        
    if(lc->path == path){
        lc->onEquip(ctx, id);
    } else {
        printf("[警告] %s の運命と光円錐の運命が一致しないため"
               "追加効果は発動しません\n", status.name.c_str());
    }    
}

void Character::resetEnemyFirstToughness(BattleContext& ctx)
{
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    for(auto& enemy : enemies){
        if(enemy->isFirstToughnessBreak()){
            enemy->resetFirstToughness();
        }
    }
}


// ダメージを受けた時のバフ適用
void Character::applyBuffsByDamageTaken(Character& target, BattleContext& ctx)
{
    std::vector<Character*>& party = ctx.getParty();
    for(auto& buff : buffs)
    {
        //もつれのデバフスタック
        if(buff.type == DEBUFF_ENTANGLEMENT)
        {
            buff.stack++;
            if(buff.stack > DEBUFF_ENTANGLEMENT_MAX_STACK)
                buff.stack = DEBUFF_ENTANGLEMENT_MAX_STACK;
        }
        //百露の必殺技バフ
        if(buff.buffId == BUFFID_BAILU_ULT_BUFF )
        {
            Character* character = ctx.getCharacterById(JsonLoader::nameToId("Bailu"));
            Bailu* bailu = dynamic_cast<Bailu*>(character);
            if(bailu) bailu->onUltHeal(target, buff, ctx);
        }
    }
}

// 死亡時のバフ適用
void Character::applyBuffsByDeath(Character& target, BattleContext& ctx)
{
    std::vector<Character*>& party = ctx.getParty();
    for(auto& member : party)
    {
        //バイルーがいる場合
        if(member->id == JsonLoader::nameToId("Bailu") && target.status.name == member->status.name)
        {
            Bailu* bailu = dynamic_cast<Bailu*>(member);
            if(bailu && bailu->canGift()) bailu->applyGiftForDeath(target, ctx);
        }
        //~~がいる場合
    }
}


void Character::printStatus(){
    printf("=== %s ===\n", status.name.c_str());
    Status_print(&status);
    printf("SP      : %d / %d\n", 0, MAX_SKILL_POINTS);
    printf("Buff    : %zu個\n", buffs.size());
}

void Character::printfBuffs(){
    for(auto& b : buffs){
    printf("=== %s ===", status.name.c_str());
    printf("buff    :%s\n", JsonLoader::BuffDebuffTypeToString(b.type).c_str());
    printf("value   :%.1f\n", b.value);
    }
}


void Character::onFirstInspectEnemyCharacter(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnInspectEnemy(target, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onInspectEnemy(target, *this, ctx, select);
        }
    }
}

void Character::onFirstBasicCharacter(std::vector<Enemy*>& targetEnemies, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnAttack(targetEnemies, ctx, select);
    onOwnBasicAttackStart(targetEnemies, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onAttack(targetEnemies, *this, ctx, select);
            member->onBasicAttackStart(targetEnemies, *this, ctx, select);
        }
    }
}

void Character::onFirstSkillCharacter(std::vector<Enemy*>& targetEnemies, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnSkillStart(targetEnemies, ctx, select);
    onOwnAttack(targetEnemies, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onSkillStart(targetEnemies, *this, ctx, select);
            member->onAttack(targetEnemies, *this, ctx, select);
        }
    }
}

void Character::onFirstSkillBuffCharacter(std::vector<Character*>& targetCharacters, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnSkillToCharacterStart(targetCharacters, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onSkillToCharacterStart(targetCharacters, *this, ctx, select);
        }
    }
}

void Character::onFirstSkillShieldCharacter(std::vector<Character*>& targetCharacters, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnSkillToCharacterStart(targetCharacters, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onSkillToCharacterStart(targetCharacters, *this, ctx, select);     
        }
       
    }
}

void Character::onFirstSkillHealCharacter(std::vector<Character*>& targetCharacters, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnSkillToCharacterStart(targetCharacters, ctx, select);
    onHealStart(targetCharacters, *this, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onSkillToCharacterStart(targetCharacters, *this, ctx, select);
        }
    }
}

void Character::onFirstUltimateCharacter(std::vector<Enemy*>& targetEnemies, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnAttack(targetEnemies, ctx, select);
    onOwnUltimateStart(targetEnemies, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onAttack(targetEnemies, *this, ctx, select);
            member->onUltimateStart(targetEnemies, *this, ctx, select);
        }
    }
}

void Character::onFirstUltimateBuffCharacter(std::vector<Character*>& targetCharacters, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnUltimateToCharacterStart(targetCharacters, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onUltimateToCharacterStart(targetCharacters, *this, ctx, select);
        }
    }
    
}

void Character::onFirstUltimateShieldCharacter(std::vector<Character*>& targetCharacters, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnUltimateToCharacterStart(targetCharacters, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onUltimateToCharacterStart(targetCharacters, *this, ctx, select);
        }
    }
}

void Character::onFirstUltimateHealCharacter(std::vector<Character*>& targetCharacters, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnUltimateToCharacterStart(targetCharacters, ctx, select);
    onHealStart(targetCharacters, *this, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onUltimateToCharacterStart(targetCharacters, *this, ctx, select);
            member->onOutSiderHealStart(*this, targetCharacters, ctx, select);
        }
    }
    
    for(auto& target : targetCharacters)
    {
        if(target != this)
        {
        target->onHealedStart(*this, targetCharacters, ctx, select);
        }
    }
}

void Character::onFirstFollowUpAttackCharacter(std::vector<Enemy*>& targetEnemies, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnAttack(targetEnemies, ctx, select);
    onOwnFollowUpAttack(targetEnemies, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onAttack(targetEnemies, *this, ctx, select);
            member->onFollowUpAttack(targetEnemies, *this, ctx, select);
        }
    }
    
}


void Character::onLastBasicCharacter(std::vector<Enemy*>& targetEnemies, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnAttackEnd(targetEnemies, ctx, select);
    onOwnBasicAttackEnd(targetEnemies, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onAttackEnd(targetEnemies, *this, ctx, select);
            member->onBasicAttackEnd(targetEnemies, *this, ctx, select);
        }
    }
}

void Character::onLastSkillCharacter(std::vector<Enemy*>& targetEnemies, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnSkillEnd(targetEnemies, ctx, select);
    onOwnAttackEnd(targetEnemies, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onSkillEnd(targetEnemies, *this, ctx, select);
            member->onAttackEnd(targetEnemies, *this, ctx, select);
        }   
    }
}

void Character::onLastSkillBuffCharacter(std::vector<Character*>& targetCharacters, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnSkillToCharacterEnd(targetCharacters, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onSkillToCharacterEnd(targetCharacters, *this, ctx, select);
        }
    }
}

void Character::onLastSkillShieldCharacter(std::vector<Character*>& targetCharacters, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnSkillToCharacterEnd(targetCharacters, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onSkillToCharacterEnd(targetCharacters, *this, ctx, select);     
        }
       
    }   
}

void Character::onLastSkillHealCharacter(std::vector<Character*>& targetCharacters, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnSkillToCharacterEnd(targetCharacters, ctx, select);
    onHealEnd(targetCharacters, *this, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onSkillToCharacterEnd(targetCharacters, *this, ctx, select);
            member->onOutSiderHealEnd(*this, targetCharacters, ctx, select);
        }
    }
    
    for(auto& target : targetCharacters)
    {
        if(target != this)
        {
        target->onHealedEnd(*this, targetCharacters, ctx, select);
        }
    }
}

void Character::onLastUltimateCharacter(std::vector<Enemy*>& targetEnemies, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnUltimateEnd(targetEnemies, ctx, select);
    onOwnAttack(targetEnemies, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onAttackEnd(targetEnemies, *this, ctx, select);
            member->onUltimateEnd(targetEnemies, *this, ctx, select);
        }
    }
}

void Character::onLastUltimateBuffCharacter(std::vector<Character*>& targetCharacters, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnUltimateToCharacterEnd(targetCharacters, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onUltimateToCharacterEnd(targetCharacters, *this, ctx, select);
        }
    }
}

void Character::onLastUltimateShieldCharacter(std::vector<Character*>& targetCharacters, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnUltimateToCharacterEnd(targetCharacters, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onOwnUltimateToCharacterEnd(targetCharacters, ctx, select);
        }
    }
}

void Character::onLastUltimateHealCharacter(std::vector<Character*>& targetCharacters, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnUltimateToCharacterEnd(targetCharacters, ctx, select);
    onHealEnd(targetCharacters, *this, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onUltimateToCharacterEnd(targetCharacters, *this, ctx, select);
            member->onOutSiderHealEnd(*this, targetCharacters, ctx, select);
        }
    }
    
    for(auto& target : targetCharacters)
    {
        if(target != this)
        {
            target->onHealedEnd(*this, targetCharacters, ctx, select);
        }
    }
}

void Character::onLastFollowUpAttackCharacter(std::vector<Enemy*>& targetEnemies, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnAttackEnd(targetEnemies, ctx, select);
    onOwnFollowUpAttackEnd(targetEnemies, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onAttackEnd(targetEnemies, *this, ctx, select);
            member->onFollowUpAttackEnd(targetEnemies, *this, ctx, select);
        }
    }
}
