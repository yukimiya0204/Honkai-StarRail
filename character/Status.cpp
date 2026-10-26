#include <cstdio>
#include <cstdlib>

#include "Status.h"


Status Status_init(){
    Status s;

    s.name = "";
    
    s.Hp = 0;
    s.CurrentHp = 0;
    s.MaxHp = 0;

    s.Atk = 0;
    s.Def = 0;
    s.Spd = 0;

    s.AddedHp = 0;
    s.AddedAtk = 0;
    s.AddedDef = 0;
    s.AddedSpd = 0;

    s.AddedHpNotGame = 0;
    s.AddedAtkNotGame = 0;
    s.AddedDefNotGame = 0;
    s.AddedSpdNotGame = 0;

    s.AddedHpGame = 0;
    s.AddedAtkGame = 0;
    s.AddedDefGame = 0;
    s.AddedSpdGame = 0;

    

    s.RealAtk = 0;
    s.RealDef = 0;
    s.RealSpd = 0;
    

    s.CritRate   = 0.05f;
    s.CritDmg    = 0.50f;

    s.BreakEff = 0.0f;
    s.outGoingHealingBoost = 0.0f;
    s.inComingHealingBoost = 0.0f;
    s.inComingHealingReduction = 0.0f;

    s.EnergyRegene = 1.0f;
    s.EffectHit = 0.0f;
    s.EffectRes = 0.0f;
    s.Bleed_RES = 0.0f;
    s.Burn_RES = 0.0f;
    s.Frozen_RES = 0.0f;
    s.Shock_RES = 0.0f;
    s.WindShear_RES = 0.0f;
    s.Entanglement_RES = 0.0f;
    s.Imprisonment_RES = 0.0f;
    s.ControlEffects_RES = 0.0f;
    s.Elation = 0.0f;
    //愉悦度

    s.AtkBoost = 0.0f;
    s.AtkValue = 0;
    s.DefBoost = 0.0f;
    s.DefValue = 0; // 防御力の固定値加算分を初期化
    s.HpBoost = 0.0f;
    s.HpValue  = 0; // HPの固定値加算分を初期化
    s.SpdBoost = 0.0f;
    s.SpdValue = 0; // 速度の固定値加算分を初期化

    s.Toughness = 0.0f;
    s.MaxToughness = 0.0f;

    s.Shield = 0.0f;
    s.MaxShield = 0.0f;
    s.shieldBoost = 0.0f;

    s.Level = 0;
    s.BasicTrajectory = 1;
    s.SkillTrajectory = 1;
    s.UltTrajectory = 1;
    s.GiftTrajectory = 1;
    s.SkillTrajectory_Main = 1;
    s.SkillTrajectory_Sub = 1;
    s.ClaraSkillSvargTrajectory = 10;
    s.ClaraUltDmgReduceTrajectory = 10;
    s.ClaraUltSvargTrajectory = 10;

    s.AdditionalAbility1_isOn = false;
    s.AdditionalAbility2_isOn = false;
    s.AdditionalAbility3_isOn = false;

    s.CurrentEP = 0.0f;
    s.AbleEP = 0.0f;
    s.MaxEP = 0.0f;
    //属性与ダメージ％
    s.Fire_DMG_Boost = 0.0f;
    s.Ice_DMG_Boost = 0.0f;
    s.Lightning_DMG_Boost = 0.0f;
    s.Wind_DMG_Boost = 0.0f;
    s.Imaginary_DMG_Boost = 0.0f;
    s.Quantum_DMG_Boost = 0.0f;
    s.Physical_DMG_Boost = 0.0f;

    //与ダメージバフ％
    s.Basic_DMG_Boost = 0.0f;
    s.Skill_DMG_Boost = 0.0f;
    s.Ult_DMG_Boost = 0.0f;
    s.Follow_DMG_Boost = 0.0f;
    s.Dot_DMG_Boost = 0.0f;
    s.Additional_DMG_Boost = 0.0f;

    //防御無視
    s.def_Ignore = 0.0f;

    //属性耐性貫通％
    s.Fire_RES = 0.0f;
    s.Ice_RES = 0.0f;
    s.Lightning_RES = 0.0f;
    s.Wind_RES = 0.0f;
    s.Imaginary_RES = 0.0f;
    s.Quantum_RES = 0.0f;
    s.Physical_RES = 0.0f;

    //属性耐性
    s.Fire_RES_PEN = 0.0f;
    s.Ice_RES_PEN = 0.0f;
    s.Lightning_RES_PEN = 0.0f;
    s.Wind_RES_PEN = 0.0f;
    s.Imaginary_RES_PEN = 0.0f;
    s.Quantum_RES_PEN = 0.0f;
    s.Physical_RES_PEN = 0.0f;

     //属性被ダメージボーナス
    s.Fire_DMG_Taken = 0.0f;
    s.Ice_DMG_Taken = 0.0f;
    s.Lightning_DMG_Taken = 0.0f;
    s.Wind_DMG_Taken = 0.0f;
    s.Imaginary_DMG_Taken = 0.0f;
    s.Quantum_DMG_Taken = 0.0f;
    s.Physical_DMG_Taken = 0.0f;
    //そのほかの被ダメージボーナス
    s.Basic_DMG_Taken = 0.0f;
    s.Skill_DMG_Taken = 0.0f;
    s.Ult_DMG_Taken = 0.0f;
    s.Follow_DMG_Taken = 0.0f;
    s.Dot_DMG_Taken = 0.0f;
    s.Additional_DMG_Taken = 0.0f;
    //ダメージ減少
    s.Dmg_Migration = 0.0f;
    //弱体化
    s.Weaken = 0.0f;

    //アグロ値（ヘイト値）
    s.BaseAggro = 0.0f;

    return s;
}



Status Status_zero(void){
    Status s;
    s = Status_init();

    s.CritRate = 0.0f;   // ← 0.05fではなく0.0f
    s.CritDmg  = 0.0f;   // ← 0.50fではなく0.0f
    s.EnergyRegene = 0.0f; // <-1.0fではなく0.0f 
    return s;
}


//レベルの加算は行わない。キャラのステータスは必ず左に置く。
Status Status_add(Status a, Status b){
    Status result;
    result.AdditionalAbility1_isOn = a.AdditionalAbility1_isOn;
    result.AdditionalAbility2_isOn = a.AdditionalAbility2_isOn;
    result.AdditionalAbility3_isOn = a.AdditionalAbility3_isOn;

    result.MaxHp = a.MaxHp + b.MaxHp;
    result.CurrentHp = a.CurrentHp + b.CurrentHp;
    result.Atk = a.Atk + b.Atk;
    result.Def = a.Def + b.Def;
    result.Spd = a.Spd + b.Spd;

    result.Level = a.Level;
    result.BasicTrajectory = a.BasicTrajectory;
    result.SkillTrajectory = a.SkillTrajectory;
    result.UltTrajectory = a.UltTrajectory;
    result.GiftTrajectory = a.GiftTrajectory;
    result.SkillTrajectory_Main = a.SkillTrajectory_Main;
    result.SkillTrajectory_Sub = a.SkillTrajectory_Sub;

    result.CritDmg = a.CritDmg + b.CritDmg;
    result.CritRate = a.CritRate + b.CritRate;

    result.BreakEff = a.BreakEff + b.BreakEff;
    result.outGoingHealingBoost = a.outGoingHealingBoost + b.outGoingHealingBoost;
    result.inComingHealingBoost = a.inComingHealingBoost + b.inComingHealingBoost;
    result.inComingHealingReduction = a.inComingHealingReduction + b.inComingHealingReduction;
    result.EnergyRegene = a.EnergyRegene + b.EnergyRegene;
    result.EffectHit = a.EffectHit + b.EffectHit;
    result.EffectRes = a.EffectRes + b.EffectRes;
    result.Bleed_RES = a.Bleed_RES + b.Bleed_RES;
    result.Burn_RES = a.Burn_RES + b.Burn_RES;
    result.Frozen_RES = a.Frozen_RES + b.Frozen_RES;
    result.Shock_RES = a.Shock_RES + b.Shock_RES;
    result.WindShear_RES = a.WindShear_RES + b.WindShear_RES;
    result.Entanglement_RES = a.Entanglement_RES + b.Entanglement_RES;
    result.Imprisonment_RES = a.Imprisonment_RES + b.Imprisonment_RES;
    result.ControlEffects_RES = a.ControlEffects_RES + b.ControlEffects_RES;
    
    
    result.Elation = a.Elation + b.Elation;  //愉悦度

   
    result.Shield = a.Shield + b.Shield;
    result.MaxShield = a.MaxShield + b.MaxShield;
    result.shieldBoost = a.shieldBoost + b.shieldBoost;

    result.MaxEP = a.MaxEP + b.MaxEP;
    result.CurrentEP = a.CurrentEP + b.CurrentEP;
    result.AbleEP = a.AbleEP + b.AbleEP;

    result.Hp = a.Hp + b.Hp;

    result.AddedHp = a.AddedHp + b.AddedHp;
    result.AddedAtk = a.AddedAtk + b.AddedAtk;
    result.AddedDef = a.AddedDef + b.AddedDef;
    result.AddedSpd = a.AddedSpd + b.AddedSpd;

    result.AddedHpNotGame = a.AddedHpNotGame + b.AddedHpNotGame;
    result.AddedAtkNotGame = a.AddedAtkNotGame + b.AddedAtkNotGame;
    result.AddedDefNotGame = a.AddedDefNotGame + b.AddedDefNotGame;
    result.AddedSpdNotGame = a.AddedSpdNotGame + b.AddedSpdNotGame;

    result.AddedHpGame = a.AddedHpGame + b.AddedHpGame;
    result.AddedAtkGame = a.AddedAtkGame + b.AddedAtkGame;
    result.AddedDefGame = a.AddedDefGame + b.AddedDefGame;
    result.AddedSpdGame = a.AddedSpdGame + b.AddedSpdGame;

    result.RealAtk = a.RealAtk + b.RealAtk;
    result.RealDef = a.RealDef + b.RealDef;
    result.RealSpd = a.RealSpd + b.RealSpd;

    result.AtkValue = a.AtkValue + b.AtkValue;
    result.DefValue = a.DefValue + b.DefValue;
    result.HpValue = a.HpValue + b.HpValue;
    result.SpdValue = a.SpdValue + b.SpdValue;

    result.AtkBoost = a.AtkBoost + b.AtkBoost;
    result.DefBoost = a.DefBoost + b.DefBoost;
    result.HpBoost = a.HpBoost + b.HpBoost;
    result.SpdBoost = a.SpdBoost + b.SpdBoost;

    result.Toughness = a.Toughness + b.Toughness;
    result.MaxToughness = a.MaxToughness + b.MaxToughness;
    result.Fire_DMG_Boost = a.Fire_DMG_Boost + b.Fire_DMG_Boost;
    result.Ice_DMG_Boost = a.Ice_DMG_Boost + b.Ice_DMG_Boost;
    result.Lightning_DMG_Boost = a.Lightning_DMG_Boost + b.Lightning_DMG_Boost;
    result.Wind_DMG_Boost = a.Wind_DMG_Boost + b.Wind_DMG_Boost;
    result.Imaginary_DMG_Boost = a.Imaginary_DMG_Boost + b.Imaginary_DMG_Boost;
    result.Quantum_DMG_Boost = a.Quantum_DMG_Boost + b.Quantum_DMG_Boost;
    result.Physical_DMG_Boost = a.Physical_DMG_Boost + b.Physical_DMG_Boost;
    
    result.Basic_DMG_Boost = a.Basic_DMG_Boost + b.Basic_DMG_Boost;
    result.Skill_DMG_Boost = a.Skill_DMG_Boost + b.Skill_DMG_Boost;
    result.Ult_DMG_Boost = a.Ult_DMG_Boost + b.Ult_DMG_Boost;
    result.Follow_DMG_Boost = a.Follow_DMG_Boost + b.Follow_DMG_Boost;
    result.Dot_DMG_Boost = a.Dot_DMG_Boost + b.Dot_DMG_Boost;
    result.Additional_DMG_Boost = a.Additional_DMG_Boost + b.Additional_DMG_Boost;
    
    result.def_Ignore = a.def_Ignore + b.def_Ignore;

    result.Fire_RES = a.Fire_RES + b.Fire_RES;
    result.Ice_RES = a.Ice_RES + b.Ice_RES;
    result.Lightning_RES = a.Lightning_RES + b.Lightning_RES;
    result.Wind_RES = a.Wind_RES + b.Wind_RES;
    result.Imaginary_RES = a.Imaginary_RES + b.Imaginary_RES;
    result.Quantum_RES = a.Quantum_RES + b.Quantum_RES;
    result.Physical_RES = a.Physical_RES + b.Physical_RES;

    result.Fire_RES_PEN = a.Fire_RES_PEN + b.Fire_RES_PEN;
    result.Ice_RES_PEN = a.Ice_RES_PEN + b.Ice_RES_PEN;
    result.Lightning_RES_PEN = a.Lightning_RES_PEN + b.Lightning_RES_PEN;
    result.Wind_RES_PEN = a.Wind_RES_PEN + b.Wind_RES_PEN;
    result.Imaginary_RES_PEN = a.Imaginary_RES_PEN + b.Imaginary_RES_PEN;
    result.Quantum_RES_PEN = a.Quantum_RES_PEN + b.Quantum_RES_PEN;
    result.Physical_RES_PEN = a.Physical_RES_PEN + b.Physical_RES_PEN;

    result.Fire_DMG_Taken = a.Fire_DMG_Taken + b.Fire_DMG_Taken;
    result.Ice_DMG_Taken = a.Ice_DMG_Taken + b.Ice_DMG_Taken;
    result.Lightning_DMG_Taken = a.Lightning_DMG_Taken + b.Lightning_DMG_Taken;
    result.Wind_DMG_Taken = a.Wind_DMG_Taken + b.Wind_DMG_Taken;
    result.Imaginary_DMG_Taken = a.Imaginary_DMG_Taken + b.Imaginary_DMG_Taken;
    result.Quantum_DMG_Taken = a.Quantum_DMG_Taken + b.Quantum_DMG_Taken;
    result.Physical_DMG_Taken = a.Physical_DMG_Taken + b.Physical_DMG_Taken;
    
    result.Basic_DMG_Taken = a.Basic_DMG_Taken + b.Basic_DMG_Taken;
    result.Skill_DMG_Taken = a.Skill_DMG_Taken + b.Skill_DMG_Taken;
    result.Ult_DMG_Taken = a.Ult_DMG_Taken + b.Ult_DMG_Taken;
    result.Follow_DMG_Taken = a.Follow_DMG_Taken + b.Follow_DMG_Taken;
    result.Dot_DMG_Taken = a.Dot_DMG_Taken + b.Dot_DMG_Taken;
    result.Additional_DMG_Taken = a.Additional_DMG_Taken + b.Additional_DMG_Taken;
    
    result.Dmg_Migration = a.Dmg_Migration + b.Dmg_Migration;
    result.Weaken = a.Weaken + b.Weaken;

    result.BaseAggro = a.BaseAggro + b.BaseAggro;
    result.AggroModifier = a.AggroModifier + b.AggroModifier;
    return result;
}

void Status_ClampHp(Status *s){
    if(s->CurrentHp > s->MaxHp) s->CurrentHp = s->MaxHp;
    if(s->CurrentHp  < 0)       s->CurrentHp = 0;
}

void Status_ClampEP(Status *s){
    if(s->CurrentEP > s->MaxEP) s->CurrentEP = s->MaxEP;
    if(s->CurrentEP < 0) s->CurrentEP = 0;
}

void Status_ClampCrit(Status *s){
    if(s->CritRate < 0.0f) s->CritRate = 0.0f;
}

int Status_isAlive(const Status *s){
    return s->CurrentHp > 0;
}


// ステータスの取得関数
float* Status_getElementalDMGBoost(Status *s, Element element){ 
    switch(element){
        case ELEMENT_FIRE: return &s->Fire_DMG_Boost;
        case ELEMENT_ICE: return &s->Ice_DMG_Boost;
        case ELEMENT_LIGHTNING: return &s->Lightning_DMG_Boost;
        case ELEMENT_WIND: return &s->Wind_DMG_Boost;
        case ELEMENT_IMAGINARY: return &s->Imaginary_DMG_Boost;
        case ELEMENT_QUANTUM: return &s->Quantum_DMG_Boost;
        case ELEMENT_PHYSICAL: return &s->Physical_DMG_Boost;
        default: return nullptr;
    }
}

float* Status_getElementalDMGTaken(Status *s, Element element){ 
    switch(element){
        case ELEMENT_FIRE: return &s->Fire_DMG_Taken;
        case ELEMENT_ICE: return &s->Ice_DMG_Taken;
        case ELEMENT_LIGHTNING: return &s->Lightning_DMG_Taken;
        case ELEMENT_WIND: return &s->Wind_DMG_Taken;
        case ELEMENT_IMAGINARY: return &s->Imaginary_DMG_Taken;
        case ELEMENT_QUANTUM: return &s->Quantum_DMG_Taken;
        case ELEMENT_PHYSICAL: return &s->Physical_DMG_Taken;
        default: return nullptr;
    }
}

float* Status_getElementalRES(Status *s, Element element){ 
    switch(element){
        case ELEMENT_FIRE: return &s->Fire_RES;
        case ELEMENT_ICE: return &s->Ice_RES;
        case ELEMENT_LIGHTNING: return &s->Lightning_RES;
        case ELEMENT_WIND: return &s->Wind_RES;
        case ELEMENT_IMAGINARY: return &s->Imaginary_RES;
        case ELEMENT_QUANTUM: return &s->Quantum_RES;
        case ELEMENT_PHYSICAL: return &s->Physical_RES;
        default: return nullptr;
    }
}

float* Status_getElementalRESPEN(Status *s, Element element){ 
    switch(element){
        case ELEMENT_FIRE: return &s->Fire_RES_PEN;
        case ELEMENT_ICE: return &s->Ice_RES_PEN;
        case ELEMENT_LIGHTNING: return &s->Lightning_RES_PEN;
        case ELEMENT_WIND: return &s->Wind_RES_PEN;
        case ELEMENT_IMAGINARY: return &s->Imaginary_RES_PEN;
        case ELEMENT_QUANTUM: return &s->Quantum_RES_PEN;
        case ELEMENT_PHYSICAL: return &s->Physical_RES_PEN;
        default: return nullptr;
    }
}





void Status_print(const Status *s){
    printf("HP  : (%d) / %d + %d\n", s->CurrentHp, s->MaxHp, s->AddedHp);
    printf("Level : %d\n", s->Level);
    printf("ATK : %d\n", s->Atk);
    printf("DEF : %d\n", s->Def);
    printf("SPD : %d\n", s->Spd);
    printf("CRIT: %.1f%% / %.0f%%\n",
        s->CritRate * 100.0f,
        s->CritDmg * 100.0f);
    printf("BreakEff: %.1f%%\n", s->BreakEff * 100.0f);
    printf("OutgoingHealingBoost: %.1f%%\n", s->outGoingHealingBoost * 100.0f);
    printf("IncomingHealingBoost: %.1f%%\n", s->inComingHealingBoost * 100.0f);
    printf("IncomingHealingReduction: %.1f%%\n", s->inComingHealingReduction * 100.0f);
    printf("AtkBoost: %.1f%%\n", s->AtkBoost * 100.0f);
    printf("EnergyRegene: %.1f%%\n",   s->EnergyRegene   * 100.0f);
    printf("EffectHit: %.1f%%\n", s->EffectHit * 100.0f);
    printf("EffectRes: %.1f%%\n", s->EffectRes * 100.0f);
    printf("Bleed_RES: %.1f%%\n", s->Bleed_RES * 100.0f);
    printf("Burn_RES: %.1f%%\n", s->Burn_RES * 100.0f);
    printf("Frozen_RES: %.1f%%\n", s->Frozen_RES * 100.0f);
    printf("Shock_RES: %.1f%%\n", s->Shock_RES * 100.0f);
    printf("WindShear_RES: %.1f%%\n", s->WindShear_RES * 100.0f);
    printf("Entanglement_RES: %.1f%%\n", s->Entanglement_RES * 100.0f);
    printf("Imprisonment_RES: %.1f%%\n", s->Imprisonment_RES * 100.0f);
    printf("ControlEffects_RES: %.1f%%\n", s->ControlEffects_RES * 100.0f);
    printf("EP      : %.1f / %.1f\n", s->CurrentEP, s->MaxEP);
}