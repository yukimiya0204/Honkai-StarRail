#include <cstdio>
#include <cstdlib>

#include "Status.h"


Status Status_init(){
    Status s;

    s.name = "";
    
    s.hp = 0;
    s.CurrentHp = 0;
    s.MaxHp = 0;

    s.Atk = 0;
    s.Def = 0;
    s.spd = 0;

    s.addedHp = 0;
    s.addedAtk = 0;
    s.addedDef = 0;
    s.addedSpd = 0;

    s.addedHpNotGame = 0;
    s.addedAtkNotGame = 0;
    s.addedDefNotGame = 0;
    s.addedSpdNotGame = 0;

    s.addedHpGame = 0;
    s.addedAtkGame = 0;
    s.addedDefGame = 0;
    s.addedSpdGame = 0;

    

    s.realAtk = 0;
    s.realDef = 0;
    s.realSpd = 0;
    

    s.critRate   = 0.05f;
    s.CritDmg    = 0.50f;

    s.breakEff = 0.0f;
    s.outGoingHealingBoost = 0.0f;
    s.inComingHealingBoost = 0.0f;
    s.inComingHealingReduction = 0.0f;

    s.energyRegene = 1.0f;
    s.EffectHit = 0.0f;
    s.effectRes = 0.0f;
    s.bleed_RES = 0.0f;
    s.burn_RES = 0.0f;
    s.frozen_RES = 0.0f;
    s.shock_RES = 0.0f;
    s.windShear_RES = 0.0f;
    s.entanglement_RES = 0.0f;
    s.imprisonment_RES = 0.0f;
    s.controlEffects_RES = 0.0f;
    s.elation = 0.0f;
    //愉悦度

    s.atkBoost = 0.0f;
    s.AtkValue = 0;
    s.defBoost = 0.0f;
    s.defValue = 0; // 防御力の固定値加算分を初期化
    s.hpBoost = 0.0f;
    s.hpValue  = 0; // HPの固定値加算分を初期化
    s.spdBoost = 0.0f;
    s.spdValue = 0; // 速度の固定値加算分を初期化

    s.Toughness = 0.0f;
    s.MaxToughness = 0.0f;

    s.shield = 0.0f;
    s.maxShield = 0.0f;
    s.shieldBoost = 0.0f;

    s.Level = 0;
    s.basicTrajectory = 1;
    s.skillTrajectory = 1;
    s.ultTrajectory = 1;
    s.giftTrajectory = 1;
    s.skillTrajectory_Main = 1;
    s.skillTrajectory_Sub = 1;
    s.claraSkillSvargTrajectory = 10;
    s.claraUltDmgReduceTrajectory = 10;
    s.claraUltSvargTrajectory = 10;

    s.additionalAbility1_isOn = false;
    s.additionalAbility2_isOn = false;
    s.additionalAbility3_isOn = false;

    s.currentEP = 0.0f;
    s.ableEP = 0.0f;
    s.maxEP = 0.0f;
    //属性与ダメージ％
    s.fire_DMG_Boost = 0.0f;
    s.ice_DMG_Boost = 0.0f;
    s.lightning_DMG_Boost = 0.0f;
    s.wind_DMG_Boost = 0.0f;
    s.imaginary_DMG_Boost = 0.0f;
    s.quantum_DMG_Boost = 0.0f;
    s.physical_DMG_Boost = 0.0f;

    //与ダメージバフ％
    s.basic_DMG_Boost = 0.0f;
    s.skill_DMG_Boost = 0.0f;
    s.ult_DMG_Boost = 0.0f;
    s.follow_DMG_Boost = 0.0f;
    s.dot_DMG_Boost = 0.0f;
    s.additional_DMG_Boost = 0.0f;

    //防御無視
    s.def_Ignore = 0.0f;

    //属性耐性貫通％
    s.fire_RES = 0.0f;
    s.ice_RES = 0.0f;
    s.lightning_RES = 0.0f;
    s.wind_RES = 0.0f;
    s.imaginary_RES = 0.0f;
    s.quantum_RES = 0.0f;
    s.physical_RES = 0.0f;

    //属性耐性
    s.fire_RES_PEN = 0.0f;
    s.ice_RES_PEN = 0.0f;
    s.lightning_RES_PEN = 0.0f;
    s.wind_RES_PEN = 0.0f;
    s.imaginary_RES_PEN = 0.0f;
    s.quantum_RES_PEN = 0.0f;
    s.physical_RES_PEN = 0.0f;

     //属性被ダメージボーナス
    s.fire_DMG_Taken = 0.0f;
    s.ice_DMG_Taken = 0.0f;
    s.lightning_DMG_Taken = 0.0f;
    s.wind_DMG_Taken = 0.0f;
    s.imaginary_DMG_Taken = 0.0f;
    s.quantum_DMG_Taken = 0.0f;
    s.physical_DMG_Taken = 0.0f;
    //そのほかの被ダメージボーナス
    s.basic_DMG_Taken = 0.0f;
    s.skill_DMG_Taken = 0.0f;
    s.ult_DMG_Taken = 0.0f;
    s.follow_DMG_Taken = 0.0f;
    s.dot_DMG_Taken = 0.0f;
    s.additional_DMG_Taken = 0.0f;
    //ダメージ減少
    s.dmg_Migration = 0.0f;
    //弱体化
    s.weaken = 0.0f;

    //アグロ値（ヘイト値）
    s.BaseAggro = 0.0f;
    s.AggroModifier = 0.0f;

    return s;
}



Status Status_zero(void){
    Status s;
    s = Status_init();

    s.critRate = 0.0f;   // ← 0.05fではなく0.0f
    s.CritDmg  = 0.0f;   // ← 0.50fではなく0.0f
    s.energyRegene = 0.0f; // <-1.0fではなく0.0f 
    return s;
}


Status operator+(const Status& a, const Status& b){
    Status result = a;

    result.MaxHp = a.MaxHp + b.MaxHp;
    result.CurrentHp = a.CurrentHp + b.CurrentHp;
    result.Atk = a.Atk + b.Atk;
    result.Def = a.Def + b.Def;
    result.spd = a.spd + b.spd;
    result.CritDmg = a.CritDmg + b.CritDmg;
    result.critRate = a.critRate + b.critRate;

    result.breakEff = a.breakEff + b.breakEff;
    result.outGoingHealingBoost = a.outGoingHealingBoost + b.outGoingHealingBoost;
    result.inComingHealingBoost = a.inComingHealingBoost + b.inComingHealingBoost;
    result.inComingHealingReduction = a.inComingHealingReduction + b.inComingHealingReduction;
    result.energyRegene = a.energyRegene + b.energyRegene;
    result.EffectHit = a.EffectHit + b.EffectHit;
    result.effectRes = a.effectRes + b.effectRes;
    result.bleed_RES = a.bleed_RES + b.bleed_RES;
    result.burn_RES = a.burn_RES + b.burn_RES;
    result.frozen_RES = a.frozen_RES + b.frozen_RES;
    result.shock_RES = a.shock_RES + b.shock_RES;
    result.windShear_RES = a.windShear_RES + b.windShear_RES;
    result.entanglement_RES = a.entanglement_RES + b.entanglement_RES;
    result.imprisonment_RES = a.imprisonment_RES + b.imprisonment_RES;
    result.controlEffects_RES = a.controlEffects_RES + b.controlEffects_RES;
    
    
    result.elation = a.elation + b.elation;  //愉悦度

   
    result.shield = a.shield + b.shield;
    result.maxShield = a.maxShield + b.maxShield;
    result.shieldBoost = a.shieldBoost + b.shieldBoost;

    result.maxEP = a.maxEP + b.maxEP;
    result.currentEP = a.currentEP + b.currentEP;
    result.ableEP = a.ableEP + b.ableEP;

    result.hp = a.hp + b.hp;

    result.addedHp = a.addedHp + b.addedHp;
    result.addedAtk = a.addedAtk + b.addedAtk;
    result.addedDef = a.addedDef + b.addedDef;
    result.addedSpd = a.addedSpd + b.addedSpd;

    result.addedHpNotGame = a.addedHpNotGame + b.addedHpNotGame;
    result.addedAtkNotGame = a.addedAtkNotGame + b.addedAtkNotGame;
    result.addedDefNotGame = a.addedDefNotGame + b.addedDefNotGame;
    result.addedSpdNotGame = a.addedSpdNotGame + b.addedSpdNotGame;

    result.addedHpGame = a.addedHpGame + b.addedHpGame;
    result.addedAtkGame = a.addedAtkGame + b.addedAtkGame;
    result.addedDefGame = a.addedDefGame + b.addedDefGame;
    result.addedSpdGame = a.addedSpdGame + b.addedSpdGame;

    result.realAtk = a.realAtk + b.realAtk;
    result.realDef = a.realDef + b.realDef;
    result.realSpd = a.realSpd + b.realSpd;

    result.AtkValue = a.AtkValue + b.AtkValue;
    result.defValue = a.defValue + b.defValue;
    result.hpValue = a.hpValue + b.hpValue;
    result.spdValue = a.spdValue + b.spdValue;

    result.atkBoost = a.atkBoost + b.atkBoost;
    result.defBoost = a.defBoost + b.defBoost;
    result.hpBoost = a.hpBoost + b.hpBoost;
    result.spdBoost = a.spdBoost + b.spdBoost;

    result.Toughness = a.Toughness + b.Toughness;
    result.MaxToughness = a.MaxToughness + b.MaxToughness;
    result.fire_DMG_Boost = a.fire_DMG_Boost + b.fire_DMG_Boost;
    result.ice_DMG_Boost = a.ice_DMG_Boost + b.ice_DMG_Boost;
    result.lightning_DMG_Boost = a.lightning_DMG_Boost + b.lightning_DMG_Boost;
    result.wind_DMG_Boost = a.wind_DMG_Boost + b.wind_DMG_Boost;
    result.imaginary_DMG_Boost = a.imaginary_DMG_Boost + b.imaginary_DMG_Boost;
    result.quantum_DMG_Boost = a.quantum_DMG_Boost + b.quantum_DMG_Boost;
    result.physical_DMG_Boost = a.physical_DMG_Boost + b.physical_DMG_Boost;
    
    result.basic_DMG_Boost = a.basic_DMG_Boost + b.basic_DMG_Boost;
    result.skill_DMG_Boost = a.skill_DMG_Boost + b.skill_DMG_Boost;
    result.ult_DMG_Boost = a.ult_DMG_Boost + b.ult_DMG_Boost;
    result.follow_DMG_Boost = a.follow_DMG_Boost + b.follow_DMG_Boost;
    result.dot_DMG_Boost = a.dot_DMG_Boost + b.dot_DMG_Boost;
    result.additional_DMG_Boost = a.additional_DMG_Boost + b.additional_DMG_Boost;
    
    result.def_Ignore = a.def_Ignore + b.def_Ignore;

    result.fire_RES = a.fire_RES + b.fire_RES;
    result.ice_RES = a.ice_RES + b.ice_RES;
    result.lightning_RES = a.lightning_RES + b.lightning_RES;
    result.wind_RES = a.wind_RES + b.wind_RES;
    result.imaginary_RES = a.imaginary_RES + b.imaginary_RES;
    result.quantum_RES = a.quantum_RES + b.quantum_RES;
    result.physical_RES = a.physical_RES + b.physical_RES;

    result.fire_RES_PEN = a.fire_RES_PEN + b.fire_RES_PEN;
    result.ice_RES_PEN = a.ice_RES_PEN + b.ice_RES_PEN;
    result.lightning_RES_PEN = a.lightning_RES_PEN + b.lightning_RES_PEN;
    result.wind_RES_PEN = a.wind_RES_PEN + b.wind_RES_PEN;
    result.imaginary_RES_PEN = a.imaginary_RES_PEN + b.imaginary_RES_PEN;
    result.quantum_RES_PEN = a.quantum_RES_PEN + b.quantum_RES_PEN;
    result.physical_RES_PEN = a.physical_RES_PEN + b.physical_RES_PEN;

    result.fire_DMG_Taken = a.fire_DMG_Taken + b.fire_DMG_Taken;
    result.ice_DMG_Taken = a.ice_DMG_Taken + b.ice_DMG_Taken;
    result.lightning_DMG_Taken = a.lightning_DMG_Taken + b.lightning_DMG_Taken;
    result.wind_DMG_Taken = a.wind_DMG_Taken + b.wind_DMG_Taken;
    result.imaginary_DMG_Taken = a.imaginary_DMG_Taken + b.imaginary_DMG_Taken;
    result.quantum_DMG_Taken = a.quantum_DMG_Taken + b.quantum_DMG_Taken;
    result.physical_DMG_Taken = a.physical_DMG_Taken + b.physical_DMG_Taken;
    
    result.basic_DMG_Taken = a.basic_DMG_Taken + b.basic_DMG_Taken;
    result.skill_DMG_Taken = a.skill_DMG_Taken + b.skill_DMG_Taken;
    result.ult_DMG_Taken = a.ult_DMG_Taken + b.ult_DMG_Taken;
    result.follow_DMG_Taken = a.follow_DMG_Taken + b.follow_DMG_Taken;
    result.dot_DMG_Taken = a.dot_DMG_Taken + b.dot_DMG_Taken;
    result.additional_DMG_Taken = a.additional_DMG_Taken + b.additional_DMG_Taken;
    
    result.dmg_Migration = a.dmg_Migration + b.dmg_Migration;
    result.weaken = a.weaken + b.weaken;

    result.BaseAggro = a.BaseAggro + b.BaseAggro;
    result.AggroModifier = a.AggroModifier + b.AggroModifier;
    return result;
}

void Status_ClampHp(Status *s){
    if(s->CurrentHp > s->MaxHp) s->CurrentHp = s->MaxHp;
    if(s->CurrentHp  < 0)       s->CurrentHp = 0;
}

void Status_ClampEP(Status *s){
    if(s->currentEP > s->maxEP) s->currentEP = s->maxEP;
    if(s->currentEP < 0) s->currentEP = 0;
}

void Status_ClampCrit(Status *s){
    if(s->critRate < 0.0f) s->critRate = 0.0f;
}

int Status_isAlive(const Status *s){
    return s->CurrentHp > 0;
}


// ステータスの取得関数
float* Status_getElementalDMGBoost(Status *s, Element element){ 
    switch(element){
        case ELEMENT_FIRE: return &s->fire_DMG_Boost;
        case ELEMENT_ICE: return &s->ice_DMG_Boost;
        case ELEMENT_LIGHTNING: return &s->lightning_DMG_Boost;
        case ELEMENT_WIND: return &s->wind_DMG_Boost;
        case ELEMENT_IMAGINARY: return &s->imaginary_DMG_Boost;
        case ELEMENT_QUANTUM: return &s->quantum_DMG_Boost;
        case ELEMENT_PHYSICAL: return &s->physical_DMG_Boost;
        default: return nullptr;
    }
}

float* Status_getElementalDMGTaken(Status *s, Element element){ 
    switch(element){
        case ELEMENT_FIRE: return &s->fire_DMG_Taken;
        case ELEMENT_ICE: return &s->ice_DMG_Taken;
        case ELEMENT_LIGHTNING: return &s->lightning_DMG_Taken;
        case ELEMENT_WIND: return &s->wind_DMG_Taken;
        case ELEMENT_IMAGINARY: return &s->imaginary_DMG_Taken;
        case ELEMENT_QUANTUM: return &s->quantum_DMG_Taken;
        case ELEMENT_PHYSICAL: return &s->physical_DMG_Taken;
        default: return nullptr;
    }
}

float* Status_getElementalRES(Status *s, Element element){ 
    switch(element){
        case ELEMENT_FIRE: return &s->fire_RES;
        case ELEMENT_ICE: return &s->ice_RES;
        case ELEMENT_LIGHTNING: return &s->lightning_RES;
        case ELEMENT_WIND: return &s->wind_RES;
        case ELEMENT_IMAGINARY: return &s->imaginary_RES;
        case ELEMENT_QUANTUM: return &s->quantum_RES;
        case ELEMENT_PHYSICAL: return &s->physical_RES;
        default: return nullptr;
    }
}

float* Status_getElementalRESPEN(Status *s, Element element){ 
    switch(element){
        case ELEMENT_FIRE: return &s->fire_RES_PEN;
        case ELEMENT_ICE: return &s->ice_RES_PEN;
        case ELEMENT_LIGHTNING: return &s->lightning_RES_PEN;
        case ELEMENT_WIND: return &s->wind_RES_PEN;
        case ELEMENT_IMAGINARY: return &s->imaginary_RES_PEN;
        case ELEMENT_QUANTUM: return &s->quantum_RES_PEN;
        case ELEMENT_PHYSICAL: return &s->physical_RES_PEN;
        default: return nullptr;
    }
}





void Status_print(const Status *s){
    printf("HP  : (%d) / %d + %d\n", s->CurrentHp, s->MaxHp, s->addedHp);
    printf("Level : %d\n", s->Level);
    printf("ATK : %d\n", s->Atk);
    printf("DEF : %d\n", s->Def);
    printf("SPD : %d\n", s->spd);
    printf("CRIT: %.1f%% / %.0f%%\n",
        s->critRate * 100.0f,
        s->CritDmg * 100.0f);
    printf("BreakEff: %.1f%%\n", s->breakEff * 100.0f);
    printf("OutgoingHealingBoost: %.1f%%\n", s->outGoingHealingBoost * 100.0f);
    printf("IncomingHealingBoost: %.1f%%\n", s->inComingHealingBoost * 100.0f);
    printf("IncomingHealingReduction: %.1f%%\n", s->inComingHealingReduction * 100.0f);
    printf("AtkBoost: %.1f%%\n", s->atkBoost * 100.0f);
    printf("EnergyRegene: %.1f%%\n",   s->energyRegene   * 100.0f);
    printf("EffectHit: %.1f%%\n", s->EffectHit * 100.0f);
    printf("EffectRes: %.1f%%\n", s->effectRes * 100.0f);
    printf("Bleed_RES: %.1f%%\n", s->bleed_RES * 100.0f);
    printf("Burn_RES: %.1f%%\n", s->burn_RES * 100.0f);
    printf("Frozen_RES: %.1f%%\n", s->frozen_RES * 100.0f);
    printf("Shock_RES: %.1f%%\n", s->shock_RES * 100.0f);
    printf("WindShear_RES: %.1f%%\n", s->windShear_RES * 100.0f);
    printf("Entanglement_RES: %.1f%%\n", s->entanglement_RES * 100.0f);
    printf("Imprisonment_RES: %.1f%%\n", s->imprisonment_RES * 100.0f);
    printf("ControlEffects_RES: %.1f%%\n", s->controlEffects_RES * 100.0f);
    printf("EP      : %.1f / %.1f\n", s->currentEP, s->maxEP);
}