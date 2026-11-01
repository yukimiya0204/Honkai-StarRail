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
    status.AddedAtk = (status.Atk * status.AtkBoost) + status.AtkValue;//ゲーム中の攻撃力増加分
    status.RealAtk  = status.Atk + status.AddedAtk;//ゲーム中の攻撃力合計
    }else{
    status.AddedAtkNotGame = status.AtkValue + (status.Atk * status.AtkBoost);//ゲーム中の攻撃力増加分
    status.RealAtk  = status.Atk + status.AddedAtkNotGame;//ゲーム中の攻撃力合計
    }
}


void Base::Status_Def_calc(bool isGame) {
    if (isGame) {
        status.AddedDef = (status.Def * status.DefBoost) + status.DefValue; // ゲーム中の防御力増加分
        status.RealDef = status.Def + status.AddedDef;                  // ゲーム中の防御力合計
    } else {
        status.AddedDefNotGame = status.DefValue + (status.Def * status.DefBoost);    // ゲーム外での防御力増加分
        status.RealDef = status.Def + status.AddedDefNotGame;          // ゲーム外での防御力合計
    }
}

//
void Base::Status_Hp_calc(bool isGame) {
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

void Base::Status_Spd_calc(bool isGame) {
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
        //=====デバフ付与耐性=====
        case BUFF_BLEED_RES: status.Bleed_RES += buff.value; break;
        case DEBUFF_BLEED_RES: status.Bleed_RES -= buff.value; break;
        case BUFF_BURN_RES: status.Burn_RES += buff.value; break;
        case DEBUFF_BURN_RES: status.Burn_RES -= buff.value; break;
        case BUFF_FROZEN_RES: status.Frozen_RES += buff.value; break;
        case DEBUFF_FROZEN_RES: status.Frozen_RES -= buff.value; break;
        case BUFF_SHOCK_RES: status.Shock_RES += buff.value; break;
        case DEBUFF_SHOCK_RES: status.Shock_RES -= buff.value; break;
        case BUFF_WIND_SHEER_RES: status.WindShear_RES += buff.value; break;
        case DEBUFF_WIND_SHEER_RES: status.WindShear_RES -= buff.value; break;
        case BUFF_ENTANGLEMENT_RES: status.Entanglement_RES += buff.value; break;
        case DEBUFF_ENTANGLEMENT_RES: status.Entanglement_RES -= buff.value; break;
        case BUFF_IMPRISONMENT_RES: status.Imprisonment_RES += buff.value; break;
        case DEBUFF_IMPRISONMENT_RES: status.Imprisonment_RES -= buff.value; break;
        case BUFF_CONTROL_EFFECTS_RES: status.ControlEffects_RES += buff.value; break;
        case DEBUFF_CONTROL_EFFECTS_RES: status.ControlEffects_RES -= buff.value; break;

        //=====治癒量=====
        case BUFF_HEALING_RATE_UP: status.outGoingHealingBoost += buff.value; break;
        case DEBUFF_HEALING_RATE_DOWN: status.outGoingHealingBoost -= buff.value; break;
        case BUFF_INCOMING_HEALING_UP: status.inComingHealingBoost += buff.value; break;
        case DEBUFF_INCOMING_HEALING_DOWN: status.inComingHealingReduction += buff.value; break;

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
void Base::removeBuffEffect(const BuffEntry& buff){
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

        case BUFF_BLEED_RES: status.Bleed_RES -= buff.value; break;
        case DEBUFF_BLEED_RES: status.Bleed_RES += buff.value; break;
        case BUFF_BURN_RES: status.Burn_RES -= buff.value; break;
        case DEBUFF_BURN_RES: status.Burn_RES += buff.value; break;
        case BUFF_FROZEN_RES: status.Frozen_RES -= buff.value; break;
        case DEBUFF_FROZEN_RES: status.Frozen_RES += buff.value; break;
        case BUFF_SHOCK_RES: status.Shock_RES -= buff.value; break;
        case DEBUFF_SHOCK_RES: status.Shock_RES += buff.value; break;
        case BUFF_WIND_SHEER_RES: status.WindShear_RES -= buff.value; break;
        case DEBUFF_WIND_SHEER_RES: status.WindShear_RES += buff.value; break;
        case BUFF_ENTANGLEMENT_RES: status.Entanglement_RES -= buff.value; break;
        case DEBUFF_ENTANGLEMENT_RES: status.Entanglement_RES += buff.value; break;
        case BUFF_IMPRISONMENT_RES: status.Imprisonment_RES -= buff.value; break;
        case DEBUFF_IMPRISONMENT_RES: status.Imprisonment_RES += buff.value; break;
        case BUFF_CONTROL_EFFECTS_RES: status.ControlEffects_RES -= buff.value; break;
        case DEBUFF_CONTROL_EFFECTS_RES: status.ControlEffects_RES += buff.value; break;

        //=====治癒量=====
        case BUFF_HEALING_RATE_UP: status.outGoingHealingBoost -= buff.value; break;
        case DEBUFF_HEALING_RATE_DOWN: status.outGoingHealingBoost += buff.value; break;
        case BUFF_INCOMING_HEALING_UP: status.inComingHealingBoost -= buff.value; break;
        case DEBUFF_INCOMING_HEALING_DOWN: status.inComingHealingReduction -= buff.value; break;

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
