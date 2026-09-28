#include <cstdio>
#include <stdexcept>
#include <vector>


#include "Enemy.h"
#include "../character/characters/Welt.h"
#include "../character/characters/Tingyun.h"
#include "../loader/JsonLoader.h"
#include "../battle/BattleLog.h"
#include "../battle/DamageCalc.h"
#include "../battle/BattleContext.h"
#include "../battle/ActionPoints.h"


Enemy::Enemy()
    :id(0)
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
    void Enemy::reduceToughness(BattleContext& ctx, float amount, Element attackeElem, int id){
        //弱点属性かチェック
        bool isWeak = false;
        for(int i = 0; i < weakCount; i++){
            if(weakList[i] == attackeElem){
                isWeak = true;
                break;
            }
        }

        if(isWeak){
            Damage d;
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
                    return character->name == "Welt";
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

    //isGameのtrueはあまり使わない
void Enemy::Status_Atk_calc(bool isGame){
    if(isGame){
        printf("[%s atk in game 1] AddedAtkNotGame=%d AddedAtkValue=%d AddedAtkGame=%d AddedAtk=%d Atk=%d\n",
       name.c_str(),
       status.AddedAtkNotGame,
       status.AtkValue,
       status.AddedAtkGame,
       status.AddedAtk,
       status.Atk);
    status.AddedAtk = (status.Atk * status.AtkBoost) + status.AtkValue;//ゲーム中の攻撃力増加分
    status.RealAtk  = status.Atk + status.AddedAtk;//ゲーム中の攻撃力合計

    printf("[%s atk in game 2] AddedAtkNotGame=%d AddedAtkValue=%d AddedAtkGame=%d AddedAtk=%d Atk=%d\n",
       name.c_str(),
       status.AddedAtkNotGame,
       status.AtkValue,
       status.AddedAtkGame,
       status.AddedAtk,
       status.Atk);
    }else{
    printf("[%s atk not in game 1] AddedAtkNotGame=%d AddedAtkValue=%d AddedAtkGame=%d AddedAtk=%d Atk=%d\n",
       name.c_str(),
       status.AddedAtkNotGame,
       status.AtkValue,
       status.AddedAtkGame,
       status.AddedAtk,
       status.Atk);
        
    status.AddedAtkNotGame = status.AtkValue + (status.Atk * status.AtkBoost);//ゲーム中の攻撃力増加分
    status.RealAtk  = status.Atk + status.AddedAtkNotGame;//ゲーム中の攻撃力合計

    printf("[%s atk not in game 2] AddedAtkNotGame=%d AddedAtkValue=%d AddedAtkGame=%d AddedAtk=%d Atk=%d\n",
       name.c_str(),
       status.AddedAtkNotGame,
       status.AtkValue,
       status.AddedAtkGame,
       status.AddedAtk,
       status.Atk);
    }
}


    
    //756 + 26
void Enemy::Status_Hp_calc(bool isGame) {
    if(isGame){; 
    status.AddedHp = (status.Hp * status.HpBoost) + status.HpValue;
    status.MaxHp = status.Hp + status.AddedHp;    // 最大HPに加算
    Status_ClampHp(&status);
    }else{
    status.AddedHpNotGame = (status.Hp * status.HpBoost) + status.HpValue; // HP増加分
    status.MaxHp = status.Hp + status.AddedHpNotGame;    // 最大HPに加算
    status.CurrentHp =  status.MaxHp;     // 現在HPに加算
    }
}

void Enemy::Status_Def_calc(bool isGame) {
    if (isGame) {
        status.AddedDefGame = (status.Def * status.DefBoost);
        status.AddedDef = status.AddedDefGame + status.DefValue; // ゲーム中の防御力増加分
        status.RealDef = status.Def + status.AddedDef;                  // ゲーム中の防御力合計
    } else {
        status.AddedDefNotGame = status.DefValue + (status.Def * status.DefBoost);    // ゲーム外での防御力増加分
        status.RealDef = status.Def + status.AddedDefNotGame;          // ゲーム外での防御力合計
    }
}

void Enemy::Status_Spd_calc(bool isGame) {
    if (isGame) {
        status.AddedSpdGame = (status.Spd * status.SpdBoost);
        status.AddedSpd = status.AddedSpdGame + status.SpdValue; // ゲーム中の速度増加分
        status.RealSpd = status.Spd + status.AddedSpd;                  // ゲーム中の速度合計
    } else {
        status.AddedSpdNotGame = status.SpdValue + (status.Spd * status.SpdBoost);                     // ゲーム外での速度増加分
        status.RealSpd = status.Spd + status.AddedSpdNotGame;          // ゲーム外での速度合計
    }
}


    //==========デバフ・バフ処理===========
    
    void Enemy::addBuff(BuffEntry buff){
    buffs.push_back(buff);
    applyBuffEffect(buff);
    }

void Enemy::tickBuffs(BattleContext& ctx){

    // まず全バフの効果を status から取り除く
    for(auto& buff : buffs){
        removeBuffEffect(buff);
        // durationを減らして期限切れを削除
        if(buff.isOwnBuff)  { buff.isOwnBuff = false; continue; }
        if(buff.durationType == DURATION_TYPE_TURN && buff.isImmobile == false && buff.isDoT == false) buff.duration--;
    }

    buffs.erase(
        std::remove_if(buffs.begin(), buffs.end(),
            [](const BuffEntry& b){ return b.durationType == DURATION_TYPE_TURN && b.duration <= 0 && b.isImmobile == false && b.isDoT == false; }),
        buffs.end()
    );

    // 残ったバフの効果を再適用
    for(auto& buff : buffs){
        applyBuffEffect(buff);
    }
}

void Enemy::tickBuffsOwnTurn(){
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

// バフ効果をstatusに適用
void Enemy::applyBuffEffect(const BuffEntry& buff){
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
        default: break;
    }
}

// バフ効果をstatusから取り除く
void Enemy::removeBuffEffect(const BuffEntry& buff){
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
        case BUFF_ALL_DMG_UP:
            status.Basic_DMG_Boost -= buff.value;
            status.Skill_DMG_Boost -= buff.value;
            status.Ult_DMG_Boost -= buff.value; break;
        case DEBUFF_BASIC_DMG_DOWN: status.Basic_DMG_Boost += buff.value; break;
        case DEBUFF_SKILL_DMG_DOWN: status.Skill_DMG_Boost += buff.value; break;
        case DEBUFF_ULT_DMG_DOWN: status.Ult_DMG_Boost += buff.value; break;
        case DEBUFF_FOLLOW_DMG_DOWN: status.Follow_DMG_Boost += buff.value; break;
        case DEBUFF_ALL_DMG_DOWN:
            status.Basic_DMG_Boost += buff.value;
            status.Skill_DMG_Boost += buff.value;
            status.Ult_DMG_Boost += buff.value; break;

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
        default: break;
    }
}
//同じバフを上書きする
void Enemy::removeBuffByBuffId(BuffId buffid)
{
    // 同じbuffIdのバフだけ効果を除去
    for(auto& buff : buffs)
    {
        if(buff.buffId == buffid)
        {
            removeBuffEffect(buff);
        }
    }
    printf("[removeBuffByBuffId]\n");

    // 同じbuffIdのバフだけ削除
    buffs.erase
    (
        std::remove_if(buffs.begin(), buffs.end(),
            [buffid](const BuffEntry& b)
            {
                return b.buffId == buffid;
            }
        ),
        buffs.end()
    );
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
                        character->status.MaxHp, character->status.CurrentHp,
                        character->status.MaxToughness, character->status.Toughness,
                        character->status.MaxEP, character->status.CurrentEP,
                        character->status.MaxShield, character->status.Shield,
                        status.MaxHp, math.sub(status.CurrentHp, static_cast<int>(dmg)),
                        status.MaxToughness, status.Toughness,
                        status.MaxEP, status.CurrentEP,
                        status.MaxShield, status.Shield,
                        JsonLoader::idToNameJp(buff.sourceId), EnemyLoader::idToNameJp(id), dmg, false,
                        "CtoE",
                        "dot_bleed"
                    );
                    takeDebuff(static_cast<int>(dmg), ELEMENT_PHYSICAL);
                    buff.duration--;
                    if(character->isSamePath)
                    {
                        character->lightCone->onDoTEnd(character, ctx, this);
                    }
                    break;
                }
            case DEBUFF_BURN:
                {
                    Character* character = ctx.getCharacterById(buff.sourceId);
                    float dmg = BurnDmg(ctx, buff, character);
                    BattleLog::addDamage
                    (
                        character->status.MaxHp, character->status.CurrentHp,
                        character->status.MaxToughness, character->status.Toughness,
                        character->status.MaxEP, character->status.CurrentEP,
                        character->status.MaxShield, character->status.Shield,
                        status.MaxHp, math.sub(status.CurrentHp, static_cast<int>(dmg)),
                        status.MaxToughness, status.Toughness,
                        status.MaxEP, status.CurrentEP,
                        status.MaxShield, status.Shield,
                        JsonLoader::idToNameJp(buff.sourceId), EnemyLoader::idToNameJp(id), dmg, false,
                        "CtoE",
                        "dot_burn"
                    );
                    takeDebuff(static_cast<int>(dmg), ELEMENT_FIRE);
                    buff.duration--;
                    if(character->isSamePath)
                    {
                        character->lightCone->onDoTEnd(character, ctx, this);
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
                        character->status.MaxHp, character->status.CurrentHp,
                        character->status.MaxToughness, character->status.Toughness,
                        character->status.MaxEP, character->status.CurrentEP,
                        character->status.MaxShield, character->status.Shield,
                        status.MaxHp, math.sub(status.CurrentHp, static_cast<int>(dmg)),
                        status.MaxToughness, status.Toughness,
                        status.MaxEP, status.CurrentEP,
                        status.MaxShield, status.Shield,
                        JsonLoader::idToNameJp(buff.sourceId), EnemyLoader::idToNameJp(id), static_cast<int>(dmg), false,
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
                    if(character->isSamePath)
                    {
                        character->lightCone->onDoTEnd(character, ctx, this);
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
                        character->status.MaxHp, character->status.CurrentHp,
                        character->status.MaxToughness, character->status.Toughness,
                        character->status.MaxEP, character->status.CurrentEP,
                        character->status.MaxShield, character->status.Shield,
                        status.MaxHp, math.sub(status.CurrentHp, static_cast<int>(dmg)),
                        status.MaxToughness, status.Toughness,
                        status.MaxEP, status.CurrentEP,
                        status.MaxShield, status.Shield,
                        JsonLoader::idToNameJp(buff.sourceId), EnemyLoader::idToNameJp(id), dmg, false,
                        "CtoE",
                        "dot_shock"
                    );
                    takeDebuff(static_cast<int>(dmg), ELEMENT_LIGHTNING);
                    buff.duration--;
                    if(character->isSamePath)
                    {
                        character->lightCone->onDoTEnd(character, ctx, this);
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
                        character->status.MaxHp, character->status.CurrentHp,
                        character->status.MaxToughness, character->status.Toughness,
                        character->status.MaxEP, character->status.CurrentEP,
                        character->status.MaxShield, character->status.Shield,
                        status.MaxHp, math.sub(status.CurrentHp, static_cast<int>(dmg)),
                        status.MaxToughness, status.Toughness,
                        status.MaxEP, status.CurrentEP,
                        status.MaxShield, status.Shield,
                        JsonLoader::idToNameJp(buff.sourceId), EnemyLoader::idToNameJp(id), dmg, false,
                        "CtoE",
                        "dot_windshear"
                    );
                    takeDebuff(static_cast<int>(dmg), ELEMENT_WIND);  
                    buff.duration--;
                    if(character->isSamePath)
                    {
                        character->lightCone->onDoTEnd(character, ctx, this);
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
                        character->status.MaxHp, character->status.CurrentHp,
                        character->status.MaxToughness, character->status.Toughness,
                        character->status.MaxEP, character->status.CurrentEP,
                        character->status.MaxShield, character->status.Shield,
                        status.MaxHp, math.sub(status.CurrentHp, static_cast<int>(dmg)),
                        status.MaxToughness, status.Toughness,
                        status.MaxEP, status.CurrentEP,
                        status.MaxShield, status.Shield,
                        JsonLoader::idToNameJp(buff.sourceId), EnemyLoader::idToNameJp(id), dmg, false,
                        "CtoE",
                        "dot_entanglement"
                    );
                    takeDebuff(static_cast<int>(dmg), ELEMENT_QUANTUM);  
                    buff.duration--;
                    if(character->isSamePath)
                    {
                        character->lightCone->onDoTEnd(character, ctx, this);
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
    character->lightCone->onDoT(character, ctx, this);
    }
    float dmg = CalcBleedDmg(&character->status, &status, isEliteEnemy);
    return dmg;
} 

float Enemy::BurnDmg(BattleContext& ctx, BuffEntry& buff, Character* character)
{
    if(character->isSamePath)
    {
        character->lightCone->onDoT(character, ctx, this);
    }
    return CalcBurnDmg(&character->status, &status);
}

float Enemy::FrozenDmg(BattleContext& ctx, BuffEntry& buff, Character* character)
{
    if(character->isSamePath)
    {
        character->lightCone->onDoT(character, ctx, this);
    }
    return CalcFrozenDmg(&character->status, &status);
}

float Enemy::ShockDmg(BattleContext& ctx, BuffEntry& buff, Character* character)
{
    if(character->isSamePath)
    {
        character->lightCone->onDoT(character, ctx, this);
    }
    return CalcShockDmg(&character->status, &status);
}

float Enemy::WindShearDmg(BattleContext& ctx, BuffEntry& buff, Character* character)
{
    if(character->isSamePath)
    {
        character->lightCone->onDoT(character, ctx, this);
    }
    return CalcWindshearDmg(&character->status, &status, buff.stack, isEliteEnemy);
}

float Enemy::EntanglementDmg(BattleContext& ctx, BuffEntry& buff, Character* character)
{
    if(character->isSamePath)
    {
        character->lightCone->onDoT(character, ctx, this);
    }
    return CalcEntanglementDmg(&character->status, &status, buff.stack);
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
            BattleLog::addDamage
            (
                character->status.MaxHp, character->status.CurrentHp,
                character->status.MaxToughness, character->status.Toughness,
                character->status.MaxEP, character->status.CurrentEP,
                character->status.MaxShield, character->status.Shield,
                status.MaxHp, math.sub(status.CurrentHp, static_cast<int>(dmg)),
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                JsonLoader::idToNameJp(buff.sourceId), EnemyLoader::idToNameJp(id), dmg, false,
                "CtoE",
                "dot_burn"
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

            BattleLog::addDamage
            (
                character->status.MaxHp, character->status.CurrentHp,
                character->status.MaxToughness, character->status.Toughness,
                character->status.MaxEP, character->status.CurrentEP,
                character->status.MaxShield, character->status.Shield,
                status.MaxHp, math.sub(status.CurrentHp, static_cast<int>(dmg)),
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                JsonLoader::idToNameJp(buff.sourceId), EnemyLoader::idToNameJp(id), static_cast<int>(dmg), false,
                "CtoE",
                "dot_frozen"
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
            BattleLog::addDamage
            (
                character->status.MaxHp, character->status.CurrentHp,
                character->status.MaxToughness, character->status.Toughness,
                character->status.MaxEP, character->status.CurrentEP,
                character->status.MaxShield, character->status.Shield,
                status.MaxHp, math.sub(status.CurrentHp, static_cast<int>(dmg)),
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                JsonLoader::idToNameJp(buff.sourceId), EnemyLoader::idToNameJp(id), static_cast<int>(dmg), false,
                "CtoE",
                "dot_frozen"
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
            BattleLog::addDamage
            (
                character->status.MaxHp, character->status.CurrentHp,
                character->status.MaxToughness, character->status.Toughness,
                character->status.MaxEP, character->status.CurrentEP,
                character->status.MaxShield, character->status.Shield,
                status.MaxHp, math.sub(status.CurrentHp, static_cast<int>(dmg)),
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                JsonLoader::idToNameJp(buff.sourceId), EnemyLoader::idToNameJp(id), dmg, false,
                "CtoE",
                "dot_burn"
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
            dmg = HimekoSkillBurnDmg(&character->status, &status, buff.value);
            break;
        case DEBUFFID_GEPARD_SKILL_FROZEN:
        {
            Damage d;
            float roll = RandomGen::getRandomFloat();
            bool isCrit = roll < character->status.CritRate;
            dmg = d.Damage_calc
            (
                d.BaseDmg_calc(character->status.RealAtk, buff.value, 0),
                d.DamageCalc_critMultiplier(isCrit, character->status.CritDmg),
                d.DamageCoefficient_calc(character->status.Imaginary_DMG_Boost, 0.0f),
                d.WeakMultiplier(character->status.Weaken),
                d.DamageCalc_defMultiplier(status.Level,
                character->status.Level, status.Def, 0.0f, character->status.def_Ignore),
                d.AttributeRes_calc(character->status.Imaginary_RES, status.Imaginary_RES_PEN),
                d.DMGTaken_calc(character->status.Imaginary_DMG_Taken, 0.0f),
                d.DMG_Mitigation_Multiplier(buffs),
                d.BreakMulti_calc(character->status.Toughness),
                &status
            );
            break;
        }
        case DEBUFFID_YANQING_GIFT_FROZEN:
            dmg = YanqingGiftFrozenDmg(&character->status, this, buff.value);
            break;
        case DEBUFFID_KAFKA_ULT_SHOCK:
            dmg = KafkaUltShockDoTDmg(&character->status, &status, buff.value);
            break;
        case BUFFID_TREND_OF_THE_UNIVERSAL_MARKET_BURN:
            dmg = TrendOfTheUniversalMarketBurnDmg(&character->status, &status, buff.value);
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


    //===========ステータス取得============
    bool Enemy::isAlive() const{
        return Status_isAlive(&status);
    }

    const Status& Enemy::getStatus() const{
        return status;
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

