#pragma once

#include "../../../CharacterTable.h"

class BladeTables : public CharacterTable {
public:
	BladeTables();
	~BladeTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Blade_BasicTrajectoryTable;
    TrajectoryTable Blade_EnhancedBasicTrajectoryTable;
    TrajectoryTable Blade_EnhancedBasicAdjacentTrajectoryTable;
    TrajectoryTable Blade_SkillTrajectoryTable;
    TrajectoryTable Blade_UltTrajectoryTable;
    TrajectoryTable Blade_UltHpTotalTrajectoryTable;
    TrajectoryTable Blade_UltAdjacentTrajectoryTable;
    TrajectoryTable Blade_UltAdjacentHpTotalTrajectoryTable;
    TrajectoryTable Blade_FollowUpTrajectoryTable;

    // Basic attack parameters
    inline float getBasicAttackEP() { return basicAttackEP; }
    inline float getEnhancedBasicAttackEP() { return enhancedBasicAttackEP; }
    inline float getBasicAttackReduction() { return basicAttackReduction; }
    inline float getEnhancedBasicAttackReduction_Main() { return enhancedBasicAttackReduction_Main; }
    inline float getEnhancedBasicAttackReduction_Adjacent() { return enhancedBasicAttackReduction_Adjacent; }
    inline float getBasicAttackHitCount() { return BasicAttackHitCount; }
    inline float getEnhancedBasicHitCount() { return EnhancedBasicHitCount; }
    inline float getBasicHpConsumeRate() { return basicHpConsumeRate; }

    // Skill parameters
    inline float getSkillEP() { return skillEP; }
    inline float getSkillHitCount() { return skillHitCount; }
    inline int getSkillDmgBoostBuffDuration() { return skillDmgBoostBuffDuration; }
    inline float getSkillHpConsumeRate() { return skillHpConsumeRate; }

    // Ult parameters
    inline float getUltEP() { return ultEP; }
    inline float getUltReduction() { return ultReduction; }

    // Gift parameters
    inline int getGiftMaxStack() { return giftMaxStack; }
    inline int getGiftResetStack() { return giftResetStack; }
    inline float getFollowUpEP() { return followUpEP; }
    inline float getFollowUpHitCount() { return FollowUpHitCount; }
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
    // buff parameters

    // gained EP parameters
    float basicAttackEP = 20.0f;
    float enhancedBasicAttackEP = 30.0f;

    // hit count parameters
    int BasicAttackHitCount = 2;
    int EnhancedBasicHitCount = 2;

    // reduced toughness parameters
    float basicAttackReduction = 10.0f;
    float enhancedBasicAttackReduction_Main = 30.0f;
    float enhancedBasicAttackReduction_Adjacent = 10.0f;

    // others parameters
    float basicHpConsumeRate = 0.10f;

//Skill parameters
    // buff parameters
    int skillDmgBoostBuffDuration = 3;

    //character charge stack

    // gained EP parameters
    float skillEP = 30.0f;

    // hit count parameters
    int skillHitCount = 3;

    // reduced toughness parameters

    // others parameters
    float skillHpConsumeRate = 0.30f;

//Ult parameters
    // buff parameters

    // character charge stack

    // gained EP parameters
    float ultEP = 5.0f;

    // hit count parameters

    // reduced toughness parameters
    float ultReduction = 10.0f;

    // others parameters

//Gift parameters
    // buff parameters

    // character charge stack
    int giftMaxStack = 5;
    int giftResetStack = 0;

    // gained EP parameters
    float followUpEP = 10.0f;

    // hit count parameters
    int FollowUpHitCount = 3;

    // reduced toughness parameters
    float followUpReduction = 10.0f;

    // others parameters
    float ultHpMaxRate = 0.90f;
    float ultHpConsumeRate = 0.50f;
    float ultHpClearRate_Off = 0.0f;
    float followUpHpHealRate = 0.25f;


// additional ability parameters
    // additional1
    float ultHpClearRate_On = 0.5f;
    // additional2
    float additional2HpBoost = 0.20f;
    float additional2HealedHp = 0.25f;
    // additional3
    float additional3FollowUpBoost = 0.20f;
    float additional3Ep = 15.0f;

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
    float basicAttackEP                           通常攻撃獲得EP
    float enhancedBasicAttackEP                   強化通常攻撃獲得EP
    -----靭性削り量-----
    float basicAttackReduction                    通常攻撃靭性削り
    float enhancedBasicAttackReduction_Main       強化通常攻撃靭性削り
    float enhancedBasicAttackReduction_Adjacent   強化通常攻撃隣接靭性削り
    -----命中回数-----
    float BasicAttackHitCount                     通常攻撃命中回数
    float EnhancedBasicHitCount                   強化通常攻撃命中回数
    -----その他-----
    float basicHpConsumeRate                      通常攻撃HP消費率

スキルパラメータ:
    -----EP獲得量-----
    float skillEP                                 スキル獲得EP
    -----命中回数-----
    float skillHitCount                           スキル命中回数
    -----バフパラメータ-----
    int skillDmgBoostBuffDuration                 スキルダメージ増加バフ持続時間
    -----その他-----
    float skillHpConsumeRate                      スキルHP消費率

必殺技パラメータ:
    -----EP獲得量-----
    float ultEP                                   必殺技獲得EP
    -----靭性削り量-----
    float ultReduction                            必殺技靭性削り

天賦パラメータ:
    -----EP獲得量-----
    float followUpEP                              追加攻撃獲得EP
    -----靭性削り量-----
    float followUpReduction                       追加攻撃靭性削り
    -----命中回数-----
    float FollowUpHitCount                        追加攻撃命中回数
    -----チャージスタック-----
    int giftMaxStack                              追加攻撃チャージスタック最大数
    int giftResetStack                            追加攻撃チャージスタックリセット値
    -----その他-----
    float ultHpMaxRate                            必殺技戦闘中に失ったHP最大率
    float ultHpConsumeRate                        必殺技HP消費率
    float ultHpClearRate_Off                      必殺技HP消費率オフ時のクリア率
    float followUpHpHealRate                      追加攻撃HP回復率

追加能力1:
    float ultHpClearRate_On                       必殺技HP消費率オン時のクリア率
追加能力2:
    float additional2HpBoost                      追加能力2のHP増加率
    float additional2HealedHp                     追加能力2治療量参照 -> 必殺技の累計値に加算される割合
追加能力3:
    float additional3FollowUpBoost                追加攻撃ダメージ増加率
    float additional3Ep                           追加能力3のEP回復量
*/
