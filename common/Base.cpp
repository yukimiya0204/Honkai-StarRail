#include "Base.h"
#include "Math.h"
#include "../character/Character.h"
#include "../enemy/Enemy.h"
#include "../battle/BattleContext.h"

Base::Base(){
    status = Status_init();
}

Base::~Base(){
}

void Base::init()
{
    initDmg();
    initBool();
}

void Base::initDmg()
{
    dmg_total = 0.0f;
    dmg = 0.0f;
}

void Base::initBool()
{
    isCrit = false;
}


void Base::heal(int amount){
    
    status.CurrentHp += amount;
    Status_ClampHp(&status);

    printf("[%s] %d回復 -> %d/%d\n",
    status.name.c_str(), amount,
    status.CurrentHp, status.MaxHp);
}

bool Base::isAlive()const{
    return Status_isAlive(&status);
}


void Base::Status_Atk_calc(bool isGame){
    if(isGame){
    status.addedAtk = (status.Atk * status.atkBoost) + status.AtkValue;//ゲーム中の攻撃力増加分
    status.realAtk  = status.Atk + status.addedAtk;//ゲーム中の攻撃力合計
    }else{
    status.addedAtkNotGame = status.AtkValue + (status.Atk * status.atkBoost);//ゲーム中の攻撃力増加分
    status.realAtk  = status.Atk + status.addedAtkNotGame;//ゲーム中の攻撃力合計
    }
}


void Base::Status_Def_calc(bool isGame) {
    if (isGame) {
        status.addedDef = (status.Def * status.defBoost) + status.defValue; // ゲーム中の防御力増加分
        status.realDef = status.Def + status.addedDef;                  // ゲーム中の防御力合計
    } else {
        status.addedDefNotGame = status.defValue + (status.Def * status.defBoost);    // ゲーム外での防御力増加分
        status.realDef = status.Def + status.addedDefNotGame;          // ゲーム外での防御力合計
    }
}

//
void Base::Status_Hp_calc(bool isGame) {
    if(isGame){
    status.addedHp = (status.hp * status.hpBoost) + status.hpValue; // HP増加分
    status.MaxHp = status.hp + status.addedHp;    // 最大HPに加算
    status.maxShield = status.MaxHp;
    Status_ClampHp(&status);
    }else{
    status.addedHpNotGame = (status.hp * status.hpBoost) + status.hpValue; // HP増加分
    status.MaxHp = status.hp + status.addedHpNotGame;    // 最大HPに加算
    status.CurrentHp =  status.MaxHp;     // 現在HPに加算
    status.maxShield = status.MaxHp;
    }
}

void Base::Status_Spd_calc(bool isGame) {
    if (isGame) {
        status.addedSpd = (status.spd * status.spdBoost) + status.spdValue; // ゲーム中の速度増加分
        status.realSpd = status.spd + status.addedSpd;                  // ゲーム中の速度合計
    } else {
        status.addedSpdNotGame = status.spdValue + (status.spd * status.spdBoost);    // ゲーム外での速度増加分
        status.realSpd = status.spd + status.addedSpdNotGame;          // ゲーム外での速度合計
    }
}

//------------------------------------
//ステータスバフ・デバフ処理
//-----------------------------------

void Base::addBuff(BuffEntry buff){
    buffs.push_back(buff);
    applyBuffEffect(buff);
}



void Base::tickBuffs(BattleContext& ctx){
    for(auto& buff : buffs){
        // まず全バフの効果を status から取り除く
        removeBuffEffect(buff);
        // durationを減らして期限切れを削除
        if(buff.isOwnBuff)  { buff.isOwnBuff = false; continue; }
        if(buff.durationType == DURATION_TYPE_TURN && buff.isImmobile == false && buff.isDoT == false ) buff.duration--;
        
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

void Base::tickBuffsOwnTurn(){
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
void Base::applyBuffEffect(const BuffEntry& buff){
    switch(buff.type){
     //======基礎ステータス======
        //割合
        case BUFF_HP_UP: status.hpBoost += buff.value; break;
        case BUFF_ATK_UP: status.atkBoost += buff.value; break;
        case BUFF_DEF_UP: status.defBoost += buff.value; break;
        case BUFF_SPD_UP: status.spdBoost += buff.value; break;
        case DEBUFF_HP_DOWN: status.hpBoost -= buff.value; break;
        case DEBUFF_ATK_DOWN: status.atkBoost -= buff.value; break;
        case DEBUFF_DEF_DOWN: status.defBoost -= buff.value; break;
        case DEBUFF_SPD_DOWN: status.spdBoost -= buff.value; break;
        //実数値(valueがfloatのためstatic_castでintに変換)
        case BUFF_HP_VALUE_UP: status.hpValue += static_cast<int>(buff.value); break;
        case BUFF_ATK_VALUE_UP: status.AtkValue+= static_cast<int>(buff.value); break;
        case BUFF_DEF_VALUE_UP: status.defValue += static_cast<int>(buff.value); break;
        case BUFF_SPD_VALUE_UP: status.spdValue += static_cast<int>(buff.value); break;
        case DEBUFF_HP_VALUE_DOWN: status.hpValue -= static_cast<int>(buff.value); break;
        case DEBUFF_ATK_VALUE_DOWN: status.AtkValue -= static_cast<int>(buff.value); break;
        case DEBUFF_DEF_VALUE_DOWN: status.defValue -= static_cast<int>(buff.value); break;
        case DEBUFF_SPD_VALUE_DOWN: status.spdValue -= static_cast<int>(buff.value); break;

        //=======会心============
        case BUFF_CRIT_RATE_UP: status.critRate += buff.value; break;
        case BUFF_CRIT_DMG_UP: status.CritDmg += buff.value; break;
        case DEBUFF_CRIT_RATE_DOWN: status.critRate -= buff.value; break;
        case DEBUFF_CRIT_DMG_DOWN: status.CritDmg -= buff.value; break;

        //======効果命中・抵抗======
        case BUFF_EFFECT_HIT_UP: status.EffectHit += buff.value; break;
        case BUFF_EFFECT_RES_UP: status.effectRes += buff.value; break;
        case DEBUFF_EFFECT_HIT_DOWN: status.EffectHit -= buff.value; break;
        case DEBUFF_EFFECT_RES_DOWN: status.effectRes -= buff.value; break;
        //=====デバフ付与耐性=====
        case BUFF_BLEED_RES: status.bleed_RES += buff.value; break;
        case DEBUFF_BLEED_RES: status.bleed_RES -= buff.value; break;
        case BUFF_BURN_RES: status.burn_RES += buff.value; break;
        case DEBUFF_BURN_RES: status.burn_RES -= buff.value; break;
        case BUFF_FROZEN_RES: status.frozen_RES += buff.value; break;
        case DEBUFF_FROZEN_RES: status.frozen_RES -= buff.value; break;
        case BUFF_SHOCK_RES: status.shock_RES += buff.value; break;
        case DEBUFF_SHOCK_RES: status.shock_RES -= buff.value; break;
        case BUFF_WIND_SHEER_RES: status.windShear_RES += buff.value; break;
        case DEBUFF_WIND_SHEER_RES: status.windShear_RES -= buff.value; break;
        case BUFF_ENTANGLEMENT_RES: status.entanglement_RES += buff.value; break;
        case DEBUFF_ENTANGLEMENT_RES: status.entanglement_RES -= buff.value; break;
        case BUFF_IMPRISONMENT_RES: status.imprisonment_RES += buff.value; break;
        case DEBUFF_IMPRISONMENT_RES: status.imprisonment_RES -= buff.value; break;
        case BUFF_CONTROL_EFFECTS_RES: status.controlEffects_RES += buff.value; break;
        case DEBUFF_CONTROL_EFFECTS_RES: status.controlEffects_RES -= buff.value; break;

        //=====治癒量=====
        case BUFF_HEALING_RATE_UP: status.outGoingHealingBoost += buff.value; break;
        case DEBUFF_HEALING_RATE_DOWN: status.outGoingHealingBoost -= buff.value; break;
        case BUFF_INCOMING_HEALING_UP: status.inComingHealingBoost += buff.value; break;
        case DEBUFF_INCOMING_HEALING_DOWN: status.inComingHealingReduction += buff.value; break;

        //=====EP回復効率=====
        case BUFF_ENERGY_REGENE_UP: status.energyRegene += buff.value; break;
        case DEBUFF_ENERGY_REGENE_DOWN: status.energyRegene -= buff.value; break;

        //=====シールド強化=====
        case BUFF_SHIELD_BOOST_UP: status.shieldBoost += buff.value; break;
        case DEBUFF_SHIELD_BOOST_DOWN: status.shieldBoost -= buff.value; break;

        //=====撃破特効=====
        case BUFF_BREAK_EFFECT_UP: status.breakEff += buff.value; break;
        case DEBUFF_BREAK_EFFECT_DOWN: status.breakEff -= buff.value; break;

        //=====属性与ダメージ=====
        case BUFF_PHYSICAL_DMG_UP: status.physical_DMG_Boost += buff.value; break;
        case BUFF_FIRE_DMG_UP: status.fire_DMG_Boost += buff.value; break;
        case BUFF_ICE_DMG_UP: status.ice_DMG_Boost += buff.value; break;
        case BUFF_LIGHTNING_DMG_UP: status.lightning_DMG_Boost += buff.value; break;
        case BUFF_WIND_DMG_UP: status.wind_DMG_Boost += buff.value; break;
        case BUFF_QUANTUM_DMG_UP: status.quantum_DMG_Boost += buff.value; break;
        case BUFF_IMAGINARY_DMG_UP: status.imaginary_DMG_Boost += buff.value; break;
        case BUFF_ALL_ELEMENT_DMG_UP:
            status.physical_DMG_Boost += buff.value;
            status.fire_DMG_Boost += buff.value;
            status.ice_DMG_Boost += buff.value;
            status.lightning_DMG_Boost += buff.value;
            status.wind_DMG_Boost += buff.value;
            status.quantum_DMG_Boost += buff.value;
            status.imaginary_DMG_Boost += buff.value;
            break;  
        case DEBUFF_PHYSICAL_DMG_DOWN: status.physical_DMG_Boost -= buff.value; break;
        case DEBUFF_FIRE_DMG_DOWN: status.fire_DMG_Boost -= buff.value; break;
        case DEBUFF_ICE_DMG_DOWN: status.ice_DMG_Boost -= buff.value; break;
        case DEBUFF_LIGHTNING_DMG_DOWN: status.lightning_DMG_Boost -= buff.value; break;
        case DEBUFF_WIND_DMG_DOWN: status.wind_DMG_Boost -= buff.value; break;
        case DEBUFF_QUANTUM_DMG_DOWN: status.quantum_DMG_Boost -= buff.value; break;
        case DEBUFF_IMAGINARY_DMG_DOWN: status.imaginary_DMG_Boost -= buff.value; break;
        case DEBUFF_ALL_ELEMENT_DMG_DOWN:
            status.physical_DMG_Boost -= buff.value;
            status.fire_DMG_Boost -= buff.value;
            status.ice_DMG_Boost -= buff.value;
            status.lightning_DMG_Boost -= buff.value;
            status.wind_DMG_Boost -= buff.value;
            status.quantum_DMG_Boost -= buff.value;
            status.imaginary_DMG_Boost -= buff.value;
            break;
        //=====その他の与ダメージ=====
        case BUFF_BASIC_DMG_UP: status.basic_DMG_Boost += buff.value; break;
        case BUFF_SKILL_DMG_UP: status.skill_DMG_Boost += buff.value; break;
        case BUFF_ULT_DMG_UP: status.ult_DMG_Boost += buff.value; break;
        case BUFF_FOLLOW_DMG_UP: status.follow_DMG_Boost += buff.value; break;
        case BUFF_DOT_DMG_UP: status.dot_DMG_Boost += buff.value; break;
        case BUFF_ADDITIONAL_DMG_UP: status.additional_DMG_Boost += buff.value; break;
        case BUFF_ALL_DMG_UP:
            status.basic_DMG_Boost += buff.value;
            status.skill_DMG_Boost += buff.value;
            status.ult_DMG_Boost += buff.value; 
            status.follow_DMG_Boost += buff.value;
            status.dot_DMG_Boost += buff.value;
            status.additional_DMG_Boost += buff.value;
            break;
        case DEBUFF_BASIC_DMG_DOWN: status.basic_DMG_Boost -= buff.value; break;
        case DEBUFF_SKILL_DMG_DOWN: status.skill_DMG_Boost -= buff.value; break;
        case DEBUFF_ULT_DMG_DOWN: status.ult_DMG_Boost -= buff.value; break;
        case DEBUFF_FOLLOW_DMG_DOWN: status.follow_DMG_Boost -= buff.value; break;
        case DEBUFF_DOT_DMG_DOWN: status.dot_DMG_Boost -= buff.value; break;
        case DEBUFF_ADDITIONAL_DMG_DOWN: status.additional_DMG_Boost -= buff.value; break;
        case DEBUFF_ALL_DMG_DOWN:
            status.basic_DMG_Boost -= buff.value;
            status.skill_DMG_Boost -= buff.value;
            status.ult_DMG_Boost -= buff.value; 
            status.follow_DMG_Boost -= buff.value;
            status.dot_DMG_Boost -= buff.value;
            status.additional_DMG_Boost -= buff.value;
            break;

        //=====防御関連=====
        case BUFF_DEF_IGNORE_UP: status.def_Ignore += buff.value; break;

        //=====属性耐性貫通=====
        case BUFF_PHYSICAL_RES: status.physical_RES += buff.value; break;
        case BUFF_FIRE_RES: status.fire_RES += buff.value; break;
        case BUFF_ICE_RES: status.ice_RES += buff.value; break;
        case BUFF_LIGHTNING_RES: status.lightning_RES += buff.value; break;
        case BUFF_WIND_RES: status.wind_RES += buff.value; break;
        case BUFF_QUANTUM_RES: status.quantum_RES += buff.value; break;
        case BUFF_IMAGINARY_RES: status.imaginary_RES += buff.value; break;
        case DEBUFF_PHYSICAL_RES_DOWN: status.physical_RES -= buff.value; break;
        case DEBUFF_FIRE_RES_DOWN: status.fire_RES -= buff.value; break;
        case DEBUFF_ICE_RES_DOWN: status.ice_RES -= buff.value; break;
        case DEBUFF_LIGHTNING_RES_DOWN: status.lightning_RES -= buff.value; break;
        case DEBUFF_WIND_RES_DOWN: status.wind_RES -= buff.value; break;
        case DEBUFF_QUANTUM_RES_DOWN: status.quantum_RES -= buff.value; break;
        case DEBUFF_IMAGINARY_RES_DOWN: status.imaginary_RES -= buff.value; break;

        //=====属性耐性=====
        case BUFF_PHYSICAL_RES_PEN_UP: status.physical_RES_PEN += buff.value; break;
        case BUFF_FIRE_RES_PEN_UP: status.fire_RES_PEN += buff.value; break;
        case BUFF_ICE_RES_PEN_UP: status.ice_RES_PEN += buff.value; break;
        case BUFF_LIGHTNING_RES_PEN_UP: status.lightning_RES_PEN += buff.value; break;
        case BUFF_WIND_RES_PEN_UP: status.wind_RES_PEN += buff.value; break;
        case BUFF_QUANTUM_RES_PEN_UP: status.quantum_RES_PEN += buff.value; break;
        case BUFF_IMAGINARY_RES_PEN_UP: status.imaginary_RES_PEN += buff.value; break;
        case DEBUFF_PHYSICAL_RES_PEN_DOWN: status.physical_RES_PEN -= buff.value; break;
        case DEBUFF_FIRE_RES_PEN_DOWN: status.fire_RES_PEN -= buff.value; break;
        case DEBUFF_ICE_RES_PEN_DOWN: status.ice_RES_PEN -= buff.value; break;
        case DEBUFF_LIGHTNING_RES_PEN_DOWN: status.lightning_RES_PEN -= buff.value; break;
        case DEBUFF_WIND_RES_PEN_DOWN: status.wind_RES_PEN -= buff.value; break;
        case DEBUFF_QUANTUM_RES_PEN_DOWN: status.quantum_RES_PEN -= buff.value; break;
        case DEBUFF_IMAGINARY_RES_PEN_DOWN: status.imaginary_RES_PEN -= buff.value; break;

        //=====属性被ダメージ=====
        case BUFF_PHYSICAL_DMG_TAKEN_UP: status.physical_DMG_Taken += buff.value; break;
        case BUFF_FIRE_DMG_TAKEN_UP: status.fire_DMG_Taken += buff.value; break;
        case BUFF_ICE_DMG_TAKEN_UP: status.ice_DMG_Taken += buff.value; break;
        case BUFF_LIGHTNING_DMG_TAKEN_UP: status.lightning_DMG_Taken += buff.value; break;
        case BUFF_WIND_DMG_TAKEN_UP: status.wind_DMG_Taken += buff.value; break;
        case BUFF_QUANTUM_DMG_TAKEN_UP: status.quantum_DMG_Taken += buff.value; break;
        case BUFF_IMAGINARY_DMG_TAKEN_UP: status.imaginary_DMG_Taken += buff.value; break;
        case DEBUFF_PHYSICAL_DMG_TAKEN_DOWN: status.physical_DMG_Taken -= buff.value; break;
        case DEBUFF_FIRE_DMG_TAKEN_DOWN: status.fire_DMG_Taken -= buff.value; break;
        case DEBUFF_ICE_DMG_TAKEN_DOWN: status.ice_DMG_Taken -= buff.value; break;
        case DEBUFF_LIGHTNING_DMG_TAKEN_DOWN: status.lightning_DMG_Taken -= buff.value; break;
        case DEBUFF_WIND_DMG_TAKEN_DOWN: status.wind_DMG_Taken -= buff.value; break;
        case DEBUFF_QUANTUM_DMG_TAKEN_DOWN: status.quantum_DMG_Taken -= buff.value; break;
        case DEBUFF_IMAGINARY_DMG_TAKEN_DOWN: status.imaginary_DMG_Taken -= buff.value; break;

        //=====その他の被ダメージ=====
        case BUFF_BASIC_DMG_TAKEN_UP: status.basic_DMG_Taken += buff.value; break;
        case BUFF_SKILL_DMG_TAKEN_UP: status.skill_DMG_Taken += buff.value; break;
        case BUFF_ULT_DMG_TAKEN_UP: status.ult_DMG_Taken += buff.value; break;
        case BUFF_FOLLOW_DMG_TAKEN_UP: status.follow_DMG_Taken += buff.value; break;
        case BUFF_DOT_DMG_TAKEN_UP: status.dot_DMG_Taken += buff.value; break;
        case BUFF_ADDITIONAL_DMG_TAKEN_UP: status.additional_DMG_Taken += buff.value; break;
        case BUFF_ALL_DMG_TAKEN_UP: 
            status.basic_DMG_Taken += buff.value;
            status.skill_DMG_Taken += buff.value;
            status.ult_DMG_Taken += buff.value;
            status.follow_DMG_Taken += buff.value;
            status.dot_DMG_Taken += buff.value;
            status.additional_DMG_Taken += buff.value;
            break;
        case DEBUFF_BASIC_DMG_TAKEN_DOWN: status.basic_DMG_Taken -= buff.value; break;
        case DEBUFF_SKILL_DMG_TAKEN_DOWN: status.skill_DMG_Taken -= buff.value; break;
        case DEBUFF_ULT_DMG_TAKEN_DOWN: status.ult_DMG_Taken -= buff.value; break;
        case DEBUFF_FOLLOW_DMG_TAKEN_DOWN: status.follow_DMG_Taken -= buff.value; break;
        case DEBUFF_DOT_DMG_TAKEN_DOWN: status.dot_DMG_Taken -= buff.value; break;
        case DEBUFF_ADDITIONAL_DMG_TAKEN_DOWN: status.additional_DMG_Taken -= buff.value; break;
        case DEBUFF_ALL_DMG_TAKEN_DOWN:
            status.basic_DMG_Taken -= buff.value;
            status.skill_DMG_Taken -= buff.value;
            status.ult_DMG_Taken -= buff.value;
            status.follow_DMG_Taken -= buff.value;
            status.dot_DMG_Taken -= buff.value;
            status.additional_DMG_Taken -= buff.value;
            break;

        //=====ダメージ軽減=====
        case BUFF_DMG_MIGRATION_UP: status.dmg_Migration += buff.value; break;

        //=====アグロ・ヘイト=====
        case BUFF_AGGRO_UP: status.AggroModifier += buff.value; break;
        case DEBUFF_AGGRO_DOWN: status.AggroModifier -= buff.value; break;

        default: break;
    }
}

// バフ効果をstatusから取り除く
void Base::removeBuffEffect(const BuffEntry& buff){
    switch(buff.type){
       //======基礎ステータス======
       //割合
        case BUFF_HP_UP: status.hpBoost -= buff.value; break;
        case BUFF_ATK_UP: status.atkBoost -= buff.value; break;
        case BUFF_DEF_UP: status.defBoost -= buff.value; break;
        case BUFF_SPD_UP: status.spdBoost -= buff.value; break;
        case DEBUFF_HP_DOWN: status.hpBoost += buff.value; break;
        case DEBUFF_ATK_DOWN: status.atkBoost += buff.value; break;
        case DEBUFF_DEF_DOWN: status.defBoost += buff.value; break;
        case DEBUFF_SPD_DOWN: status.spdBoost += buff.value; break;
        //実数値(valueがfloatのためstatic_castでintに変換)
        case BUFF_HP_VALUE_UP: status.hpValue -= static_cast<int>(buff.value); break;
        case BUFF_ATK_VALUE_UP: status.AtkValue -= static_cast<int>(buff.value); break;
        case BUFF_DEF_VALUE_UP: status.defValue -= static_cast<int>(buff.value); break;
        case BUFF_SPD_VALUE_UP: status.spdValue -= static_cast<int>(buff.value); break;
        case DEBUFF_HP_VALUE_DOWN: status.hpValue += static_cast<int>(buff.value); break;
        case DEBUFF_ATK_VALUE_DOWN: status.AtkValue += static_cast<int>(buff.value); break;
        case DEBUFF_DEF_VALUE_DOWN: status.defValue += static_cast<int>(buff.value); break;
        case DEBUFF_SPD_VALUE_DOWN: status.spdValue += static_cast<int>(buff.value); break;

        //=======会心============
        case BUFF_CRIT_RATE_UP: status.critRate -= buff.value; break;
        case BUFF_CRIT_DMG_UP: status.CritDmg -= buff.value; break;
        case DEBUFF_CRIT_RATE_DOWN: status.critRate += buff.value; break;
        case DEBUFF_CRIT_DMG_DOWN: status.CritDmg += buff.value; break;

        //======効果命中・抵抗======
        case BUFF_EFFECT_HIT_UP: status.EffectHit -= buff.value; break;
        case BUFF_EFFECT_RES_UP: status.effectRes -= buff.value; break;
        case DEBUFF_EFFECT_HIT_DOWN: status.EffectHit += buff.value; break;
        case DEBUFF_EFFECT_RES_DOWN: status.effectRes += buff.value; break;

        case BUFF_BLEED_RES: status.bleed_RES -= buff.value; break;
        case DEBUFF_BLEED_RES: status.bleed_RES += buff.value; break;
        case BUFF_BURN_RES: status.burn_RES -= buff.value; break;
        case DEBUFF_BURN_RES: status.burn_RES += buff.value; break;
        case BUFF_FROZEN_RES: status.frozen_RES -= buff.value; break;
        case DEBUFF_FROZEN_RES: status.frozen_RES += buff.value; break;
        case BUFF_SHOCK_RES: status.shock_RES -= buff.value; break;
        case DEBUFF_SHOCK_RES: status.shock_RES += buff.value; break;
        case BUFF_WIND_SHEER_RES: status.windShear_RES -= buff.value; break;
        case DEBUFF_WIND_SHEER_RES: status.windShear_RES += buff.value; break;
        case BUFF_ENTANGLEMENT_RES: status.entanglement_RES -= buff.value; break;
        case DEBUFF_ENTANGLEMENT_RES: status.entanglement_RES += buff.value; break;
        case BUFF_IMPRISONMENT_RES: status.imprisonment_RES -= buff.value; break;
        case DEBUFF_IMPRISONMENT_RES: status.imprisonment_RES += buff.value; break;
        case BUFF_CONTROL_EFFECTS_RES: status.controlEffects_RES -= buff.value; break;
        case DEBUFF_CONTROL_EFFECTS_RES: status.controlEffects_RES += buff.value; break;

        //=====治癒量=====
        case BUFF_HEALING_RATE_UP: status.outGoingHealingBoost -= buff.value; break;
        case DEBUFF_HEALING_RATE_DOWN: status.outGoingHealingBoost += buff.value; break;
        case BUFF_INCOMING_HEALING_UP: status.inComingHealingBoost -= buff.value; break;
        case DEBUFF_INCOMING_HEALING_DOWN: status.inComingHealingReduction -= buff.value; break;

        //=====EP回復効率=====
        case BUFF_ENERGY_REGENE_UP: status.energyRegene -= buff.value; break;
        case DEBUFF_ENERGY_REGENE_DOWN: status.energyRegene += buff.value; break;

        //=====シールド強化=====
        case BUFF_SHIELD_BOOST_UP: status.shieldBoost -= buff.value; break;
        case DEBUFF_SHIELD_BOOST_DOWN: status.shieldBoost += buff.value; break;

        //=====撃破特効=====
        case BUFF_BREAK_EFFECT_UP: status.breakEff -= buff.value; break;
        case DEBUFF_BREAK_EFFECT_DOWN: status.breakEff += buff.value; break;

        //=====属性与ダメージ=====
        case BUFF_PHYSICAL_DMG_UP: status.physical_DMG_Boost -= buff.value; break;
        case BUFF_FIRE_DMG_UP: status.fire_DMG_Boost -= buff.value; break;
        case BUFF_ICE_DMG_UP: status.ice_DMG_Boost -= buff.value; break;
        case BUFF_LIGHTNING_DMG_UP: status.lightning_DMG_Boost -= buff.value; break;
        case BUFF_WIND_DMG_UP: status.wind_DMG_Boost -= buff.value; break;
        case BUFF_QUANTUM_DMG_UP: status.quantum_DMG_Boost -= buff.value; break;
        case BUFF_IMAGINARY_DMG_UP: status.imaginary_DMG_Boost -= buff.value; break;
        case BUFF_ALL_ELEMENT_DMG_UP:
            status.physical_DMG_Boost -= buff.value;
            status.fire_DMG_Boost -= buff.value;
            status.ice_DMG_Boost -= buff.value;
            status.lightning_DMG_Boost -= buff.value;
            status.wind_DMG_Boost -= buff.value;
            status.quantum_DMG_Boost -= buff.value;
            status.imaginary_DMG_Boost -= buff.value;
            break;
        case DEBUFF_PHYSICAL_DMG_DOWN: status.physical_DMG_Boost += buff.value; break;
        case DEBUFF_FIRE_DMG_DOWN: status.fire_DMG_Boost += buff.value; break;
        case DEBUFF_ICE_DMG_DOWN: status.ice_DMG_Boost += buff.value; break;
        case DEBUFF_LIGHTNING_DMG_DOWN: status.lightning_DMG_Boost += buff.value; break;
        case DEBUFF_WIND_DMG_DOWN: status.wind_DMG_Boost += buff.value; break;
        case DEBUFF_QUANTUM_DMG_DOWN: status.quantum_DMG_Boost += buff.value; break;
        case DEBUFF_IMAGINARY_DMG_DOWN: status.imaginary_DMG_Boost += buff.value; break;
        case DEBUFF_ALL_ELEMENT_DMG_DOWN:
            status.physical_DMG_Boost += buff.value;
            status.fire_DMG_Boost += buff.value;
            status.ice_DMG_Boost += buff.value;
            status.lightning_DMG_Boost += buff.value;
            status.wind_DMG_Boost += buff.value;
            status.quantum_DMG_Boost += buff.value;
            status.imaginary_DMG_Boost += buff.value;
            break;
        //=====その他の与ダメージ=====
        case BUFF_BASIC_DMG_UP: status.basic_DMG_Boost -= buff.value; break;
        case BUFF_SKILL_DMG_UP: status.skill_DMG_Boost -= buff.value; break;
        case BUFF_ULT_DMG_UP: status.ult_DMG_Boost -= buff.value; break;
        case BUFF_FOLLOW_DMG_UP: status.follow_DMG_Boost -= buff.value; break;
        case BUFF_DOT_DMG_UP: status.dot_DMG_Boost -= buff.value; break;
        case BUFF_ADDITIONAL_DMG_UP: status.additional_DMG_Boost -= buff.value; break;
        case BUFF_ALL_DMG_UP:
            status.basic_DMG_Boost -= buff.value;
            status.skill_DMG_Boost -= buff.value;
            status.ult_DMG_Boost -= buff.value; 
            status.follow_DMG_Boost -= buff.value;
            status.dot_DMG_Boost -= buff.value;
            status.additional_DMG_Boost -= buff.value;
            break;
        case DEBUFF_BASIC_DMG_DOWN: status.basic_DMG_Boost += buff.value; break;
        case DEBUFF_SKILL_DMG_DOWN: status.skill_DMG_Boost += buff.value; break;
        case DEBUFF_ULT_DMG_DOWN: status.ult_DMG_Boost += buff.value; break;
        case DEBUFF_FOLLOW_DMG_DOWN: status.follow_DMG_Boost += buff.value; break;
        case DEBUFF_DOT_DMG_DOWN: status.dot_DMG_Boost += buff.value; break;
        case DEBUFF_ADDITIONAL_DMG_DOWN: status.additional_DMG_Boost += buff.value; break;
        case DEBUFF_ALL_DMG_DOWN:
            status.basic_DMG_Boost += buff.value;
            status.skill_DMG_Boost += buff.value;
            status.ult_DMG_Boost += buff.value; 
            status.follow_DMG_Boost += buff.value;
            status.dot_DMG_Boost += buff.value;
            status.additional_DMG_Boost += buff.value;
            break;

        //=====防御関連=====
        case BUFF_DEF_IGNORE_UP: status.def_Ignore -= buff.value; break;

        //=====属性耐性貫通=====
        case BUFF_PHYSICAL_RES: status.physical_RES -= buff.value; break;
        case BUFF_FIRE_RES: status.fire_RES -= buff.value; break;
        case BUFF_ICE_RES: status.ice_RES -= buff.value; break;
        case BUFF_LIGHTNING_RES: status.lightning_RES -= buff.value; break;
        case BUFF_WIND_RES: status.wind_RES -= buff.value; break;
        case BUFF_QUANTUM_RES: status.quantum_RES -= buff.value; break;
        case BUFF_IMAGINARY_RES: status.imaginary_RES -= buff.value; break;
        case DEBUFF_PHYSICAL_RES_DOWN: status.physical_RES += buff.value; break;
        case DEBUFF_FIRE_RES_DOWN: status.fire_RES += buff.value; break;
        case DEBUFF_ICE_RES_DOWN: status.ice_RES += buff.value; break;
        case DEBUFF_LIGHTNING_RES_DOWN: status.lightning_RES += buff.value; break;
        case DEBUFF_WIND_RES_DOWN: status.wind_RES += buff.value; break;
        case DEBUFF_QUANTUM_RES_DOWN: status.quantum_RES += buff.value; break;
        case DEBUFF_IMAGINARY_RES_DOWN: status.imaginary_RES += buff.value; break;

        //=====属性耐性=====
        case BUFF_PHYSICAL_RES_PEN_UP: status.physical_RES_PEN -= buff.value; break;
        case BUFF_FIRE_RES_PEN_UP: status.fire_RES_PEN -= buff.value; break;
        case BUFF_ICE_RES_PEN_UP: status.ice_RES_PEN -= buff.value; break;
        case BUFF_LIGHTNING_RES_PEN_UP: status.lightning_RES_PEN -= buff.value; break;
        case BUFF_WIND_RES_PEN_UP: status.wind_RES_PEN -= buff.value; break;
        case BUFF_QUANTUM_RES_PEN_UP: status.quantum_RES_PEN -= buff.value; break;
        case BUFF_IMAGINARY_RES_PEN_UP: status.imaginary_RES_PEN -= buff.value; break;
        case DEBUFF_PHYSICAL_RES_PEN_DOWN: status.physical_RES_PEN += buff.value; break;
        case DEBUFF_FIRE_RES_PEN_DOWN: status.fire_RES_PEN += buff.value; break;
        case DEBUFF_ICE_RES_PEN_DOWN: status.ice_RES_PEN += buff.value; break;
        case DEBUFF_LIGHTNING_RES_PEN_DOWN: status.lightning_RES_PEN += buff.value; break;
        case DEBUFF_WIND_RES_PEN_DOWN: status.wind_RES_PEN += buff.value; break;
        case DEBUFF_QUANTUM_RES_PEN_DOWN: status.quantum_RES_PEN += buff.value; break;
        case DEBUFF_IMAGINARY_RES_PEN_DOWN: status.imaginary_RES_PEN += buff.value; break;

        //=====属性被ダメージ=====
        case BUFF_PHYSICAL_DMG_TAKEN_UP: status.physical_DMG_Taken -= buff.value; break;
        case BUFF_FIRE_DMG_TAKEN_UP: status.fire_DMG_Taken -= buff.value; break;
        case BUFF_ICE_DMG_TAKEN_UP: status.ice_DMG_Taken -= buff.value; break;
        case BUFF_LIGHTNING_DMG_TAKEN_UP: status.lightning_DMG_Taken -= buff.value; break;
        case BUFF_WIND_DMG_TAKEN_UP: status.wind_DMG_Taken -= buff.value; break;
        case BUFF_QUANTUM_DMG_TAKEN_UP: status.quantum_DMG_Taken -= buff.value; break;
        case BUFF_IMAGINARY_DMG_TAKEN_UP: status.imaginary_DMG_Taken -= buff.value; break;
        case DEBUFF_PHYSICAL_DMG_TAKEN_DOWN: status.physical_DMG_Taken += buff.value; break;
        case DEBUFF_FIRE_DMG_TAKEN_DOWN: status.fire_DMG_Taken += buff.value; break;
        case DEBUFF_ICE_DMG_TAKEN_DOWN: status.ice_DMG_Taken += buff.value; break;
        case DEBUFF_LIGHTNING_DMG_TAKEN_DOWN: status.lightning_DMG_Taken += buff.value; break;
        case DEBUFF_WIND_DMG_TAKEN_DOWN: status.wind_DMG_Taken += buff.value; break;
        case DEBUFF_QUANTUM_DMG_TAKEN_DOWN: status.quantum_DMG_Taken += buff.value; break;
        case DEBUFF_IMAGINARY_DMG_TAKEN_DOWN: status.imaginary_DMG_Taken += buff.value; break;

        //=====その他の被ダメージ=====
        case BUFF_BASIC_DMG_TAKEN_UP: status.basic_DMG_Taken -= buff.value; break;
        case BUFF_SKILL_DMG_TAKEN_UP: status.skill_DMG_Taken -= buff.value; break;
        case BUFF_ULT_DMG_TAKEN_UP: status.ult_DMG_Taken -= buff.value; break;
        case BUFF_FOLLOW_DMG_TAKEN_UP: status.follow_DMG_Taken -= buff.value; break;
        case BUFF_DOT_DMG_TAKEN_UP: status.dot_DMG_Taken -= buff.value; break;
        case BUFF_ADDITIONAL_DMG_TAKEN_UP: status.additional_DMG_Taken -= buff.value; break;
        case BUFF_ALL_DMG_TAKEN_UP:
            status.basic_DMG_Taken -= buff.value;
            status.skill_DMG_Taken -= buff.value;
            status.ult_DMG_Taken -= buff.value;
            status.follow_DMG_Taken -= buff.value;
            status.dot_DMG_Taken -= buff.value;
            status.additional_DMG_Taken -= buff.value;
            break;
        case DEBUFF_BASIC_DMG_TAKEN_DOWN: status.basic_DMG_Taken += buff.value; break;
        case DEBUFF_SKILL_DMG_TAKEN_DOWN: status.skill_DMG_Taken += buff.value; break;
        case DEBUFF_ULT_DMG_TAKEN_DOWN: status.ult_DMG_Taken += buff.value; break;
        case DEBUFF_FOLLOW_DMG_TAKEN_DOWN: status.follow_DMG_Taken += buff.value; break;
        case DEBUFF_DOT_DMG_TAKEN_DOWN: status.dot_DMG_Taken += buff.value; break;
        case DEBUFF_ADDITIONAL_DMG_TAKEN_DOWN: status.additional_DMG_Taken += buff.value; break;
        case DEBUFF_ALL_DMG_TAKEN_DOWN:
            status.basic_DMG_Taken += buff.value;
            status.skill_DMG_Taken += buff.value;
            status.ult_DMG_Taken += buff.value;
            status.follow_DMG_Taken += buff.value;
            status.dot_DMG_Taken += buff.value;
            status.additional_DMG_Taken += buff.value;
            break;

        //=====ダメージ軽減=====
        case BUFF_DMG_MIGRATION_UP: status.dmg_Migration -= buff.value; break;

        //=====アグロ・ヘイト=====
        case BUFF_AGGRO_UP: status.AggroModifier -= buff.value; break;
        case DEBUFF_AGGRO_DOWN: status.AggroModifier += buff.value; break;
        
        default: break;
    }
}


void Base::extendBuffDuration(BuffId buffid, int duration){
    for(auto& buff : buffs){
        if(buff.buffId == buffid){
            buff.duration += duration;
        }
    }
}

bool Base::isBuffIdActive(BuffId buffid) const {
    for(const auto& buff : buffs){
        if(buff.buffId == buffid) return true;
    }
    return false;
}

bool Base::isBuffTypeActive(BuffType type) const {
    for(const auto& buff : buffs){
        if(buff.type == type) return true;
    }
    return false;
}


bool Base::isBuffActive() const {
    for(const auto& b : buffs){
        if(b.either == BUFF) return true;
    }
    return false;
}

bool Base::isDebuffActive() const {
    for(const auto& b : buffs){
        if(b.either == DEBUFF) return true;
    }
    return false;
}

bool Base::hasBuffStack(BuffId buffid)const {  
    for(const auto& buff : buffs){
        if(buff.buffId == buffid && buff.stack > 0){
            return true;
        }
    }
    return false;
}

bool Base::hasBuffToCharacter(BuffId buffid, const Character& character)const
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

bool Base::hasBuffToEnemy(BuffId buffid, const Enemy& enemy) const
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

BuffEntry* Base::getCharacterBuff(BuffId buffid) {
    for(auto& buff : buffs){
        if(buff.buffId == buffid){
            return &buff;
        }
    }
    return nullptr;
}

BuffEntry* Base::getEnemyBuff(BuffId buffid, Enemy* enemy){
    for(auto& buff : enemy->buffs){
        if(buff.buffId == buffid){
            return &buff;
        }
    }
    return nullptr;
}

bool Base::isFrozen() const {
    for(const auto& buff : buffs){
        if(buff.type == DEBUFF_FROZEN) return true;
    }
    return false;
}

bool Base::isImprisoned() const {
    for(const auto& buff : buffs){
        if(buff.type == DEBUFF_IMPRISMONMENT) return true;
    }
    return false;
}

//同じバフを上書きする
void Base::removeBuffByBuffId(BuffId buffid)
{
    // 同じbuffIdのバフだけ効果を除去
    for(auto& buff : buffs)
    {
        if(buff.buffId == buffid)
        {
            removeBuffEffect(buff);
        }
    }
    printf("[Base::removeBuffByBuffId]\n");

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


void Base::removeBuffByEnemySourceId(CharacterID id, Unit_ID enemy_id)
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

int Base::countBuffs() const {
    int count = 0;
    for(const auto& buff : buffs){
        if(buff.either == BUFF){
            count++;
        }
    }
    return count;
}

int Base::countDebuffs() const {
    int count = 0;
    for(const auto& buff : buffs){
        if(buff.either == DEBUFF){
            count++;
        }
    }
    return count;
}
