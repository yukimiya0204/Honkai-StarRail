#pragma once

#include "../common/buff/BuffId.h"
#include "../common/type/Types.h"
#include "../common/type/Element.h"



typedef struct{

    std::string name;

    HP Hp;
    HP CurrentHp; 
    HP MaxHp;
//実数値
    int Atk;
    int Def;
    int Spd;

    int AddedHp;
    int AddedAtk;
    int AddedDef;
    int AddedSpd;
    int AddedHpNotGame;
    int AddedAtkNotGame;
    int AddedDefNotGame;
    int AddedSpdNotGame;
    int AddedHpGame;
    int AddedAtkGame;
    int AddedDefGame;
    int AddedSpdGame;
    
    int RealAtk;
    int RealDef;
    int RealSpd;

    Rate CritDmg;
    Rate CritRate;

    Rate BreakEff;//撃破特攻
    Rate outGoingHealingBoost;//治療上昇率
    Rate inComingHealingBoost;//被治療上昇率
    Rate inComingHealingReduction;//被治療減少率
    Rate EnergyRegene;//EP回復効率
    Rate EffectHit;//バフ・デバフヒット確率
    Rate EffectRes;//属性抵抗無視
    //デバフ抵抗
    Rate BleedRes;
    Rate BurnRes;
    Rate FrozenRes;
    Rate ShockRes;
    Rate WindSheerRes;
    Rate EntanglementRes;
    Rate ImprisonmentRes;
    Rate ControlEffectsRes;
    
    Rate Elation;//愉悦度

    Rate AtkBoost;  //攻撃力上昇率
    int AtkValue;
    Rate DefBoost;  //防御力上昇率
    int DefValue;
    Rate HpBoost;   //hp上昇率
    int HpValue;
    Rate SpdBoost;  //速度上昇率
    int SpdValue;


    float Toughness;
    float MaxToughness;
    
    float Shield;
    float MaxShield;
    Rate shieldBoost;

    int Level;

    int BasicTrajectory;
    int SkillTrajectory;
    int UltTrajectory;
    int GiftTrajectory;
    int SkillTrajectory_Main;
    int SkillTrajectory_Sub;
    int ClaraSkillSvargTrajectory;
    int ClaraUltDmgReduceTrajectory;
    int ClaraUltSvargTrajectory;

    bool AdditionalAbility1_isOn;
    bool AdditionalAbility2_isOn;
    bool AdditionalAbility3_isOn;

    float CurrentEP;
    float AbleEP;
    float MaxEP;
    //属性与ダメージ％
    Rate Fire_DMG_Boost;
    Rate Ice_DMG_Boost;
    Rate Lightning_DMG_Boost;
    Rate Wind_DMG_Boost;
    Rate Imaginary_DMG_Boost;
    Rate Quantum_DMG_Boost;
    Rate Physical_DMG_Boost;
    //与ダメージバフ％
    Rate Basic_DMG_Boost;
    Rate Skill_DMG_Boost;
    Rate Ult_DMG_Boost;
    Rate Follow_DMG_Boost;
    Rate Dot_DMG_Boost;
    Rate Additional_DMG_Boost;
    //防御無視
    Rate def_Ignore; 
    //属性耐性
    Rate Fire_RES;
    Rate Ice_RES;
    Rate Lightning_RES;
    Rate Wind_RES;
    Rate Imaginary_RES;
    Rate Quantum_RES;
    Rate Physical_RES;
    //属性耐性貫通％
    Rate Fire_RES_PEN;
    Rate Ice_RES_PEN;
    Rate Lightning_RES_PEN;
    Rate Wind_RES_PEN;
    Rate Imaginary_RES_PEN;
    Rate Quantum_RES_PEN;
    Rate Physical_RES_PEN;
    //属性被ダメージボーナス
    Rate Fire_DMG_Taken;
    Rate Ice_DMG_Taken;
    Rate Lightning_DMG_Taken;
    Rate Wind_DMG_Taken;
    Rate Imaginary_DMG_Taken;
    Rate Quantum_DMG_Taken;
    Rate Physical_DMG_Taken;
    //そのほかの被ダメージボーナス
    Rate Basic_DMG_Taken;
    Rate Skill_DMG_Taken;
    Rate Ult_DMG_Taken;
    Rate Follow_DMG_Taken;
    Rate Dot_DMG_Taken;
    Rate Additional_DMG_Taken;
    //デバフ付与耐性
    Rate Bleed_RES;
    Rate Burn_RES;
    Rate Frozen_RES;
    Rate Shock_RES;
    Rate WindShear_RES;
    Rate Entanglement_RES;
    Rate Imprisonment_RES;
    Rate ControlEffects_RES;
    
    //ダメージ減少
    Rate Dmg_Migration;
    //弱体化
    Rate Weaken;

    //アグロ値（ヘイト値）
    Rate BaseAggro;
    Rate  AggroModifier; 
}Status;

typedef struct{
    CharacterID sourceId;
    Unit_ID uniqueId;
    BuffOrDebuff either;
    BuffId     buffId;
    BuffType type;
    bool isOwnBuff;
    bool isChar;
    bool isSkill;
    bool isImmobile;
    bool isDoT;
    float value;
    int duration;
    int stack;
    int ableCount;
    DurationType   durationType; 
}BuffEntry;



//初期化
Status Status_init();
// 全部0で初期化（加算用）
Status Status_zero(void);   

//加算
Status Status_add(Status a, Status b);
//クランプ
void Status_ClampHp(Status *s);
void Status_ClampEP(Status *s);
void Status_ClampCrit(Status *s);

//判定
int Status_isAlive(const Status *s);
//ステータスの取得
float* Status_getElementalDMGBoost(Status *s, Element element);
float* Status_getElementalDMGTaken(Status *s, Element element);
float* Status_getElementalRES(Status *s, Element element);
float* Status_getElementalRESPEN(Status *s, Element element);

//デバック
void Status_print(const Status *s);
