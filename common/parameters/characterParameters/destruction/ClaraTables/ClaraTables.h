#pragma once

#include <vector>

#include "../../../CharacterTable.h"
//@class : ClaraTables :
//
//@class : detail
// @@
//
//@class public
// @func : getBasicTrajectoryMultiplier
// @func : Get
// @func : getBasicAttackEP
// @func : getBasicAttackHitCount
// @func : getBasicAttackReduction
// @func : getSkillTrajectoryMultiplier
// @func : getSkillSvargTrajectoryMultiplier
// @func : getSkillEP
// @func : getSkillHitCount
// @func : getSkillMultiplier
// @func : getSkillReduction
// @func : getUltDmgReduceTrajectoryMultiplier
// @func : getUltSvargTrajectoryMultiplier
// @func : getUltDmgMitigrationBuffDuration
// @func : getUltAggroUpBuffValue
// @func : getUltAggroUpBuffDuration
// @func : getUltCounterAttackStackBuffDuration
// @func : getUltCounterAttackStackBuffStack
// @func : getUltEP
// @func : getFollowUpTrajectoryMultiplier
// @func : getGiftDmgMitigrationBuffValue
// @func : getFollowUpEP
// @func : getEnhancedFollowUpEP
// @func : getFollowUpReduction
// @func : getEnhancedFollowUpReduction
// @func : getAdditional1BaseRate
// @func : getAdditional2Res
// @func : getAdditional3BuffValue

class ClaraTables : public CharacterTable {
public:
	ClaraTables();
	~ClaraTables();
	void Inititalize(Status* status) override;


    // Basic attack parameters
    inline float getBasicTrajectoryMultiplier() const { return clara_BasicTrajectoryTable.Get(); }
    inline float getBasicAttackEP() { return basicAttackEP; }
    inline float getBasicAttackHitCount() { return basicAttackHitCount; }
    inline float getBasicAttackReduction() { return basicAttackReduction; }

    // Skill parameters
    inline float getSkillTrajectoryMultiplier() const { return clara_SkillTrajectoryTable.Get(); }
    inline float getSkillSvargTrajectoryMultiplier() const { return clara_SkillSvargTrajectoryTable.Get(); }
    inline float getSkillEP() { return skillEP; }
    inline float getSkillHitCount() { return skillHitCount; }
    inline float getSkillMultiplier(int index) { return skillMultiplier[index]; }
    inline float getSkillReduction() { return skillReduction; }

    // Ult parameters
    inline float getUltDmgReduceTrajectoryMultiplier() const { return clara_UltDmgReduceTrajectoryTable.Get(); }
    inline float getUltSvargTrajectoryMultiplier() const { return clara_UltSvargTrajectoryTable.Get(); }
    inline int getUltDmgMitigrationBuffDuration() { return ultDmgMitigrationBuffDuration; }
    inline float getUltAggroUpBuffValue() { return ultAggroUpBuffValue; }
    inline int getUltAggroUpBuffDuration() { return ultAggroUpBuffDuration; }
    inline int getUltCounterAttackStackBuffDuration() { return ultCounterAttackStackBuffDuration; }
    inline int getUltCounterAttackStackBuffStack() { return ultCounterAttackStackBuffStack; }
    inline float getUltEP() { return ultEP; }

    // Gift parameters
    inline float getFollowUpTrajectoryMultiplier() const { return clara_GiftTrajectoryTable.Get(); }
    inline float getGiftDmgMitigrationBuffValue() { return giftDmgMitigrationBuffValue; }
    inline float getFollowUpEP() { return followUpEP; }
    inline float getEnhancedFollowUpEP() { return enhancedFollowUpEP; }
    inline float getFollowUpReduction() { return followUpReduction; }
    inline float getEnhancedFollowUpReduction() { return enhancedFollowUpReduction; }

    // Additional ability parameters
    // Additional ability 1
    inline float getAdditional1BaseRate() { return additional1BaseRate; }

    // Additional ability 2
    inline float getAdditional2Res() { return additional2Res; }
    // Additional ability 3
    inline float getAdditional3BuffValue() { return additional3BuffValue; }

private:
//Basic attack parameters
    // trajectory multiplier parameters
    TrajectoryTable clara_BasicTrajectoryTable;
    // buff parameters

    // gained EP parameters
    const float basicAttackEP = 10.0f;

    // hit count parameters
    const float basicAttackHitCount = 2;

    // reduced toughness parameters
    const float basicAttackReduction = 10.0f;

    // others parameters

//Skill parameters
    // trajectory multiplier parameters
    TrajectoryTable clara_SkillTrajectoryTable;
    TrajectoryTable clara_SkillSvargTrajectoryTable;
    // buff parameters

    //character charge stack

    // gained EP parameters
    const float skillEP = 30.0f;

    // hit count parameters
    const float skillHitCount = 4;
    std::vector<float> skillMultiplier = { 0.25f, 0.25f, 0.25f, 0.25f };

    // reduced toughness parameters
    const float skillReduction = 10.0f;

    // others parameters

//Ult parameters
    // trajectory multiplier parameters
    TrajectoryTable clara_UltDmgReduceTrajectoryTable;
    TrajectoryTable clara_UltSvargTrajectoryTable;
    // buff parameters
    const int ultDmgMitigrationBuffDuration = 2;
    const float ultAggroUpBuffValue = 5.0f;
    const int ultAggroUpBuffDuration = 2;
    const int ultCounterAttackStackBuffDuration = 2;
    const int ultCounterAttackStackBuffStack = 2;

    // character charge stack

    // gained EP parameters
    const float ultEP = 5.0f;

    // hit count parameters

    // reduced toughness parameters

    // others parameters

//Gift parameters
    // trajectory multiplier parameters
    TrajectoryTable clara_GiftTrajectoryTable;
    // buff parameters
    const float giftDmgMitigrationBuffValue = 0.10f;

    // character charge stack

    // gained EP parameters
    const float followUpEP = 5.0f;
    const float enhancedFollowUpEP = 5.0f;

    // hit count parameters

    // reduced toughness parameters
    const float followUpReduction = 10.0f;
    const float enhancedFollowUpReduction = 10.0f;

    // others parameters


// additional ability parameters
    // additional1
    const float additional1BaseRate = 0.20f;

    // additional2
    const float additional2Res = 0.35f;

    // additional3
    const float additional3BuffValue = 0.30f;

    // others parameters
};

/*
ClaraTables contains all the trajectory tables related to the character Clara's parameter.
Tables: 
    Clara_BasicTrajectoryTable                      軌跡: 通常攻撃　攻撃力参照％
    Clara_SkillTrajectoryTable                      軌跡: 強化通常攻撃　攻撃力参照％
    Clara_SkillSvargTrajectoryTable                 軌跡: 強化通常攻撃　隣接攻撃力参照％
    Clara_UltDmgReduceTrajectoryTable               軌跡: スキルバフ   与ダメージ割合％
    Clara_UltSvargTrajectoryTable                   軌跡: 必殺技回復　最大HP参照％_メイン
    Clara_GiftTrajectoryTable                       軌跡: 追加攻撃　　最大HP参照％

通常攻撃パラメータ:
    -----バフパラメータ-----

    -----EP獲得量-----
    float basicAttackEP                             通常攻撃 獲得EP
    -----命中回数-----
    float basicAttackHitCount                       通常攻撃 命中回数
    -----靭性削り量-----
    float basicAttackReduction                      通常攻撃 靭性削り
    -----その他-----

スキルパラメータ:
    -----バフパラメータ-----

    -----EP獲得量-----
    float skillEP                                   スキル 獲得EP
    -----命中回数-----
    float skillHitCount                             スキル 命中回数
    -----靭性削り量-----
    float skillReduction                            スキル 靭性削り      
    -----その他-----

必殺技パラメータ:

    -----バフパラメータ-----
    int ultDmgMitigrationBuffDuration               必殺技 バフ ダメージ軽減継続ターン
    float ultAggroUpBuffValue                       必殺技 バフ アグロ増加率
    int ultAggroUpBuffDuration                      必殺技 バフ アグロ増加継続ターン
    int ultCounterAttackStackBuffDuration           必殺技 バフ カウンタースタック継続ターン
    int ultCounterAttackStackBuffStack              必殺技 バフ カウンタースタック数

    -----EP獲得量-----
    float ultEP                                     必殺技 獲得EP
    -----命中回数-----
    
    -----靭性削り量-----


天賦パラメータ:
    -----バフパラメータ-----
    float giftDmgMitigrationBuffValue               天賦 バフ ダメージ軽減率  
    -----チャージスタック-----

    -----命中回数-----

    -----EP獲得量-----
    float followUpEP                                天賦 追加攻撃 獲得EP
    float enhancedFollowUpEP                        天賦 強化追加攻撃 獲得EP
    -----靭性削り量-----
    float followUpReduction                         天賦 追加攻撃 靭性削り
    float enhancedFollowUpReduction                 天賦 強化追加攻撃 靭性削り

    

    -----その他-----

追加能力1:
    float additional1BaseRate                       追加能力1 基礎確率 
追加能力2:
    float additional2Res                            追加能力2 バフ 行動制限系デバフ抵抗%
追加能力3:
    float additional3BuffValue                      追加能力3 バフ 
そのほか:


*/

