#pragma once

#include "../common/buff/BuffId.h"
#include "../common/type/Types.h"
#include "../common/type/Element.h"



typedef struct{

    std::string name;

    HP hp;
    HP CurrentHp; 
    HP MaxHp;
//実数値
    int Atk;
    int Def;
    int spd;

    int addedHp;
    int addedAtk;
    int addedDef;
    int addedSpd;
    int addedHpNotGame;
    int addedAtkNotGame;
    int addedDefNotGame;
    int addedSpdNotGame;
    int addedHpGame;
    int addedAtkGame;
    int addedDefGame;
    int addedSpdGame;
    
    int realAtk;
    int realDef;
    int realSpd;

    Rate CritDmg;
    Rate critRate;

    Rate breakEff;//撃破特攻
    Rate outGoingHealingBoost;//治療上昇率
    Rate inComingHealingBoost;//被治療上昇率
    Rate inComingHealingReduction;//被治療減少率
    Rate energyRegene;//EP回復効率
    Rate EffectHit;//バフ・デバフヒット確率
    Rate effectRes;//属性抵抗無視
    Rate elation;//愉悦度

    Rate atkBoost;  //攻撃力上昇率
    int AtkValue;
    Rate defBoost;  //防御力上昇率
    int defValue;
    Rate hpBoost;   //hp上昇率
    int hpValue;
    Rate spdBoost;  //速度上昇率
    int spdValue;


    float Toughness;
    float MaxToughness;
    
    float shield;
    float maxShield;
    Rate shieldBoost;

    int Level;

    int basicTrajectory;
    int skillTrajectory;
    int ultTrajectory;
    int giftTrajectory;
    int skillTrajectory_Main;
    int skillTrajectory_Sub;
    int claraSkillSvargTrajectory;
    int claraUltDmgReduceTrajectory;
    int claraUltSvargTrajectory;

    bool additionalAbility1_isOn;
    bool additionalAbility2_isOn;
    bool additionalAbility3_isOn;

    float currentEP;
    float ableEP;
    float maxEP;
    //属性与ダメージ％
    Rate fire_DMG_Boost;
    Rate ice_DMG_Boost;
    Rate lightning_DMG_Boost;
    Rate wind_DMG_Boost;
    Rate imaginary_DMG_Boost;
    Rate quantum_DMG_Boost;
    Rate physical_DMG_Boost;
    //与ダメージバフ％
    Rate basic_DMG_Boost;
    Rate skill_DMG_Boost;
    Rate ult_DMG_Boost;
    Rate follow_DMG_Boost;
    Rate dot_DMG_Boost;
    Rate additional_DMG_Boost;
    //防御無視
    Rate def_Ignore; 
    //属性耐性
    Rate fire_RES;
    Rate ice_RES;
    Rate lightning_RES;
    Rate wind_RES;
    Rate imaginary_RES;
    Rate quantum_RES;
    Rate physical_RES;
    //属性耐性貫通％
    Rate fire_RES_PEN;
    Rate ice_RES_PEN;
    Rate lightning_RES_PEN;
    Rate wind_RES_PEN;
    Rate imaginary_RES_PEN;
    Rate quantum_RES_PEN;
    Rate physical_RES_PEN;
    //属性被ダメージボーナス
    Rate fire_DMG_Taken;
    Rate ice_DMG_Taken;
    Rate lightning_DMG_Taken;
    Rate wind_DMG_Taken;
    Rate imaginary_DMG_Taken;
    Rate quantum_DMG_Taken;
    Rate physical_DMG_Taken;
    //そのほかの被ダメージボーナス
    Rate basic_DMG_Taken;
    Rate skill_DMG_Taken;
    Rate ult_DMG_Taken;
    Rate follow_DMG_Taken;
    Rate dot_DMG_Taken;
    Rate additional_DMG_Taken;
    //デバフ付与耐性
    Rate bleed_RES;
    Rate burn_RES;
    Rate frozen_RES;
    Rate shock_RES;
    Rate windShear_RES;
    Rate entanglement_RES;
    Rate imprisonment_RES;
    Rate controlEffects_RES;
    
    //ダメージ減少
    Rate dmg_Migration;
    //弱体化
    Rate weaken;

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

Status operator+(const Status& left, const Status& right);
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
