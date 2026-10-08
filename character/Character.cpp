#include <cstdio>
#include <algorithm>


#include "Character.h"
#include "characters\nihility\Welt\Welt.h"
#include "characters\harmony\Tingyun\Tingyun.h"
#include "characters\abundance\Bailu\Bailu.h"
#include "..\battle\BattleLog.h"
#include "..\common\DoTCalc.h"
#include "..\loader\JsonLoader.h"
#include "..\battle\BattleContext.h"
#include "..\battle\ActionPoints.h"




Character::Character()
    :id(CHARACTER_ID_UNKNOWN)
    ,element(ELEMENT_PHYSICAL)
    ,path(PATH_THEHUNT)
    ,isSamePath(false)
    ,isTurnSkip(false)
    ,lightCone(nullptr) 
    ,notUseTurn(false)
    ,oneMore(false)
    ,isAdditionalTurn(false)
    ,isCritOnAttack(false)
    ,remainingExtraTurn(0)
    {
        status = Status_init();
    }
Character::~Character(){

};



void Character::heal(int amount){
    if(amount < 0) amount = 0;

    status.CurrentHp += amount;
    Status_ClampHp(&status);

    printf("[%s] %d回復 -> %d/%d\n",
    status.name.c_str(), amount,
    status.CurrentHp, status.MaxHp);
}

void Character::gainEP(float amount){
    status.CurrentEP += amount;
    Status_ClampEP(&status);
}

bool Character::canUseUltimate()const{
    return status.CurrentEP >= status.AbleEP;
}

void Character::consumeEP(){
    status.CurrentEP -= status.AbleEP;
    if(status.CurrentEP < 0){
        printf("ERROR: Because of the minus CurrentEP\n");
    }
}

bool Character::isAlive(){
    return Status_isAlive(&status);
}

bool Character::isCritical(){

    // 乱数の初期化と会心判定
    float roll = RandomGen::getRandomFloat();
    bool isCrit = false;

    if(roll < status.CritRate)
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

    if(status.Shield > 0)
    {
        status.Shield -= dmg;
        if(status.Shield < 0)
        {
            int dmgToHp = std::abs(status.Shield);
            status.Shield = 0;
            status.CurrentHp -= dmgToHp;
        }
    }
    else
    {
        status.CurrentHp -= dmg;
    }

    lightCone->onHitLightCone(ctx, ctx.getEnemyById(id, enemy_id));
    
    applyBuffsByDamageTaken(*this, ctx);
    Status_ClampHp(&status);
    if(!isAlive())
    {
        onDead(ctx);
        lightCone->onDeathLightCone(ctx, ctx.getEnemyById(id, enemy_id));
        applyBuffsByDeath(*this, ctx);
    }

    printf("[%s] %dダメージ -> %d/%d\n",
    status.name.c_str(), dmg, 
    status.CurrentHp, status.MaxHp);
}

void Character::takeDebuff(int dmg, Element element){
    printf("[finalDmg]受け取り : %d\n", dmg);
    if(dmg < 0) dmg = 0;

    status.CurrentHp -= dmg;
    Status_ClampHp(&status);
    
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


//isGameのtrueはあまり使わない
void Character::Status_Atk_calc(bool isGame){
    if(isGame){
    //status.AddedAtkGame = (status.Atk * status.AtkBoost);
    status.AddedAtk = (status.Atk * status.AtkBoost) + status.AtkValue;//ゲーム中の攻撃力増加分
    status.RealAtk  = status.Atk + status.AddedAtk;//ゲーム中の攻撃力合計
    }else{
    status.AddedAtkNotGame = status.AtkValue + (status.Atk * status.AtkBoost);//ゲーム中の攻撃力増加分
    status.RealAtk  = status.Atk + status.AddedAtkNotGame;//ゲーム中の攻撃力合計
    }
}


//
void Character::Status_Hp_calc(bool isGame) {
    if(isGame){
    status.AddedHp = (status.Hp * status.HpBoost) + status.HpValue; // HP増加分
    status.MaxHp = status.Hp + status.AddedHp;    // 最大HPに加算
    status.MaxShield = status.MaxHp;
    Status_ClampHp(&status);
    }else{
    status.AddedHpNotGame = (status.Hp * status.HpBoost) + status.HpValue; // HP増加分
    status.MaxHp = status.Hp + status.AddedHpNotGame;    // 最大HPに加算
    status.CurrentHp =  status.MaxHp;     // 現在HPに加算
    status.MaxShield = status.MaxHp;
    }
}

void Character::Status_Def_calc(bool isGame) {
    if (isGame) {
        status.AddedDef = (status.Def * status.DefBoost) + status.DefValue; // ゲーム中の防御力増加分
        status.RealDef = status.Def + status.AddedDef;                  // ゲーム中の防御力合計
    } else {
        status.AddedDefNotGame = status.DefValue + (status.Def * status.DefBoost);    // ゲーム外での防御力増加分
        status.RealDef = status.Def + status.AddedDefNotGame;          // ゲーム外での防御力合計
    }
}

void Character::Status_Spd_calc(bool isGame) {
    if (isGame) {
        status.AddedSpd = (status.Spd * status.SpdBoost) + status.SpdValue; // ゲーム中の速度増加分
        status.RealSpd = status.Spd + status.AddedSpd;                  // ゲーム中の速度合計
    } else {
        status.AddedSpdNotGame = status.SpdValue + (status.Spd * status.SpdBoost);    // ゲーム外での速度増加分
        status.RealSpd = status.Spd + status.AddedSpdNotGame;          // ゲーム外での速度合計
    }
}

//------------------------------------
//ステータスバフ・デバフ処理
//-----------------------------------

void Character::addBuff(BuffEntry buff){
    buffs.push_back(buff);
    applyBuffEffect(buff);
}



void Character::tickBuffs(BattleContext& ctx){
    for(auto& buff : buffs){
        // まず全バフの効果を status から取り除く
        removeBuffEffect(buff);
        // durationを減らして期限切れを削除
        if(buff.isOwnBuff)  { buff.isOwnBuff = false; continue; }
        if(buff.durationType == DURATION_TYPE_TURN && buff.isDoT == false ) buff.duration--;
        
    }

    buffs.erase(
        std::remove_if(buffs.begin(), buffs.end(),
            [](const BuffEntry& b){ return b.durationType == DURATION_TYPE_TURN && b.duration <= 0 && b.isDoT == false; }),
        buffs.end()
    );

    // 残ったバフの効果を再適用
    for(auto& buff : buffs){
        applyBuffEffect(buff);
    }

}

void Character::tickBuffsOwnTurn(){
     for(auto& buff : buffs){
        removeBuffEffect(buff);
    }

    // OWN_TURN タイプを全部削除
    buffs.erase(
        std::remove_if(buffs.begin(), buffs.end(),
            [](const BuffEntry& b){
                return b.durationType == DURATION_TYPE_OWN_TURN;
            }),
        buffs.end()
    );

    for(auto& buff : buffs){
        applyBuffEffect(buff);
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


// バフ効果をstatusに適用
void Character::applyBuffEffect(const BuffEntry& buff){
    switch(buff.type){
     //======基礎ステータス======
        //割合
        case BUFF_HP_UP: status.HpBoost += buff.value; break;
        case BUFF_ATK_UP: status.AtkBoost += buff.value; break;
        case BUFF_DEF_UP: status.DefBoost += buff.value; break;
        case BUFF_SPD_UP: status.SpdBoost += buff.value; break;
        case DEBUFF_HP_DOWN: status.HpBoost -= buff.value; break;
        case DEBUFF_ATK_DOWN: status.AtkBoost -= buff.value; break;
        case DEBUFF_DEF_DOWN: status.DefBoost -= buff.value; break;
        case DEBUFF_SPD_DOWN: status.SpdBoost -= buff.value; break;
        //実数値(valueがfloatのためstatic_castでintに変換)
        case BUFF_HP_VALUE_UP: status.HpValue += static_cast<int>(buff.value); break;
        case BUFF_ATK_VALUE_UP: status.AtkValue+= static_cast<int>(buff.value); break;
        case BUFF_DEF_VALUE_UP: status.DefValue += static_cast<int>(buff.value); break;
        case BUFF_SPD_VALUE_UP: status.SpdValue += static_cast<int>(buff.value); break;
        case DEBUFF_HP_VALUE_DOWN: status.HpValue -= static_cast<int>(buff.value); break;
        case DEBUFF_ATK_VALUE_DOWN: status.AtkValue -= static_cast<int>(buff.value); break;
        case DEBUFF_DEF_VALUE_DOWN: status.DefValue -= static_cast<int>(buff.value); break;
        case DEBUFF_SPD_VALUE_DOWN: status.SpdValue -= static_cast<int>(buff.value); break;

        //=======会心============
        case BUFF_CRIT_RATE_UP: status.CritRate += buff.value; break;
        case BUFF_CRIT_DMG_UP: status.CritDmg += buff.value; break;
        case DEBUFF_CRIT_RATE_DOWN: status.CritRate -= buff.value; break;
        case DEBUFF_CRIT_DMG_DOWN: status.CritDmg -= buff.value; break;

        //======効果命中・抵抗======
        case BUFF_EFFECT_HIT_UP: status.EffectHit += buff.value; break;
        case BUFF_EFFECT_RES_UP: status.EffectRes += buff.value; break;
        case DEBUFF_EFFECT_HIT_DOWN: status.EffectHit -= buff.value; break;
        case DEBUFF_EFFECT_RES_DOWN: status.EffectRes -= buff.value; break;

        //=====治癒量=====
        case BUFF_HEALING_RATE_UP: status.HealingBoost += buff.value; break;
        case DEBUFF_HEALING_RATE_DOWN: status.HealingBoost -= buff.value; break;

        //=====EP回復効率=====
        case BUFF_ENERGY_REGENE_UP: status.EnergyRegene += buff.value; break;
        case DEBUFF_ENERGY_REGENE_DOWN: status.EnergyRegene -= buff.value; break;

        //=====シールド強化=====
        case BUFF_SHIELD_BOOST_UP: status.shieldBoost += buff.value; break;
        case DEBUFF_SHIELD_BOOST_DOWN: status.shieldBoost -= buff.value; break;

        //=====撃破特効=====
        case BUFF_BREAK_EFFECT_UP: status.BreakEff += buff.value; break;
        case DEBUFF_BREAK_EFFECT_DOWN: status.BreakEff -= buff.value; break;

        //=====属性与ダメージ=====
        case BUFF_PHYSICAL_DMG_UP: status.Physical_DMG_Boost += buff.value; break;
        case BUFF_FIRE_DMG_UP: status.Fire_DMG_Boost += buff.value; break;
        case BUFF_ICE_DMG_UP: status.Ice_DMG_Boost += buff.value; break;
        case BUFF_LIGHTNING_DMG_UP: status.Lightning_DMG_Boost += buff.value; break;
        case BUFF_WIND_DMG_UP: status.Wind_DMG_Boost += buff.value; break;
        case BUFF_QUANTUM_DMG_UP: status.Quantum_DMG_Boost += buff.value; break;
        case BUFF_IMAGINARY_DMG_UP: status.Imaginary_DMG_Boost += buff.value; break;
        case BUFF_ALL_ELEMENT_DMG_UP:
            status.Physical_DMG_Boost += buff.value;
            status.Fire_DMG_Boost += buff.value;
            status.Ice_DMG_Boost += buff.value;
            status.Lightning_DMG_Boost += buff.value;
            status.Wind_DMG_Boost += buff.value;
            status.Quantum_DMG_Boost += buff.value;
            status.Imaginary_DMG_Boost += buff.value;
            break;  
        case DEBUFF_PHYSICAL_DMG_DOWN: status.Physical_DMG_Boost -= buff.value; break;
        case DEBUFF_FIRE_DMG_DOWN: status.Fire_DMG_Boost -= buff.value; break;
        case DEBUFF_ICE_DMG_DOWN: status.Ice_DMG_Boost -= buff.value; break;
        case DEBUFF_LIGHTNING_DMG_DOWN: status.Lightning_DMG_Boost -= buff.value; break;
        case DEBUFF_WIND_DMG_DOWN: status.Wind_DMG_Boost -= buff.value; break;
        case DEBUFF_QUANTUM_DMG_DOWN: status.Quantum_DMG_Boost -= buff.value; break;
        case DEBUFF_IMAGINARY_DMG_DOWN: status.Imaginary_DMG_Boost -= buff.value; break;
        case DEBUFF_ALL_ELEMENT_DMG_DOWN:
            status.Physical_DMG_Boost -= buff.value;
            status.Fire_DMG_Boost -= buff.value;
            status.Ice_DMG_Boost -= buff.value;
            status.Lightning_DMG_Boost -= buff.value;
            status.Wind_DMG_Boost -= buff.value;
            status.Quantum_DMG_Boost -= buff.value;
            status.Imaginary_DMG_Boost -= buff.value;
            break;
        //=====その他の与ダメージ=====
        case BUFF_BASIC_DMG_UP: status.Basic_DMG_Boost += buff.value; break;
        case BUFF_SKILL_DMG_UP: status.Skill_DMG_Boost += buff.value; break;
        case BUFF_ULT_DMG_UP: status.Ult_DMG_Boost += buff.value; break;
        case BUFF_FOLLOW_DMG_UP: status.Follow_DMG_Boost += buff.value; break;
        case BUFF_DOT_DMG_UP: status.Dot_DMG_Boost += buff.value; break;
        case BUFF_ADDITIONAL_DMG_UP: status.Additional_DMG_Boost += buff.value; break;
        case BUFF_ALL_DMG_UP:
            status.Basic_DMG_Boost += buff.value;
            status.Skill_DMG_Boost += buff.value;
            status.Ult_DMG_Boost += buff.value; 
            status.Follow_DMG_Boost += buff.value;
            status.Dot_DMG_Boost += buff.value;
            status.Additional_DMG_Boost += buff.value;
            break;
        case DEBUFF_BASIC_DMG_DOWN: status.Basic_DMG_Boost -= buff.value; break;
        case DEBUFF_SKILL_DMG_DOWN: status.Skill_DMG_Boost -= buff.value; break;
        case DEBUFF_ULT_DMG_DOWN: status.Ult_DMG_Boost -= buff.value; break;
        case DEBUFF_FOLLOW_DMG_DOWN: status.Follow_DMG_Boost -= buff.value; break;
        case DEBUFF_DOT_DMG_DOWN: status.Dot_DMG_Boost -= buff.value; break;
        case DEBUFF_ADDITIONAL_DMG_DOWN: status.Additional_DMG_Boost -= buff.value; break;
        case DEBUFF_ALL_DMG_DOWN:
            status.Basic_DMG_Boost -= buff.value;
            status.Skill_DMG_Boost -= buff.value;
            status.Ult_DMG_Boost -= buff.value; 
            status.Follow_DMG_Boost -= buff.value;
            status.Dot_DMG_Boost -= buff.value;
            status.Additional_DMG_Boost -= buff.value;
            break;

        //=====防御関連=====
        case BUFF_DEF_IGNORE_UP: status.def_Ignore += buff.value; break;

        //=====属性耐性貫通=====
        case BUFF_PHYSICAL_RES: status.Physical_RES += buff.value; break;
        case BUFF_FIRE_RES: status.Fire_RES += buff.value; break;
        case BUFF_ICE_RES: status.Ice_RES += buff.value; break;
        case BUFF_LIGHTNING_RES: status.Lightning_RES += buff.value; break;
        case BUFF_WIND_RES: status.Wind_RES += buff.value; break;
        case BUFF_QUANTUM_RES: status.Quantum_RES += buff.value; break;
        case BUFF_IMAGINARY_RES: status.Imaginary_RES += buff.value; break;
        case DEBUFF_PHYSICAL_RES_DOWN: status.Physical_RES -= buff.value; break;
        case DEBUFF_FIRE_RES_DOWN: status.Fire_RES -= buff.value; break;
        case DEBUFF_ICE_RES_DOWN: status.Ice_RES -= buff.value; break;
        case DEBUFF_LIGHTNING_RES_DOWN: status.Lightning_RES -= buff.value; break;
        case DEBUFF_WIND_RES_DOWN: status.Wind_RES -= buff.value; break;
        case DEBUFF_QUANTUM_RES_DOWN: status.Quantum_RES -= buff.value; break;
        case DEBUFF_IMAGINARY_RES_DOWN: status.Imaginary_RES -= buff.value; break;

        //=====属性耐性=====
        case BUFF_PHYSICAL_RES_PEN_UP: status.Physical_RES_PEN += buff.value; break;
        case BUFF_FIRE_RES_PEN_UP: status.Fire_RES_PEN += buff.value; break;
        case BUFF_ICE_RES_PEN_UP: status.Ice_RES_PEN += buff.value; break;
        case BUFF_LIGHTNING_RES_PEN_UP: status.Lightning_RES_PEN += buff.value; break;
        case BUFF_WIND_RES_PEN_UP: status.Wind_RES_PEN += buff.value; break;
        case BUFF_QUANTUM_RES_PEN_UP: status.Quantum_RES_PEN += buff.value; break;
        case BUFF_IMAGINARY_RES_PEN_UP: status.Imaginary_RES_PEN += buff.value; break;
        case DEBUFF_PHYSICAL_RES_PEN_DOWN: status.Physical_RES_PEN -= buff.value; break;
        case DEBUFF_FIRE_RES_PEN_DOWN: status.Fire_RES_PEN -= buff.value; break;
        case DEBUFF_ICE_RES_PEN_DOWN: status.Ice_RES_PEN -= buff.value; break;
        case DEBUFF_LIGHTNING_RES_PEN_DOWN: status.Lightning_RES_PEN -= buff.value; break;
        case DEBUFF_WIND_RES_PEN_DOWN: status.Wind_RES_PEN -= buff.value; break;
        case DEBUFF_QUANTUM_RES_PEN_DOWN: status.Quantum_RES_PEN -= buff.value; break;
        case DEBUFF_IMAGINARY_RES_PEN_DOWN: status.Imaginary_RES_PEN -= buff.value; break;

        //=====属性被ダメージ=====
        case BUFF_PHYSICAL_DMG_TAKEN_UP: status.Physical_DMG_Taken += buff.value; break;
        case BUFF_FIRE_DMG_TAKEN_UP: status.Fire_DMG_Taken += buff.value; break;
        case BUFF_ICE_DMG_TAKEN_UP: status.Ice_DMG_Taken += buff.value; break;
        case BUFF_LIGHTNING_DMG_TAKEN_UP: status.Lightning_DMG_Taken += buff.value; break;
        case BUFF_WIND_DMG_TAKEN_UP: status.Wind_DMG_Taken += buff.value; break;
        case BUFF_QUANTUM_DMG_TAKEN_UP: status.Quantum_DMG_Taken += buff.value; break;
        case BUFF_IMAGINARY_DMG_TAKEN_UP: status.Imaginary_DMG_Taken += buff.value; break;
        case DEBUFF_PHYSICAL_DMG_TAKEN_DOWN: status.Physical_DMG_Taken -= buff.value; break;
        case DEBUFF_FIRE_DMG_TAKEN_DOWN: status.Fire_DMG_Taken -= buff.value; break;
        case DEBUFF_ICE_DMG_TAKEN_DOWN: status.Ice_DMG_Taken -= buff.value; break;
        case DEBUFF_LIGHTNING_DMG_TAKEN_DOWN: status.Lightning_DMG_Taken -= buff.value; break;
        case DEBUFF_WIND_DMG_TAKEN_DOWN: status.Wind_DMG_Taken -= buff.value; break;
        case DEBUFF_QUANTUM_DMG_TAKEN_DOWN: status.Quantum_DMG_Taken -= buff.value; break;
        case DEBUFF_IMAGINARY_DMG_TAKEN_DOWN: status.Imaginary_DMG_Taken -= buff.value; break;

        //=====その他の被ダメージ=====
        case BUFF_BASIC_DMG_TAKEN_UP: status.Basic_DMG_Taken += buff.value; break;
        case BUFF_SKILL_DMG_TAKEN_UP: status.Skill_DMG_Taken += buff.value; break;
        case BUFF_ULT_DMG_TAKEN_UP: status.Ult_DMG_Taken += buff.value; break;
        case BUFF_FOLLOW_DMG_TAKEN_UP: status.Follow_DMG_Taken += buff.value; break;
        case BUFF_DOT_DMG_TAKEN_UP: status.Dot_DMG_Taken += buff.value; break;
        case BUFF_ADDITIONAL_DMG_TAKEN_UP: status.Additional_DMG_Taken += buff.value; break;
        case BUFF_ALL_DMG_TAKEN_UP: 
            status.Basic_DMG_Taken += buff.value;
            status.Skill_DMG_Taken += buff.value;
            status.Ult_DMG_Taken += buff.value;
            status.Follow_DMG_Taken += buff.value;
            status.Dot_DMG_Taken += buff.value;
            status.Additional_DMG_Taken += buff.value;
            break;
        case DEBUFF_BASIC_DMG_TAKEN_DOWN: status.Basic_DMG_Taken -= buff.value; break;
        case DEBUFF_SKILL_DMG_TAKEN_DOWN: status.Skill_DMG_Taken -= buff.value; break;
        case DEBUFF_ULT_DMG_TAKEN_DOWN: status.Ult_DMG_Taken -= buff.value; break;
        case DEBUFF_FOLLOW_DMG_TAKEN_DOWN: status.Follow_DMG_Taken -= buff.value; break;
        case DEBUFF_DOT_DMG_TAKEN_DOWN: status.Dot_DMG_Taken -= buff.value; break;
        case DEBUFF_ADDITIONAL_DMG_TAKEN_DOWN: status.Additional_DMG_Taken -= buff.value; break;
        case DEBUFF_ALL_DMG_TAKEN_DOWN:
            status.Basic_DMG_Taken -= buff.value;
            status.Skill_DMG_Taken -= buff.value;
            status.Ult_DMG_Taken -= buff.value;
            status.Follow_DMG_Taken -= buff.value;
            status.Dot_DMG_Taken -= buff.value;
            status.Additional_DMG_Taken -= buff.value;
            break;

        //=====ダメージ軽減=====
        case BUFF_DMG_MIGRATION_UP: status.Dmg_Migration += buff.value; break;

        //=====アグロ・ヘイト=====
        case BUFF_AGGRO_UP: status.AggroModifier += buff.value; break;
        case DEBUFF_AGGRO_DOWN: status.AggroModifier -= buff.value; break;

        default: break;
    }
}

// バフ効果をstatusから取り除く
void Character::removeBuffEffect(const BuffEntry& buff){
    switch(buff.type){
       //======基礎ステータス======
       //割合
        case BUFF_HP_UP: status.HpBoost -= buff.value; break;
        case BUFF_ATK_UP: status.AtkBoost -= buff.value; break;
        case BUFF_DEF_UP: status.DefBoost -= buff.value; break;
        case BUFF_SPD_UP: status.SpdBoost -= buff.value; break;
        case DEBUFF_HP_DOWN: status.HpBoost += buff.value; break;
        case DEBUFF_ATK_DOWN: status.AtkBoost += buff.value; break;
        case DEBUFF_DEF_DOWN: status.DefBoost += buff.value; break;
        case DEBUFF_SPD_DOWN: status.SpdBoost += buff.value; break;
        //実数値(valueがfloatのためstatic_castでintに変換)
        case BUFF_HP_VALUE_UP: status.HpValue -= static_cast<int>(buff.value); break;
        case BUFF_ATK_VALUE_UP: status.AtkValue -= static_cast<int>(buff.value); break;
        case BUFF_DEF_VALUE_UP: status.DefValue -= static_cast<int>(buff.value); break;
        case BUFF_SPD_VALUE_UP: status.SpdValue -= static_cast<int>(buff.value); break;
        case DEBUFF_HP_VALUE_DOWN: status.HpValue += static_cast<int>(buff.value); break;
        case DEBUFF_ATK_VALUE_DOWN: status.AtkValue += static_cast<int>(buff.value); break;
        case DEBUFF_DEF_VALUE_DOWN: status.DefValue += static_cast<int>(buff.value); break;
        case DEBUFF_SPD_VALUE_DOWN: status.SpdValue += static_cast<int>(buff.value); break;

        //=======会心============
        case BUFF_CRIT_RATE_UP: status.CritRate -= buff.value; break;
        case BUFF_CRIT_DMG_UP: status.CritDmg -= buff.value; break;
        case DEBUFF_CRIT_RATE_DOWN: status.CritRate += buff.value; break;
        case DEBUFF_CRIT_DMG_DOWN: status.CritDmg += buff.value; break;

        //======効果命中・抵抗======
        case BUFF_EFFECT_HIT_UP: status.EffectHit -= buff.value; break;
        case BUFF_EFFECT_RES_UP: status.EffectRes -= buff.value; break;
        case DEBUFF_EFFECT_HIT_DOWN: status.EffectHit += buff.value; break;
        case DEBUFF_EFFECT_RES_DOWN: status.EffectRes += buff.value; break;

        //=====治癒量=====
        case BUFF_HEALING_RATE_UP: status.HealingBoost -= buff.value; break;
        case DEBUFF_HEALING_RATE_DOWN: status.HealingBoost += buff.value; break;

        //=====EP回復効率=====
        case BUFF_ENERGY_REGENE_UP: status.EnergyRegene -= buff.value; break;
        case DEBUFF_ENERGY_REGENE_DOWN: status.EnergyRegene += buff.value; break;

        //=====シールド強化=====
        case BUFF_SHIELD_BOOST_UP: status.shieldBoost -= buff.value; break;
        case DEBUFF_SHIELD_BOOST_DOWN: status.shieldBoost += buff.value; break;

        //=====撃破特効=====
        case BUFF_BREAK_EFFECT_UP: status.BreakEff -= buff.value; break;
        case DEBUFF_BREAK_EFFECT_DOWN: status.BreakEff += buff.value; break;

        //=====属性与ダメージ=====
        case BUFF_PHYSICAL_DMG_UP: status.Physical_DMG_Boost -= buff.value; break;
        case BUFF_FIRE_DMG_UP: status.Fire_DMG_Boost -= buff.value; break;
        case BUFF_ICE_DMG_UP: status.Ice_DMG_Boost -= buff.value; break;
        case BUFF_LIGHTNING_DMG_UP: status.Lightning_DMG_Boost -= buff.value; break;
        case BUFF_WIND_DMG_UP: status.Wind_DMG_Boost -= buff.value; break;
        case BUFF_QUANTUM_DMG_UP: status.Quantum_DMG_Boost -= buff.value; break;
        case BUFF_IMAGINARY_DMG_UP: status.Imaginary_DMG_Boost -= buff.value; break;
        case BUFF_ALL_ELEMENT_DMG_UP:
            status.Physical_DMG_Boost -= buff.value;
            status.Fire_DMG_Boost -= buff.value;
            status.Ice_DMG_Boost -= buff.value;
            status.Lightning_DMG_Boost -= buff.value;
            status.Wind_DMG_Boost -= buff.value;
            status.Quantum_DMG_Boost -= buff.value;
            status.Imaginary_DMG_Boost -= buff.value;
            break;
        case DEBUFF_PHYSICAL_DMG_DOWN: status.Physical_DMG_Boost += buff.value; break;
        case DEBUFF_FIRE_DMG_DOWN: status.Fire_DMG_Boost += buff.value; break;
        case DEBUFF_ICE_DMG_DOWN: status.Ice_DMG_Boost += buff.value; break;
        case DEBUFF_LIGHTNING_DMG_DOWN: status.Lightning_DMG_Boost += buff.value; break;
        case DEBUFF_WIND_DMG_DOWN: status.Wind_DMG_Boost += buff.value; break;
        case DEBUFF_QUANTUM_DMG_DOWN: status.Quantum_DMG_Boost += buff.value; break;
        case DEBUFF_IMAGINARY_DMG_DOWN: status.Imaginary_DMG_Boost += buff.value; break;
        case DEBUFF_ALL_ELEMENT_DMG_DOWN:
            status.Physical_DMG_Boost += buff.value;
            status.Fire_DMG_Boost += buff.value;
            status.Ice_DMG_Boost += buff.value;
            status.Lightning_DMG_Boost += buff.value;
            status.Wind_DMG_Boost += buff.value;
            status.Quantum_DMG_Boost += buff.value;
            status.Imaginary_DMG_Boost += buff.value;
            break;
        //=====その他の与ダメージ=====
        case BUFF_BASIC_DMG_UP: status.Basic_DMG_Boost -= buff.value; break;
        case BUFF_SKILL_DMG_UP: status.Skill_DMG_Boost -= buff.value; break;
        case BUFF_ULT_DMG_UP: status.Ult_DMG_Boost -= buff.value; break;
        case BUFF_FOLLOW_DMG_UP: status.Follow_DMG_Boost -= buff.value; break;
        case BUFF_DOT_DMG_UP: status.Dot_DMG_Boost -= buff.value; break;
        case BUFF_ADDITIONAL_DMG_UP: status.Additional_DMG_Boost -= buff.value; break;
        case BUFF_ALL_DMG_UP:
            status.Basic_DMG_Boost -= buff.value;
            status.Skill_DMG_Boost -= buff.value;
            status.Ult_DMG_Boost -= buff.value; 
            status.Follow_DMG_Boost -= buff.value;
            status.Dot_DMG_Boost -= buff.value;
            status.Additional_DMG_Boost -= buff.value;
            break;
        case DEBUFF_BASIC_DMG_DOWN: status.Basic_DMG_Boost += buff.value; break;
        case DEBUFF_SKILL_DMG_DOWN: status.Skill_DMG_Boost += buff.value; break;
        case DEBUFF_ULT_DMG_DOWN: status.Ult_DMG_Boost += buff.value; break;
        case DEBUFF_FOLLOW_DMG_DOWN: status.Follow_DMG_Boost += buff.value; break;
        case DEBUFF_DOT_DMG_DOWN: status.Dot_DMG_Boost += buff.value; break;
        case DEBUFF_ADDITIONAL_DMG_DOWN: status.Additional_DMG_Boost += buff.value; break;
        case DEBUFF_ALL_DMG_DOWN:
            status.Basic_DMG_Boost += buff.value;
            status.Skill_DMG_Boost += buff.value;
            status.Ult_DMG_Boost += buff.value; 
            status.Follow_DMG_Boost += buff.value;
            status.Dot_DMG_Boost += buff.value;
            status.Additional_DMG_Boost += buff.value;
            break;

        //=====防御関連=====
        case BUFF_DEF_IGNORE_UP: status.def_Ignore -= buff.value; break;

        //=====属性耐性貫通=====
        case BUFF_PHYSICAL_RES: status.Physical_RES -= buff.value; break;
        case BUFF_FIRE_RES: status.Fire_RES -= buff.value; break;
        case BUFF_ICE_RES: status.Ice_RES -= buff.value; break;
        case BUFF_LIGHTNING_RES: status.Lightning_RES -= buff.value; break;
        case BUFF_WIND_RES: status.Wind_RES -= buff.value; break;
        case BUFF_QUANTUM_RES: status.Quantum_RES -= buff.value; break;
        case BUFF_IMAGINARY_RES: status.Imaginary_RES -= buff.value; break;
        case DEBUFF_PHYSICAL_RES_DOWN: status.Physical_RES += buff.value; break;
        case DEBUFF_FIRE_RES_DOWN: status.Fire_RES += buff.value; break;
        case DEBUFF_ICE_RES_DOWN: status.Ice_RES += buff.value; break;
        case DEBUFF_LIGHTNING_RES_DOWN: status.Lightning_RES += buff.value; break;
        case DEBUFF_WIND_RES_DOWN: status.Wind_RES += buff.value; break;
        case DEBUFF_QUANTUM_RES_DOWN: status.Quantum_RES += buff.value; break;
        case DEBUFF_IMAGINARY_RES_DOWN: status.Imaginary_RES += buff.value; break;

        //=====属性耐性=====
        case BUFF_PHYSICAL_RES_PEN_UP: status.Physical_RES_PEN -= buff.value; break;
        case BUFF_FIRE_RES_PEN_UP: status.Fire_RES_PEN -= buff.value; break;
        case BUFF_ICE_RES_PEN_UP: status.Ice_RES_PEN -= buff.value; break;
        case BUFF_LIGHTNING_RES_PEN_UP: status.Lightning_RES_PEN -= buff.value; break;
        case BUFF_WIND_RES_PEN_UP: status.Wind_RES_PEN -= buff.value; break;
        case BUFF_QUANTUM_RES_PEN_UP: status.Quantum_RES_PEN -= buff.value; break;
        case BUFF_IMAGINARY_RES_PEN_UP: status.Imaginary_RES_PEN -= buff.value; break;
        case DEBUFF_PHYSICAL_RES_PEN_DOWN: status.Physical_RES_PEN += buff.value; break;
        case DEBUFF_FIRE_RES_PEN_DOWN: status.Fire_RES_PEN += buff.value; break;
        case DEBUFF_ICE_RES_PEN_DOWN: status.Ice_RES_PEN += buff.value; break;
        case DEBUFF_LIGHTNING_RES_PEN_DOWN: status.Lightning_RES_PEN += buff.value; break;
        case DEBUFF_WIND_RES_PEN_DOWN: status.Wind_RES_PEN += buff.value; break;
        case DEBUFF_QUANTUM_RES_PEN_DOWN: status.Quantum_RES_PEN += buff.value; break;
        case DEBUFF_IMAGINARY_RES_PEN_DOWN: status.Imaginary_RES_PEN += buff.value; break;

        //=====属性被ダメージ=====
        case BUFF_PHYSICAL_DMG_TAKEN_UP: status.Physical_DMG_Taken -= buff.value; break;
        case BUFF_FIRE_DMG_TAKEN_UP: status.Fire_DMG_Taken -= buff.value; break;
        case BUFF_ICE_DMG_TAKEN_UP: status.Ice_DMG_Taken -= buff.value; break;
        case BUFF_LIGHTNING_DMG_TAKEN_UP: status.Lightning_DMG_Taken -= buff.value; break;
        case BUFF_WIND_DMG_TAKEN_UP: status.Wind_DMG_Taken -= buff.value; break;
        case BUFF_QUANTUM_DMG_TAKEN_UP: status.Quantum_DMG_Taken -= buff.value; break;
        case BUFF_IMAGINARY_DMG_TAKEN_UP: status.Imaginary_DMG_Taken -= buff.value; break;
        case DEBUFF_PHYSICAL_DMG_TAKEN_DOWN: status.Physical_DMG_Taken += buff.value; break;
        case DEBUFF_FIRE_DMG_TAKEN_DOWN: status.Fire_DMG_Taken += buff.value; break;
        case DEBUFF_ICE_DMG_TAKEN_DOWN: status.Ice_DMG_Taken += buff.value; break;
        case DEBUFF_LIGHTNING_DMG_TAKEN_DOWN: status.Lightning_DMG_Taken += buff.value; break;
        case DEBUFF_WIND_DMG_TAKEN_DOWN: status.Wind_DMG_Taken += buff.value; break;
        case DEBUFF_QUANTUM_DMG_TAKEN_DOWN: status.Quantum_DMG_Taken += buff.value; break;
        case DEBUFF_IMAGINARY_DMG_TAKEN_DOWN: status.Imaginary_DMG_Taken += buff.value; break;

        //=====その他の被ダメージ=====
        case BUFF_BASIC_DMG_TAKEN_UP: status.Basic_DMG_Taken -= buff.value; break;
        case BUFF_SKILL_DMG_TAKEN_UP: status.Skill_DMG_Taken -= buff.value; break;
        case BUFF_ULT_DMG_TAKEN_UP: status.Ult_DMG_Taken -= buff.value; break;
        case BUFF_FOLLOW_DMG_TAKEN_UP: status.Follow_DMG_Taken -= buff.value; break;
        case BUFF_DOT_DMG_TAKEN_UP: status.Dot_DMG_Taken -= buff.value; break;
        case BUFF_ADDITIONAL_DMG_TAKEN_UP: status.Additional_DMG_Taken -= buff.value; break;
        case BUFF_ALL_DMG_TAKEN_UP:
            status.Basic_DMG_Taken -= buff.value;
            status.Skill_DMG_Taken -= buff.value;
            status.Ult_DMG_Taken -= buff.value;
            status.Follow_DMG_Taken -= buff.value;
            status.Dot_DMG_Taken -= buff.value;
            status.Additional_DMG_Taken -= buff.value;
            break;
        case DEBUFF_BASIC_DMG_TAKEN_DOWN: status.Basic_DMG_Taken += buff.value; break;
        case DEBUFF_SKILL_DMG_TAKEN_DOWN: status.Skill_DMG_Taken += buff.value; break;
        case DEBUFF_ULT_DMG_TAKEN_DOWN: status.Ult_DMG_Taken += buff.value; break;
        case DEBUFF_FOLLOW_DMG_TAKEN_DOWN: status.Follow_DMG_Taken += buff.value; break;
        case DEBUFF_DOT_DMG_TAKEN_DOWN: status.Dot_DMG_Taken += buff.value; break;
        case DEBUFF_ADDITIONAL_DMG_TAKEN_DOWN: status.Additional_DMG_Taken += buff.value; break;
        case DEBUFF_ALL_DMG_TAKEN_DOWN:
            status.Basic_DMG_Taken += buff.value;
            status.Skill_DMG_Taken += buff.value;
            status.Ult_DMG_Taken += buff.value;
            status.Follow_DMG_Taken += buff.value;
            status.Dot_DMG_Taken += buff.value;
            status.Additional_DMG_Taken += buff.value;
            break;

        //=====ダメージ軽減=====
        case BUFF_DMG_MIGRATION_UP: status.Dmg_Migration -= buff.value; break;

        //=====アグロ・ヘイト=====
        case BUFF_AGGRO_UP: status.AggroModifier -= buff.value; break;
        case DEBUFF_AGGRO_DOWN: status.AggroModifier += buff.value; break;
        
        default: break;
    }
}



//バフ・デバフのidだけで識別する
void Character::removeBuffByBuffId(BuffId buffid){
    printf("[Character::removeBuffByBuffId] target=%d startSize=%zu\n", (int)buffid, buffs.size());

    // 同じbuffIdのバフだけ効果を除去
    for(auto& buff : buffs){
        if(buff.buffId == buffid){
            printf("  removing effect: buffId=%d type=%d sourceId=%d\n", (int)buff.buffId, (int)buff.type, (int)buff.sourceId);
            removeBuffEffect(buff);
        }
    }

    // 同じbuffIdのバフだけ削除
    auto removed = std::remove_if(buffs.begin(), buffs.end(),
        [buffid](const BuffEntry& b){
            return b.buffId == buffid;
        });

    buffs.erase(removed, buffs.end());
    printf("[Character::removeBuffByBuffId] endSize=%zu\n", buffs.size());
}

void Character::removeBuffByEnemySourceId(CharacterID id, Unit_ID enemy_id)
{
    std::vector<BuffEntry*> buffsToRemove;
    // 同じsourceIdかつenemy_idのバフだけ効果を除去
    for(auto& buff : buffs){
        if(buff.sourceId == id && buff.uniqueId == enemy_id){
            buffsToRemove.push_back(&buff);
        }
    }

    if(buffsToRemove.empty()) return;

    int index = RandomGen::getRandomInt(0, buffsToRemove.size() - 1);
    removeBuffEffect(*buffsToRemove[index]);
    removeBuffByBuffId(buffsToRemove[index]->buffId);

    buffsToRemove.clear();
}

BuffEntry* Character::searchBuff(BuffId buffid, Enemy* enemy){
    if(enemy == nullptr) return nullptr;
    for(auto& buff : enemy->buffs){
        if(buff.buffId == buffid){
            return &buff;
        }
    }
    return nullptr;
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
                    float dmg = CalcBleedDmg(&attacker->status, &status, attacker->isEliteEnemy);
                    BattleLog::addDamage
                    (
                        attacker->status.MaxHp, attacker->status.CurrentHp,
                        attacker->status.MaxToughness, attacker->status.Toughness,
                        attacker->status.MaxEP, attacker->status.CurrentEP,
                        attacker->status.MaxShield, attacker->status.Shield,
                        status.MaxHp, math.sub(status.CurrentHp, static_cast<int>(dmg)),
                        status.MaxToughness, status.Toughness,
                        status.MaxEP, status.CurrentEP,
                        status.MaxShield, status.Shield,
                        EnemyLoader::idToNameJp(buff.sourceId), JsonLoader::idToNameJp(id), static_cast<int>(dmg), false,
                        "EtoC",
                        "dot_bleed"
                    );
                    takeDebuff(static_cast<int>(dmg), ELEMENT_PHYSICAL);
                    buff.duration--;
                    printf("[出血] %s に %d ダメージ (残り%dターン)\n",//デバック用
                        JsonLoader::idToNameJp(id).c_str(), (int)dmg, buff.duration);
                    break;
                }
                //燃焼デバフ
                case DEBUFF_BURN:
                {
                    // sourceId からアタッカーのステータスを取得
                    Status* attackerStatus = ctx.getEnemyStatusById(buff.sourceId, buff.uniqueId);
                    float dmg = CalcBurnDmg(attackerStatus, &status);
                    BattleLog::addDamage
                    (
                        attackerStatus->MaxHp, attackerStatus->CurrentHp,
                        attackerStatus->MaxToughness, attackerStatus->Toughness,
                        attackerStatus->MaxEP, attackerStatus->CurrentEP,
                        attackerStatus->MaxShield, attackerStatus->Shield,
                        status.MaxHp, math.sub(status.CurrentHp, static_cast<int>(dmg)),
                        status.MaxToughness, status.Toughness,
                        status.MaxEP, status.CurrentEP,
                        status.MaxShield, status.Shield,
                        EnemyLoader::idToNameJp(buff.sourceId), JsonLoader::idToNameJp(id), static_cast<int>(dmg), false,
                        "EtoC",
                        "dot_burn"
                    );
                    takeDebuff(static_cast<int>(dmg), ELEMENT_FIRE);
                    buff.duration--;
                    printf("[火傷] %s に %d ダメージ (残り%dターン)\n",//デバック用
                        JsonLoader::idToNameJp(id).c_str(), (int)dmg, buff.duration);
                    break;
                }

                //凍結デバフ
                case DEBUFF_FROZEN:
                {
                    Status* attackerStatus = ctx.getEnemyStatusById(buff.sourceId, buff.uniqueId);
                    float dmg = CalcFrozenDmg(attackerStatus, &status);
                    BattleLog::addDamage
                    (
                        attackerStatus->MaxHp, attackerStatus->CurrentHp,
                        attackerStatus->MaxToughness, attackerStatus->Toughness,
                        attackerStatus->MaxEP, attackerStatus->CurrentEP,
                        attackerStatus->MaxShield, attackerStatus->Shield,
                        status.MaxHp, math.sub(status.CurrentHp, static_cast<int>(dmg)),
                        status.MaxToughness, status.Toughness,
                        status.MaxEP, status.CurrentEP,
                        status.MaxShield, status.Shield,
                        EnemyLoader::idToNameJp(buff.sourceId), JsonLoader::idToNameJp(id), static_cast<int>(dmg), false,
                        "EtoC",
                        "dot_frozen"
                    );
                    takeDebuff(static_cast<int>(dmg), ELEMENT_ICE);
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
                    Status* attackerStatus = ctx.getEnemyStatusById(buff.sourceId, buff.uniqueId);
                    float dmg = CalcShockDmg(attackerStatus, &status);
                    BattleLog::addDamage
                    (
                        attackerStatus->MaxHp, attackerStatus->CurrentHp,
                        attackerStatus->MaxToughness, attackerStatus->Toughness,
                        attackerStatus->MaxEP, attackerStatus->CurrentEP,
                        attackerStatus->MaxShield, attackerStatus->Shield,
                        status.MaxHp, math.sub(status.CurrentHp, static_cast<int>(dmg)),
                        status.MaxToughness, status.Toughness,
                        status.MaxEP, status.CurrentEP,
                        status.MaxShield, status.Shield,
                        EnemyLoader::idToNameJp(buff.sourceId), JsonLoader::idToNameJp(id), static_cast<int>(dmg), false,
                        "EtoC",
                        "dot_shock"
                    );
                    takeDebuff(static_cast<int>(dmg), ELEMENT_LIGHTNING);
                    buff.duration--;
                    printf("[感電] %s に %d ダメージ (残り%dターン)\n",//デバック用
                        JsonLoader::idToNameJp(id).c_str(), (int)dmg, buff.duration);
                    break;
                }
                //風化デバフ
                case DEBUFF_WINDSHEAR:
                {
                    // sourceId からアタッカーのステータスを取得
                    Status* attackerStatus = ctx.getEnemyStatusById(buff.sourceId, buff.uniqueId);
                    float dmg = CalcWindshearDmg(attackerStatus, &status, buff.stack, buff.stack);
                    BattleLog::addDamage
                    (
                        attackerStatus->MaxHp, attackerStatus->CurrentHp,
                        attackerStatus->MaxToughness, attackerStatus->Toughness,
                        attackerStatus->MaxEP, attackerStatus->CurrentEP,
                        attackerStatus->MaxShield, attackerStatus->Shield,
                        status.MaxHp, math.sub(status.CurrentHp, static_cast<int>(dmg)),
                        status.MaxToughness, status.Toughness,
                        status.MaxEP, status.CurrentEP,
                        status.MaxShield, status.Shield,
                        EnemyLoader::idToNameJp(buff.sourceId), JsonLoader::idToNameJp(id), static_cast<int>(dmg), false,
                        "EtoC",
                        "dot_windshear"
                    );
                    takeDebuff(static_cast<int>(dmg), ELEMENT_WIND);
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
    ap.ActionPoints_minus_percent(ap.getSearchUnit(this), 0.20f * (1.0f + enemy.status.BreakEff));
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
    ap.ActionPoints_minus_percent(ap.getSearchUnit(this), 0.30f * (1.0f + enemy.status.BreakEff));
}



void Character::tickSkillDebuffs(BattleContext& ctx, const BuffEntry& buff){

    switch(buff.buffId){
        case DEBUFFID_SILVERMANEGUNNER_BLEED:
        {
            Status* attackerstatus = ctx.getEnemyStatusById(buff.sourceId, buff.uniqueId);
            float dmg = SilvermaneGunnerSkillBleedDmg(attackerstatus, &status, buff.value);
            BattleLog::addDamage
            (
                attackerstatus->MaxHp, attackerstatus->CurrentHp,
                attackerstatus->MaxToughness, attackerstatus->Toughness,
                attackerstatus->MaxEP, attackerstatus->CurrentEP,
                attackerstatus->MaxShield, attackerstatus->Shield,
                status.MaxHp, math.sub(status.CurrentHp, static_cast<int>(dmg)),
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                EnemyLoader::idToNameJp(buff.sourceId), JsonLoader::idToNameJp(id), static_cast<int>(dmg), false,
                "EtoC",
                "dot_bleed"
            );
            takeDebuff(static_cast<int>(dmg), ELEMENT_PHYSICAL); 
            printf("[物理持続] %s に %d ダメージ (残り%dターン)\n",//デバック用
                JsonLoader::idToNameJp(id).c_str(), (int)dmg, buff.duration);
            break;
        }
        default : break;
    }
    
}


int Character::countDebuffs(BattleContext& ctx) const {
    int count = 0;
    for(const auto& buff : buffs){
        if(buff.either == DEBUFF){
            count++;
        }
    }
    return count;
}


bool Character::isFrozen() const {
    for(const auto& buff : buffs){
        if(buff.type == DEBUFF_FROZEN) return true;
    }
    return false;
}

bool Character::isImprisoned() const {
    for(const auto& buff : buffs){
        if(buff.type == DEBUFF_IMPRISMONMENT) return true;
    }
    return false;
}




bool Character::isBuffActive(BuffId buffid) const {
    for(const auto& buff : buffs){
        if(buff.buffId == buffid){
            return true;
        }
    }
    return false;
}

bool Character::hasBuffStack(BuffId buffid)const {  
    for(const auto& buff : buffs){
        if(buff.buffId == buffid && buff.stack > 0){
            return true;
        }
    }
    return false;
}

bool Character::searchBuffToCharacter(BuffId buffid, const Character& character)const
{
    bool isHave = false;
    for(auto& buff : character.buffs)
    {
        if(buff.buffId == buffid)
        {
            isHave = true;
            return isHave;
        }
    }
    return isHave;
}

BuffEntry& Character::getBuff(BuffId buffid) {
    for(auto& buff : buffs){
        if(buff.buffId == buffid){
            return buff;
        }
    }
    throw std::runtime_error("Buff not found");
}

void Character::extendBuffDuration(BuffId buffid, int duration) {
    for(auto& buff : buffs){
        if(buff.buffId == buffid){
            buff.duration += duration;
            return;
        }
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


void Character::equipLightCone(LightCone* lc, BattleContext& ctx){
    if(lightCone != nullptr){
        printf("[%s]%sを外す", status.name.c_str(), lightCone->name.c_str());
        lightCone = nullptr;
    }
  
    if(lc == nullptr){
        printf("[%s] 光円錐を外した\n", status.name.c_str());
        return;
    }

    lightCone = lc;

    // 基礎ステータスは常に加算
    status = Status_add(status, lc->baseStatus);
    printf("[%s] 光円錐 %s を装備しました\n",
        status.name.c_str(), lc->name.c_str());
        
    if(lc->path == path){
        lc->onEquip(ctx);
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
// 付加ダメージの適用
float Character::applyAdditionalByAttack(Enemy& target, BattleContext& ctx, float currentDmg)
{
    std::vector<Character*>& party = ctx.getParty();
    float additionalDmg = currentDmg;
    for(auto& b : buffs)
    {
        //停雲がいる場合 付加ダメージを適用
        if(b.buffId == BUFFID_TINGYUN_SKILL)
        {
            Character* character = ctx.getCharacterById(JsonLoader::nameToId("Tingyun"));
            Tingyun* tingyun = dynamic_cast<Tingyun*>(character);
            if(tingyun) additionalDmg += tingyun->onSkillAdditional(target, ctx, additionalDmg);    
        }
        //~~がいる場合
    }
    return additionalDmg;
}
// 攻撃時のバフ適用
void Character::applyBuffsByAttackForThis(std::vector<Enemy*>& target, Character& character, BattleContext& ctx)
{
    std::vector<Character*>& party = ctx.getParty();
    for(auto& member : party)
    {
        //ヴェルトがいる場合
        if(member->id == JsonLoader::nameToId("Welt"))
        {
            Welt* welt = dynamic_cast<Welt*>(member);
            if(welt) welt->applyAdditional1(target, character, ctx);
        }
        //~~がいる場合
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
            if(bailu && bailu->getGiftFlag()) bailu->applyGiftForDeath(target, ctx);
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


void Character::onFirstBasicCharacter(std::vector<Enemy*>& targetEnemies, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnAttack(targetEnemies, ctx, select);
    onOwnBasicAttackStart(targetEnemies, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onAttack(targetEnemies, ctx, select);
            member->onBasicAttackStart(targetEnemies, ctx, select);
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
            member->onSkillStart(targetEnemies, ctx, select);
            member->onAttack(targetEnemies, ctx, select);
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
            member->onSkillToCharacterStart(targetCharacters, ctx, select);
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
            member->onSkillToCharacterStart(targetCharacters, ctx, select);     
        }
       
    }
}

void Character::onFirstSkillHealCharacter(std::vector<Character*>& targetCharacters, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnSkillToCharacterStart(targetCharacters, ctx, select);
    onHealStart(targetCharacters, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onSkillToCharacterStart(targetCharacters, ctx, select);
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
            member->onAttack(targetEnemies, ctx, select);
            member->onUltimateStart(targetEnemies, ctx, select);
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
            member->onUltimateToCharacterStart(targetCharacters, ctx, select);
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
            member->onUltimateToCharacterStart(targetCharacters, ctx, select);
        }
    }
}

void Character::onFirstUltimateHealCharacter(std::vector<Character*>& targetCharacters, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnUltimateToCharacterStart(targetCharacters, ctx, select);
    onHealStart(targetCharacters, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onUltimateToCharacterStart(targetCharacters, ctx, select);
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
            member->onAttack(targetEnemies, ctx, select);
            member->onFollowUpAttack(targetEnemies, ctx, select);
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
            member->onAttackEnd(targetEnemies, ctx, select);
            member->onBasicAttackEnd(targetEnemies, ctx, select);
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
            member->onSkillEnd(targetEnemies, ctx, select);
            member->onAttackEnd(targetEnemies, ctx, select);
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
            member->onSkillToCharacterEnd(targetCharacters, ctx, select);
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
            member->onSkillToCharacterEnd(targetCharacters, ctx, select);     
        }
       
    }   
}

void Character::onLastSkillHealCharacter(std::vector<Character*>& targetCharacters, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    onOwnSkillToCharacterEnd(targetCharacters, ctx, select);
    onHealEnd(targetCharacters, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onSkillToCharacterEnd(targetCharacters, ctx, select);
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
            member->onAttackEnd(targetEnemies, ctx, select);
            member->onUltimateEnd(targetEnemies, ctx, select);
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
            member->onUltimateToCharacterEnd(targetCharacters, ctx, select);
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
    onHealEnd(targetCharacters, ctx, select);
    for(auto& member : party)
    {
        if(member != this)
        {
            member->onUltimateToCharacterEnd(targetCharacters, ctx, select);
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
            member->onAttackEnd(targetEnemies, ctx, select);
            member->onFollowUpAttackEnd(targetEnemies, ctx, select);
        }
    }
}
