#include <cstdio>
#include <stdexcept>
#include <vector>


#include "Enemy.h"
#include "..\character\characters\nihility\Welt\Welt.h"
#include "..\character\characters\harmony\Tingyun\Tingyun.h"
#include "..\character\characters\preservation\Gepard\Gepard.h"
#include "..\battle\calcs\damageCalcs\DotCalc\DoTCalc.h"
#include "..\loader\JsonLoader.h"
#include "..\battle\BattleLog.h"
#include "..\battle\BattleContext.h"
#include "..\battle\ActionPoints.h"


Enemy::Enemy()
    :id()
    ,enemy_id(0)
    ,name("")
    ,weakCount(0)
    ,toughnessBreak(false)
    ,firstToughnessBreak(false)
    ,isTurnSkip(false)
    ,isNormalEnemy(false)
    ,isEliteEnemy(false)
    ,canBeTakenDamage(true)
    {
        status = Status_init();

    }

    Enemy::~Enemy(){
        //何もしない
    }

    //靭性が破壊されているか
    bool Enemy::isToughnessBreak() const{
        return toughnessBreak;
    }

    bool Enemy::isFirstToughnessBreak() const{
        return firstToughnessBreak;
    }

    //靭性を削る
    void Enemy::reduceToughness(BattleContext& ctx, float amount, Element attackeElem,  CharacterID id){
        //弱点属性かチェック
        bool isWeak = false;
        for(int i = 0; i < weakCount; i++){
            if(weakList[i] == attackeElem){
                isWeak = true;
                break;
            }
        }

        if(isWeak){
            Calc d;
            float abilitymultiplier = 1.0f;//この中にはアビリティの属性値が入る。(指定されているとき)
            float finaltoughness = d.CalcToughnessBreak(amount, 
                0.0f, 0.0f, 0.0f, 0.0f, abilitymultiplier);
            /*靭性削減値 = (基礎靭性削減値 + 加算靭性削減値) * (1 + 靭性削減増加％) 
            * (1 + 弱点撃破効率％ + 靭性被ダメージ増加％) * アビリティ倍率*/
            status.Toughness -= finaltoughness;
            if(status.Toughness < 0.0f) status.Toughness = 0.0f;

            printf("[%s] 靭性 %f 減少 -> %f / %f\n",
                name.c_str(), finaltoughness,
                status.Toughness, status.MaxToughness);

            //靭性が0になったら靭性破壊
            if(status.Toughness <= 0.0f && !toughnessBreak){
                toughnessBreak = true;
                firstToughnessBreak = true;
                printf("[%s] 靭性破壊!\n", name.c_str());
                Character* source = ctx.getCharacterById(id);
                switch(attackeElem)
                {
                case ELEMENT_FIRE: applyBurnDebuff(ctx, *source); break;
                case ELEMENT_ICE: applyFrozenDebuff(ctx, *source); break;
                case ELEMENT_LIGHTNING: applyShockDebuff(ctx, *source); break;
                case ELEMENT_WIND: applyWindShearDebuff(ctx, *source); break;
                case ELEMENT_QUANTUM: applyEntanglementDebuff(ctx, *source); break;
                case ELEMENT_IMAGINARY: applyImprisonmentDebuff(ctx, *source); break;
                default: break;    
                }  
            }
        }
    }

    void Enemy::resetFirstToughness(){
        firstToughnessBreak = false;
        printf("[resetFirstToughness] 初めての弱点撃破をリセット");
    }
 

    void Enemy::resetToughness(){
        status.Toughness = status.MaxToughness;
        toughnessBreak = false;
        printf("[%s] %.1f 靭性回復\n", name.c_str(), status.Toughness);
    }



    //=======ダメージ・回復=======
    void Enemy::takeDamage(int dmg, Character* source,
        std::string type, BattleContext& ctx){
        printf("[finalDmg]受け取り : %d\n", dmg);
        if(dmg <= 0) {dmg = 0; return; }
        
        status.CurrentHp -= dmg;
        onTakeDamage(*source, ctx);
        Status_ClampHp(&status);
        if(status.CurrentHp == 0){
            
            IfKilledEnemy(ctx);

        }

        printf("[%s] %dダメージ -> HP %d / %d\n", 
            name.c_str(), dmg,
            status.CurrentHp, status.MaxHp);

    }

    void Enemy::takeDebuff(int dmg, Element element){
        printf("[finalDmg]受け取り : %d\n", dmg);
        if(dmg < 0) dmg = 0;

        status.CurrentHp -= dmg;
        Status_ClampHp(&status);
        
        printf("[%s] %dダメージ -> HP %d / %d\n", 
            name.c_str(), dmg,
            status.CurrentHp, status.MaxHp);

    } 

    void Enemy::onTakeDamage(Character& source, BattleContext& ctx)
    {
        onTakeDamageAsToCharactersBuff(source, ctx);
        onTakeDamageAsToDebuff(source, ctx);
    }

    void Enemy::onTakeDamageAsToCharactersBuff(Character& source, BattleContext& ctx)
    {
        return;
    }

    void Enemy::onTakeDamageAsToDebuff(Character& source, BattleContext& ctx)
    {
        std::vector<Character*>& party = ctx.getParty();

        // 各キャラクターから与えられたデバフIdに応じた処理を行う
        for(auto& buff : buffs){
            if(buff.buffId == DEBUFFID_WELT_ULT_WEIGHTLESS && buff.ableCount > 0)
            {
                auto it = std::find_if(party.begin(), party.end(), [](Character* character){
                    return character->status.name == "Welt";
                });
                if(it != party.end()){
                    Welt* welt = dynamic_cast<Welt*>(*it);
                    welt->onUltWeightlessDebuff(*this, ctx);
                }
                buff.ableCount--;
            }
            if(buff.type == DEBUFF_ENTANGLEMENT )
            {
                buff.stack++;
                if(buff.stack > DEBUFF_ENTANGLEMENT_MAX_STACK)
                    buff.stack = DEBUFF_ENTANGLEMENT_MAX_STACK;
            }
        }
    }

    

//--------------------------
//DoT処理 敵がうける処理
//-------------------------
void Enemy::tickDebuffs(BattleContext& ctx)
{
    for(auto& buff : buffs)
    {
        if(buff.isDoT)
        {
           tickDoTDebuffs(ctx, buff);
        }
        else if(buff.isImmobile)
        {
            tickImmobileDebuffs(ctx, buff);
        }
    }
}

void Enemy::tickDoTDebuffs(BattleContext& ctx, BuffEntry& buff)
{
    if(buff.isSkill)
    {
        tickSkillDebuffs(ctx, buff);
        buff.duration--;
    }
    else
    {
        switch(buff.type)
        {
            case DEBUFF_BLEED:
                {
                    
                    Character* character = ctx.getCharacterById(buff.sourceId);
                    float dmg = BleedDmg(ctx, buff, character);
                    BattleLog::addDamage
                    (
                        static_cast<void*>(character), 
                        static_cast<void*>(this), 
                        false, 
                        static_cast<int>(dmg), "CtoE", "dot" 
                    );
                    takeDebuff(static_cast<int>(dmg), ELEMENT_PHYSICAL);
                    buff.duration--;
                    if(character->isSamePath)
                    {
                        character->lightcone->onDoTEnd(ctx, this, character->id);
                    }
                    break;
                }
            case DEBUFF_BURN:
                {
                    Character* character = ctx.getCharacterById(buff.sourceId);
                    float dmg = BurnDmg(ctx, buff, character);
                    BattleLog::addDamage
                    (
                        static_cast<void*>(character), 
                        static_cast<void*>(this), 
                        false, 
                        static_cast<int>(dmg), "CtoE", "dot" 
                    );
                    takeDebuff(static_cast<int>(dmg), ELEMENT_FIRE);
                    buff.duration--;
                    if(character->isSamePath)
                    {
                        character->lightcone->onDoTEnd(ctx, this, character->id);
                    }
                    printf("[火傷] %s に %d ダメージ (残り%dターン)\n",//デバック用
                        EnemyLoader::idToNameJp(id).c_str(), (int)dmg, buff.duration);
                    break;
                }
            case DEBUFF_FROZEN:
                {
                    Character* character = ctx.getCharacterById(buff.sourceId);
                    float dmg = FrozenDmg(ctx, buff, character);
                    BattleLog::addDamage
                    (
                        static_cast<void*>(character), 
                        static_cast<void*>(this), 
                        false, 
                        static_cast<int>(dmg), "CtoE", "dot"
                    );

                    takeDebuff(static_cast<int>(dmg), ELEMENT_ICE);
                    buff.duration--;
                    isTurnSkip = true;
                    ActionPoints& ap = ctx.getActionPoints();
                    TurnUnit* tu = ap.getSearchUnit(this);
                    ap.ActionPoint_reset(tu);
                    ap.ActionPoints_plus_percent(tu, 0.50f);
                    if(character->isSamePath)
                    {
                        character->lightcone->onDoTEnd(ctx, this, character->id);
                    }
                    printf("[凍結] %s に %d ダメージ (残り%dターン)\n",//デバック用
                        JsonLoader::idToNameJp(id).c_str(), (int)dmg, buff.duration);
                    break;
                }
            case DEBUFF_SHOCK:
                {     
                    Character* character = ctx.getCharacterById(buff.sourceId);
                    float dmg = ShockDmg(ctx, buff, character);
                    BattleLog::addDamage
                    (
                        static_cast<void*>(character), 
                        static_cast<void*>(this), 
                        false, 
                        static_cast<int>(dmg), "CtoE", "dot"
                    );
                    takeDebuff(static_cast<int>(dmg), ELEMENT_LIGHTNING);
                    buff.duration--;
                    if(character->isSamePath)
                    {
                        character->lightcone->onDoTEnd(ctx, this, character->id);
                    }
                    printf("[感電] %s に %d ダメージ (残り%dターン)\n",//デバック用
                        EnemyLoader::idToNameJp(id).c_str(), (int)dmg, buff.duration);
                    break;
                }
            case DEBUFF_WINDSHEAR:
                {
                    Character* character = ctx.getCharacterById(buff.sourceId);
                    float dmg = WindShearDmg(ctx, buff, character);
                    BattleLog::addDamage
                    (
                        static_cast<void*>(character), 
                        static_cast<void*>(this), 
                        false, 
                        static_cast<int>(dmg), "CtoE", "dot"
                    );
                    takeDebuff(static_cast<int>(dmg), ELEMENT_WIND);  
                    buff.duration--;
                    if(character->isSamePath)
                    {
                        character->lightcone->onDoTEnd(ctx, this, character->id);
                    }
                    printf("[風化] %s に %d ダメージ (残り%dターン)\n",//デバック用
                        EnemyLoader::idToNameJp(id).c_str(), (int)dmg, buff.duration);
                    break;
                }
            case DEBUFF_ENTANGLEMENT:
                {
                    Character* character = ctx.getCharacterById(buff.sourceId);
                    float dmg = EntanglementDmg(ctx, buff, character);
                    BattleLog::addDamage
                    (
                        static_cast<void*>(character), 
                        static_cast<void*>(this), 
                        false, 
                        static_cast<int>(dmg), "CtoE", "dot"
                    );
                    takeDebuff(static_cast<int>(dmg), ELEMENT_QUANTUM);  
                    buff.duration--;
                    if(character->isSamePath)
                    {
                        character->lightcone->onDoTEnd(ctx, this, character->id);
                    }
                    printf("[束縛] %s に %d ダメージ (残り%dターン)\n",//デバック用
                        EnemyLoader::idToNameJp(id).c_str(), (int)dmg, buff.duration);
                    break;
                }
                default: break;
        }
    }
}

void Enemy::tickImmobileDebuffs(BattleContext& ctx, BuffEntry& buff)
{
    switch(buff.type)
    {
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


float Enemy::BleedDmg(BattleContext& ctx, BuffEntry& buff, Character* character)
{                
    if(character->isSamePath)
    {
    character->lightcone->onDoT(ctx, this, character->id);
    }
    return DoTCalc::CalcBleedDmg(&character->status, &status, isEliteEnemy);
} 

float Enemy::BurnDmg(BattleContext& ctx, BuffEntry& buff, Character* character)
{
    if(character->isSamePath)
    {
        character->lightcone->onDoT(ctx, this, character->id);
    }
    return DoTCalc::CalcBurnDmg(&character->status, &status);
}

float Enemy::FrozenDmg(BattleContext& ctx, BuffEntry& buff, Character* character)
{
    if(character->isSamePath)
    {
        character->lightcone->onDoT(ctx, this, character->id);
    }
    return DoTCalc::CalcFrozenDmg(&character->status, &status);
}

float Enemy::ShockDmg(BattleContext& ctx, BuffEntry& buff, Character* character)
{
    if(character->isSamePath)
    {
        character->lightcone->onDoT(ctx, this, character->id);
    }
    return DoTCalc::CalcShockDmg(&character->status, &status);
}

float Enemy::WindShearDmg(BattleContext& ctx, BuffEntry& buff, Character* character)
{
    if(character->isSamePath)
    {
        character->lightcone->onDoT(ctx, this, character->id);
    }
    return DoTCalc::CalcWindshearDmg(&character->status, &status, buff.stack, isEliteEnemy);
}

float Enemy::EntanglementDmg(BattleContext& ctx, BuffEntry& buff, Character* character)
{
    if(character->isSamePath)
    {
        character->lightcone->onDoT(ctx, this, character->id);
    }
    return DoTCalc::CalcEntanglementDmg(&character->status, &status, buff.stack);
}

float Enemy::DoTDmg(BattleContext& ctx, BuffEntry& buff, Character* character)
{
    switch(buff.type)
    {
        case DEBUFF_BLEED:
            return BleedDmg(ctx, buff, character);
        case DEBUFF_BURN:
            return BurnDmg(ctx, buff, character);
        case DEBUFF_FROZEN:
            return FrozenDmg(ctx, buff, character);
        case DEBUFF_SHOCK:
            return ShockDmg(ctx, buff, character);
        case DEBUFF_WINDSHEAR:
            return WindShearDmg(ctx, buff, character);
        case DEBUFF_ENTANGLEMENT:
            return EntanglementDmg(ctx, buff, character);
        default:
            return 0.0f;
    }
}



//出血のデバフ適用
void Enemy::applyBleedDebuff(BattleContext& ctx, Character& source) 
{
    BuffEntry bleedDebuff;
    bleedDebuff.sourceId = source.id; // アタッカーのIDを設定
    bleedDebuff.uniqueId = -1;
    bleedDebuff.either = DEBUFF;
    bleedDebuff.buffId = BUFFID_MAX;
    bleedDebuff.type = DEBUFF_BLEED; // 出血デバフのタイプを設定
    bleedDebuff.isOwnBuff = false;
    bleedDebuff.isChar = true;
    bleedDebuff.isSkill = true;
    bleedDebuff.isDoT = true;
    bleedDebuff.isImmobile = false;
    bleedDebuff.value = 0.0f;
    bleedDebuff.duration = 2; // 出血のターン数を設定
    bleedDebuff.durationType = DURATION_TYPE_SUSTAIN;
    addBuff(bleedDebuff);
}

//燃焼のデバフ適用
void Enemy::applyBurnDebuff(BattleContext& ctx, Character& source)
{
    BuffEntry burnDebuff;
    burnDebuff.sourceId = source.id; // アタッカーのIDを設定
    burnDebuff.uniqueId = -1;
    burnDebuff.either = DEBUFF;
    burnDebuff.buffId = BUFFID_MAX;
    burnDebuff.type = DEBUFF_BURN; // 燃焼デバフのタイプを設定
    burnDebuff.isOwnBuff = false;
    burnDebuff.isChar = true;
    burnDebuff.isSkill = true;
    burnDebuff.isDoT = true;
    burnDebuff.isImmobile = false;
    burnDebuff.value = 0.0f;
    burnDebuff.duration = 2; // 燃焼のターン数を設定
    burnDebuff.durationType = DURATION_TYPE_SUSTAIN;
    addBuff(burnDebuff);
}

//凍結のデバフ適用
void Enemy::applyFrozenDebuff(BattleContext& ctx, Character& source)
{
    // 凍結デバフの適用処理をここに実装
    BuffEntry freezeDebuff;
    freezeDebuff.sourceId = source.id; // アタッカーのIDを設定
    freezeDebuff.uniqueId = -1;
    freezeDebuff.either = DEBUFF;
    freezeDebuff.buffId = BUFFID_MAX;
    freezeDebuff.type = DEBUFF_FROZEN; // 凍結デバフのタイプを設定
    freezeDebuff.isOwnBuff = false;
    freezeDebuff.isChar = true;
    freezeDebuff.isSkill = true;
    freezeDebuff.isDoT = true;
    freezeDebuff.isImmobile = true;
    freezeDebuff.value = 0.0f;
    freezeDebuff.duration = 1; // 凍結のターン数を設定
    freezeDebuff.durationType = DURATION_TYPE_SUSTAIN;
    addBuff(freezeDebuff);
}

//感電のデバフ適用
void Enemy::applyShockDebuff(BattleContext& ctx, Character& source)
{
    BuffEntry shockDebuff;
    shockDebuff.sourceId = source.id; // アタッカーのIDを設定
    shockDebuff.uniqueId = -1;
    shockDebuff.either = DEBUFF;
    shockDebuff.buffId = BUFFID_MAX;
    shockDebuff.type = DEBUFF_SHOCK; // 感電デバフのタイプを設定
    shockDebuff.isOwnBuff = false;
    shockDebuff.isChar = true;
    shockDebuff.isSkill = true;
    shockDebuff.isDoT = true;
    shockDebuff.isImmobile = false;
    shockDebuff.value = 0.0f;
    shockDebuff.duration = 2; // 感電のターン数を設定
    shockDebuff.durationType = DURATION_TYPE_SUSTAIN;
    addBuff(shockDebuff);
}

//風化のデバフ適用
void Enemy::applyWindShearDebuff(BattleContext& ctx, Character& source)
{
    BuffEntry windshearDebuff;
    windshearDebuff.sourceId = source.id; 
    windshearDebuff.uniqueId = -1;
    windshearDebuff.either = DEBUFF;
    windshearDebuff.buffId = BUFFID_MAX;
    windshearDebuff.type = DEBUFF_WINDSHEAR; 
    windshearDebuff.isOwnBuff = false;
    windshearDebuff.isChar = true;
    windshearDebuff.isSkill = true;
    windshearDebuff.isDoT = true;
    windshearDebuff.isImmobile = false;
    windshearDebuff.value = 0.0f;
    windshearDebuff.duration = 2; 
    windshearDebuff.stack = (isEliteEnemy ? 3 : 1);
    windshearDebuff.durationType = DURATION_TYPE_SUSTAIN;
    addBuff(windshearDebuff);
}

//もつれのデバフ適用
void Enemy::applyEntanglementDebuff(BattleContext& ctx, Character& source)
{
    BuffEntry entangleDebuff;
    entangleDebuff.sourceId = source.id; // アタッカーのIDを設定
    entangleDebuff.uniqueId = -1;
    entangleDebuff.either = DEBUFF;
    entangleDebuff.buffId = BUFFID_MAX;
    entangleDebuff.type = DEBUFF_ENTANGLEMENT; 
    entangleDebuff.isOwnBuff = false;
    entangleDebuff.isChar = true;
    entangleDebuff.isSkill = true;
    entangleDebuff.isDoT = true;
    entangleDebuff.isImmobile = false;
    entangleDebuff.value = 0.0f;
    entangleDebuff.duration = 1; 
    entangleDebuff.stack = 1;
    entangleDebuff.durationType = DURATION_TYPE_SUSTAIN;
    addBuff(entangleDebuff);
    
}

//もつれの行動ポイントデバフ適用
void Enemy::applyEntanglementActionPointDebuff(BattleContext& ctx, Character& source)
{
    ActionPoints& ap = ctx.getActionPoints();
    ap.ActionPoints_minus_percent(ap.getSearchUnit(this), 0.20f * (1.0f + source.status.BreakEff));
}

void Enemy::applyImprisonmentDebuff(BattleContext& ctx, Character& source){
    BuffEntry imprisonDebuff;
    imprisonDebuff.sourceId = source.id; // アタッカーのIDを設定
    imprisonDebuff.uniqueId = -1;
    imprisonDebuff.either = DEBUFF;
    imprisonDebuff.buffId = DEBUFFID_IMPRISMONMENT;
    imprisonDebuff.type = DEBUFF_SPD_DOWN; 
    imprisonDebuff.isOwnBuff = false;
    imprisonDebuff.isChar = true;
    imprisonDebuff.isSkill = true;
    imprisonDebuff.isDoT = false;
    imprisonDebuff.isImmobile = true;
    imprisonDebuff.value = 0.10f;
    imprisonDebuff.duration = 1; 
    imprisonDebuff.durationType = DURATION_TYPE_SUSTAIN;
    addBuff(imprisonDebuff);
    applyImprisonmentActionPointDebuff(ctx, source);
}


void Enemy::applyImprisonmentActionPointDebuff(BattleContext& ctx, Character& source)
{
    ActionPoints& ap = ctx.getActionPoints();
    ap.ActionPoints_minus_percent(ap.getSearchUnit(this), 0.30f * (1.0f + source.status.BreakEff));
}

int Enemy::countDebuffs(BattleContext& ctx) const {
    int count = 0;
    for(const auto& buff : buffs){
        if(buff.either == DEBUFF){
            count++;
        }
    }
    return count;
}



bool Enemy::isFrozen() const {
    for(const auto& buff : buffs){
        if(buff.type == DEBUFF_FROZEN) return true;
    }
    return false;
}

bool Enemy::isImprisoned() const {
    for(const auto& buff : buffs){
        if(buff.type == DEBUFF_IMPRISMONMENT) return true;
    }
    return false;
}

bool Enemy::isBuffActive(BuffId buffid) const {
    for(const auto& buff : buffs){
        if(buff.buffId == buffid){
            return true;
        }
    }
    return false;
}

bool Enemy::isDebuffActive(BuffType debuff) const {
    for(const auto& buff : buffs){
        if(buff.type == debuff){
            return true;
        }
    }
    return false;
}

bool Enemy::hasBuffStack(BuffId buffid) const {
    for(const auto& buff : buffs){
        if(buff.buffId == buffid && buff.stack > 0){
            return true;
        }
    }
    return false;
}

bool Enemy::searchBuffToCharacter(BuffId buffid, const Enemy& enemy) const
{
    bool isHave = false;
    for(auto& buff : enemy.buffs)
    {
        if(buff.buffId == buffid)
        {
            isHave = true;
            return isHave;
        }
    }
    return isHave;
}

BuffEntry& Enemy::getBuff(BuffId buffid) {
    for(auto& buff : buffs){
        if(buff.buffId == buffid){
            return buff;
        }
    }
    throw std::runtime_error("Buff not found");
}

BuffEntry* Enemy::searchBuff(BuffId buffid, Enemy* target){
    if(target == nullptr) return nullptr;
    for(auto& buff : target->buffs){
        if(buff.buffId == buffid){
            return &buff;
        }
    }
    return nullptr;
}


void Enemy::tickSkillDebuffs(BattleContext& ctx, BuffEntry& buff){
    
    switch(buff.buffId){

        case DEBUFFID_HIMEKO_ADDITIONAL1:
        {
            Character* character = ctx.getCharacterById(buff.sourceId);
            float dmg = SkillDoTDmg(ctx, buff, character);
            BattleLog::addDamage(
                static_cast<void*>(character), 
                static_cast<void*>(this), 
                false, 
                static_cast<int>(dmg), "CtoE", "dot"
            );
            takeDebuff(static_cast<int>(dmg), ELEMENT_FIRE);
            printf("[スキル持続] %s に %d ダメージ (残り%dターン)\n",//デバック用
               name.c_str(), static_cast<int>(dmg), buff.duration);
            break;
        }
        case DEBUFFID_GEPARD_SKILL_FROZEN:
        {
            Character* character = ctx.getCharacterById(buff.sourceId);
            float dmg = SkillDoTDmg(ctx, buff, character);

            BattleLog::addDamage(
                static_cast<void*>(character), 
                static_cast<void*>(this), 
                false, 
                static_cast<int>(dmg), "CtoE", "dot"
            );
            takeDebuff(static_cast<int>(dmg), ELEMENT_ICE);
            printf("[スキル持続] %s に %d ダメージ (残り%dターン)\n",//デバック用
               name.c_str(), static_cast<int>(dmg), buff.duration);
            break;
        }
        case DEBUFFID_YANQING_GIFT_FROZEN:
        {
            // 彦卿の天賦による凍結付加ダメージ処理
            Character* character = ctx.getCharacterById(buff.sourceId);
            float dmg = SkillDoTDmg(ctx, buff, character);
            BattleLog::addDamage(
                static_cast<void*>(character), 
                static_cast<void*>(this), 
                false, 
                static_cast<int>(dmg), "CtoE", "dot"
            );
            takeDebuff(static_cast<int>(dmg), ELEMENT_ICE);
            printf("[スキル持続] %s に %d ダメージ (残り%dターン)\n",//デバック用
               name.c_str(), static_cast<int>(dmg), buff.duration);
            break;
        }
        case BUFFID_TREND_OF_THE_UNIVERSAL_MARKET_BURN:
        {
            // 光円錐の持続ダメージ処理
            Character* character = ctx.getCharacterById(buff.sourceId);
            float dmg = SkillDoTDmg(ctx, buff, character);
            BattleLog::addDamage(
                static_cast<void*>(character), 
                static_cast<void*>(this), 
                false, 
                static_cast<int>(dmg), "CtoE", "dot"
            );
            takeDebuff(static_cast<int>(dmg), ELEMENT_FIRE);
            printf("[スキル持続] %s に %d ダメージ (残り%dターン)\n",//デバック用
               name.c_str(), static_cast<int>(dmg), buff.duration);
            break;
        }
        default: break;
    }
}

float Enemy::SkillDoTDmg(BattleContext& ctx, BuffEntry& buff, Character* character) {
    float dmg = 0.0f;
    switch(buff.buffId) {
        case DEBUFFID_HIMEKO_ADDITIONAL1:
            dmg = DoTCalc::HimekoSkillBurnDmg(&character->status, &status, buff.value);
            break;
        case DEBUFFID_GEPARD_SKILL_FROZEN:
        {
            bool isCrit = character->isCritical();
            Gepard* gepard = dynamic_cast<Gepard*>(character);
            dmg = gepard->mDamageCalc.Damage(character, this, Additional1, -1, isCrit, 0.0f, 0.0f, ctx);
            break;
        }
        case DEBUFFID_YANQING_GIFT_FROZEN:
            dmg = DoTCalc::YanqingGiftFrozenDmg(&character->status, this, buff.value);
            break;
        case DEBUFFID_KAFKA_ULT_SHOCK:
            dmg = DoTCalc::KafkaUltShockDoTDmg(&character->status, &status, buff.value);
            break;
        case BUFFID_TREND_OF_THE_UNIVERSAL_MARKET_BURN:
            dmg = DoTCalc::TrendOfTheUniversalMarketBurnDmg(&character->status, &status, buff.value);
            break;
        default:
            break;
    }
    return dmg;
}

//あるキャラが誰かに攻撃をしたときにバフを確認する。
void Enemy::onAttack(Character& target, BattleContext& ctx, int select) {
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    
    for(auto & buff : buffs){
        switch(buff.buffId){
            case BUFFID_SILVERMANECANNONEER_SUPPORT:
            {
                for(auto & e : enemies){
                    if(buff.sourceId == e->id && buff.uniqueId == e->enemy_id){
                        e->followUp(target, ctx, select);
                    }
                }
                break;
            }
            default : break;

        }
    }
}

void Enemy::onTurnStartToResetStack(BattleContext& ctx)
{
    for(auto & buff : buffs){
        if(buff.buffId == DEBUFFID_WELT_ULT_WEIGHTLESS){
            buff.ableCount = 8;
        }
    }
}

void Enemy::onTurnStartToCheckBuffs(BattleContext& ctx)
{
    std::vector<Character*>& party = ctx.getParty();

    for(auto & buff : buffs)
    {
        // ここにバフのチェック処理を追加
        if(buff.buffId != DEBUFFID_WELT_ULT_WEIGHTLESS && 
            ctx.getCharacterById(JsonLoader::nameToId("Welt")))
        {
            removeBuffByBuffId(DEBUFFID_WELT_GIFT_WEIGHTLESS_SPD_DOWN);
            removeBuffByBuffId(DEBUFFID_WELT_GIFT_WEIGHTLESS_DEF_DOWN);
        }
    }
}


    //=============デバック==================
    void Enemy::printStatus() const{
        printf("===敵=== %s\n", name.c_str());
        Status_print(&status);
        printf("靭性    : %f / %f\n", status.Toughness, status.MaxToughness);
    
        printf("弱点    ：");
        for(int i = 0; i < weakCount; i++){
            printf("%s ", JsonLoader::elementToString(weakList[i]).c_str());
        }
        printf("\n");
    } ;
