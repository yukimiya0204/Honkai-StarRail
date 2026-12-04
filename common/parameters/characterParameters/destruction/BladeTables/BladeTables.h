#pragma once

#include <vector>

#include "../../../CharacterTable.h"
//@class : BladeTables :
//
//@class : detail
// @@
//
//@class public
// @func : getBasicTrajectoryMultiplier
// @func : Get
// @func : getEnhancedBasicTrajectoryMultiplier
// @func : getEnhancedBasicAdjacentTrajectoryMultiplier
// @func : getBasicAttackEP
// @func : getEnhancedBasicAttackEP
// @func : getBasicAttackReduction
// @func : getEnhancedBasicAttackReduction_Main
// @func : getEnhancedBasicAttackReduction_Adjacent
// @func : getBasicAttackHitCount
// @func : getBasicAttackMultiplier
// @func : getEnhancedBasicHitCount
// @func : getBasicHpConsumeRate
// @func : getSkillTrajectoryMultiplier
// @func : getSkillEP
// @func : getSkillHitCount
// @func : getSkillDmgBoostBuffDuration
// @func : getSkillHpConsumeRate
// @func : getUltTrajectoryMultiplier
// @func : getUltHpTotalTrajectoryMultiplier
// @func : getUltAdjacentTrajectoryMultiplier
// @func : getUltAdjacentHpTotalTrajectoryMultiplier
// @func : getUltEP
// @func : getUltReduction
// @func : getFollowUpTrajectoryMultiplier
// @func : getGiftMaxStack
// @func : getGiftResetStack
// @func : getFollowUpEP
// @func : getFollowUpHitCount
// @func : getFollowUpReduction
// @func : getUltHpMaxRate
// @func : getUltHpConsumeRate
// @func : getUltHpClearRate_Off
// @func : getFollowUpHpHealRate
// @func : getUltHpClearRate_On
// @func : getAdditional2HpBoost
// @func : getAdditional2HealedHp
// @func : getAdditional3FollowUpBoost
// @func : getAdditional3Ep

class BladeTables : public CharacterTable {
public:
	BladeTables();
	~BladeTables();
	void Inititalize(Status* status) override;


    // Basic attack parameters
    inline float getBasicTrajectoryMultiplier() const { return blade_BasicTrajectoryTable.Get(); }
    inline float getEnhancedBasicTrajectoryMultiplier() const { return blade_EnhancedBasicTrajectoryTable.Get(); }
    inline float getEnhancedBasicAdjacentTrajectoryMultiplier() const { return blade_EnhancedBasicAdjacentTrajectoryTable.Get(); }
    inline float getBasicAttackEP() { return basicAttackEP; }
    inline float getEnhancedBasicAttackEP() { return enhancedBasicAttackEP; }
    inline float getBasicAttackReduction() { return basicAttackReduction; }
    inline float getEnhancedBasicAttackReduction_Main() { return enhancedBasicAttackReduction_Main; }
    inline float getEnhancedBasicAttackReduction_Adjacent() { return enhancedBasicAttackReduction_Adjacent; }
    inline float getBasicAttackHitCount() { return basicAttackHitCount; }
    inline float getBasicAttackMultiplier(int index) { return basicMultiplier[index]; }
    inline float getEnhancedBasicHitCount() { return enhancedBasicHitCount; }
    inline float getBasicHpConsumeRate() { return basicHpConsumeRate; }

    // Skill parameters
    inline float getSkillTrajectoryMultiplier() const { return blade_SkillTrajectoryTable.Get(); }
    inline float getSkillEP() { return skillEP; }
    inline float getSkillHitCount() { return skillHitCount; }
    inline int getSkillDmgBoostBuffDuration() { return skillDmgBoostBuffDuration; }
    inline float getSkillHpConsumeRate() { return skillHpConsumeRate; }

    // Ult parameters
    inline float getUltTrajectoryMultiplier() const { return blade_UltTrajectoryTable.Get(); }
    inline float getUltHpTotalTrajectoryMultiplier() const { return blade_UltHpTotalTrajectoryTable.Get(); }
    inline float getUltAdjacentTrajectoryMultiplier() const { return blade_UltAdjacentTrajectoryTable.Get(); }
    inline float getUltAdjacentHpTotalTrajectoryMultiplier() const { return blade_UltAdjacentHpTotalTrajectoryTable.Get(); }
    inline float getUltEP() { return ultEP; }
    inline float getUltReduction() { return ultReduction; }

    // Gift parameters
    inline float getFollowUpTrajectoryMultiplier() const { return blade_FollowUpTrajectoryTable.Get(); }
    inline int getGiftMaxStack() { return giftMaxStack; }
    inline int getGiftResetStack() { return giftResetStack; }
    inline float getFollowUpEP() { return followUpEP; }
    inline float getFollowUpHitCount() { return followUpHitCount; }
    inline float getFollowUpReduction() { return followUpReduction; }
    inline float getUltHpMaxRate() { return ultHpMaxRate; }
    inline float getUltHpConsumeRate() { return ultHpConsumeRate; }
    inline float getUltHpClearRate_Off() { return ultHpClearRate_Off; }
    inline float getFollowUpHpHealRate() { return followUpHpHealRate; }

    // Additional ability parameters
    // Additional ability 1
    inline float getUltHpClearRate_On() { return ultHpClearRate_On; }
    // Additional ability 2
    inline float getAdditional2HpBoost() { return additional2HpBoost; }
    inline float getAdditional2HealedHp() { return additional2HealedHp; }
    // Additional ability 3
    inline float getAdditional3FollowUpBoost() { return additional3FollowUpBoost; }
    inline float getAdditional3Ep() { return additional3Ep; }

private:
//Basic attack parameters
    // trajectory multiplier parameters
    TrajectoryTable blade_BasicTrajectoryTable;
    TrajectoryTable blade_EnhancedBasicTrajectoryTable;
    TrajectoryTable blade_EnhancedBasicAdjacentTrajectoryTable;
    // buff parameters

    // gained EP parameters
    const float basicAttackEP = 20.0f;
    const float enhancedBasicAttackEP = 30.0f;

    // hit count parameters
    const int basicAttackHitCount = 2;
    const int enhancedBasicHitCount = 2;
    std::vector<float> basicMultiplier = { 0.50f, 0.50f };

    // reduced toughness parameters
    const float basicAttackReduction = 10.0f;
    const float enhancedBasicAttackReduction_Main = 30.0f;
    const float enhancedBasicAttackReduction_Adjacent = 10.0f;

    // others parameters
    const float basicHpConsumeRate = 0.10f;

//Skill parameters
    // trajectory multiplier parameters
    TrajectoryTable blade_SkillTrajectoryTable;
    // buff parameters
    const int skillDmgBoostBuffDuration = 3;

    //character charge stack

    // gained EP parameters
    const float skillEP = 30.0f;

    // hit count parameters
    const int skillHitCount = 3;

    // reduced toughness parameters

    // others parameters
    const float skillHpConsumeRate = 0.30f;

//Ult parameters
    // trajectory multiplier parameters
    TrajectoryTable blade_UltTrajectoryTable;
    TrajectoryTable blade_UltHpTotalTrajectoryTable;
    TrajectoryTable blade_UltAdjacentTrajectoryTable;
    TrajectoryTable blade_UltAdjacentHpTotalTrajectoryTable;
    // buff parameters

    // character charge stack

    // gained EP parameters
    const float ultEP = 5.0f;

    // hit count parameters

    // reduced toughness parameters
    const float ultReduction = 10.0f;

    // others parameters

//Gift parameters
    // trajectory multiplier parameters
    TrajectoryTable blade_FollowUpTrajectoryTable;
    // buff parameters

    // character charge stack
    const int giftMaxStack = 5;
    const int giftResetStack = 0;

    // gained EP parameters
    const float followUpEP = 10.0f;

    // hit count parameters
    const int followUpHitCount = 3;

    // reduced toughness parameters
    const float followUpReduction = 10.0f;

    // others parameters
    const float ultHpMaxRate = 0.90f;
    const float ultHpConsumeRate = 0.50f;
    const float ultHpClearRate_Off = 0.0f;
    const float followUpHpHealRate = 0.25f;


// additional ability parameters
    // additional1
    const float ultHpClearRate_On = 0.5f;
    // additional2
    const float additional2HpBoost = 0.20f;
    const float additional2HealedHp = 0.25f;
    // additional3
    const float additional3FollowUpBoost = 0.20f;
    const float additional3Ep = 15.0f;

    // others parameters

};

/*
BladeTables contains all the trajectory tables related to the character Blade's parameter.
Tables: 
    Blade_BasicTrajectoryTable                  軌跡: 通常攻撃　攻撃力参照％
    Blade_EnhancedBasicTrajectoryTable          軌跡: 強化通常攻撃　攻撃力参照％
    Blade_EnhancedBasicAdjacentTrajectoryTable  軌跡: 強化通常攻撃　隣接攻撃力参照％
    Blade_SkillTrajectoryTable                  軌跡: スキルバフ   与ダメージ割合％
    Blade_UltTrajectoryTable                    軌跡: 必殺技回復　最大HP参照％_メイン
    Blade_UltHpTotalTrajectoryTable             軌跡: 必殺技回復　戦闘中の失ったHPの累計値参照％_メイン
    Blade_UltAdjacentTrajectoryTable            軌跡: 必殺技回復　最大HP参照％_隣接
    Blade_UltAdjacentHpTotalTrajectoryTable     軌跡: 必殺技回復　戦闘中の失ったHPの累計値参照％_隣接
    Blade_FollowUpTrajectoryTable               軌跡: 追加攻撃　　最大HP参照％

通常攻撃パラメータ:
    -----EP獲得量-----
    float basicAttackEP                           通常攻撃 獲得EP
    float enhancedBasicAttackEP                   強化通常攻撃 獲得EP
    -----靭性削り量-----
    float basicAttackReduction                    通常攻撃 靭性削り
    float enhancedBasicAttackReduction_Main       強化通常攻撃 靭性削り
    float enhancedBasicAttackReduction_Adjacent   強化通常攻撃 隣接靭性削り
    -----命中回数-----
    int basicAttackHitCount                       通常攻撃 命中回数
    int enhancedBasicHitCount                     強化通常攻撃 命中回数
    -----その他-----
    float basicHpConsumeRate                      通常攻撃 HP消費率

スキルパラメータ:
    -----EP獲得量-----
    float skillEP                                 スキル 獲得EP
    -----命中回数-----
    int skillHitCount                             スキル 命中回数
    -----バフパラメータ-----
    int skillDmgBoostBuffDuration                 スキル バフ ダメージ増加持続時間
    -----その他-----
    float skillHpConsumeRate                      スキル HP消費率

必殺技パラメータ:
    -----EP獲得量-----
    float ultEP                                   必殺技 獲得EP
    -----靭性削り量-----
    float ultReduction                            必殺技 靭性削り

天賦パラメータ:
    -----EP獲得量-----
    float followUpEP                              追加攻撃 獲得EP
    -----靭性削り量-----
    float followUpReduction                       追加攻撃 靭性削り
    -----命中回数-----
    int followUpHitCount                          追加攻撃 命中回数
    -----チャージスタック-----
    int giftMaxStack                              追加攻撃 チャージスタック最大数
    int giftResetStack                            追加攻撃 チャージスタックリセット値
    -----その他-----
    float ultHpMaxRate                            必殺技 戦闘中に失ったHP最大率
    float ultHpConsumeRate                        必殺技 HP消費率
    float ultHpClearRate_Off                      必殺技 HP消費率オフ時のクリア率
    float followUpHpHealRate                      追加攻撃 HP回復率

追加能力1:
    float ultHpClearRate_On                       追加能力1 必殺技のHP消費率オン時のクリア率
追加能力2:
    float additional2HpBoost                      追加能力2 HP増加率
    float additional2HealedHp                     追加能力2 治療量参照 -> 必殺技の累計値に加算される割合
追加能力3:
    float additional3FollowUpBoost                追加能力3 追加攻撃ダメージ増加率
    float additional3Ep                           追加能力3 EP回復量
*/
