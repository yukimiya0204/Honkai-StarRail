#pragma once

#include "../../../CharacterTable.h"

class ClaraTables : public CharacterTable {
public:
	ClaraTables();
	~ClaraTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Clara_BasicTrajectoryTable;
	TrajectoryTable Clara_SkillTrajectoryTable;
	TrajectoryTable Clara_SkillSvargTrajectoryTable;
	TrajectoryTable Clara_UltDmgReduceTrajectoryTable;
	TrajectoryTable Clara_UltSvargTrajectoryTable;
	TrajectoryTable Clara_GiftTrajectoryTable;

    // Basic attack parameters
    inline float getBasicAttackEP() { return basicAttackEP; }
    inline float getBasicAttackHitCount() { return BasicAttackHitCount; }
    inline float getBasicAttackReduction() { return basicAttackReduction; }

    // Skill parameters
    inline float getSkillEP() { return skillEP; }
    inline float getSkillHitCount() { return skillHitCount; }
    inline float getSkillReduction() { return skillReduction; }

    // Ult parameters
    inline int getUltDmgMitigrationBuffDuration() { return ultDmgMitigrationBuffDuration; }
    inline float getUltAggroUpBuffValue() { return ultAggroUpBuffValue; }
    inline int getUltAggroUpBuffDuration() { return ultAggroUpBuffDuration; }
    inline int getUltCounterAttackStackBuffDuration() { return ultCounterAttackStackBuffDuration; }
    inline int getUltCounterAttackStackBuffStack() { return ultCounterAttackStackBuffStack; }
    inline float getUltEP() { return ultEP; }

    // Gift parameters
    inline float getGiftDmgMitigrationBuffValue() { return giftDmgMitigrationBuffValue; }
    inline float getFollowUpEP() { return followUpEP; }
    inline float getEnhancedFollowUpEP() { return enhancedFollowUpEP; }
    inline float getFollowUpReduction() { return followUpReduction; }
    inline float getEnhancedFollowUpReduction() { return enhancedFollowUpReduction; }

    // Additional ability parameters
    // Additional ability 1
    inline float getUltHpClearRate_On() { return ultHpClearRate_On; }
    // Additional ability 2
    inline float getAdditional2HpBoost() { return additional2HpBoost; }
    inline float getAdditional2HealedHp() { return additional2HealedHp; }
    // Additional ability 3
    inline float getAdditional3BuffValue() { return additional3BuffValue; }

private:
//Basic attack parameters
    // buff parameters

    // gained EP parameters
    float basicAttackEP = 10.0f;

    // hit count parameters
    float BasicAttackHitCount = 2;

    // reduced toughness parameters
    float basicAttackReduction = 10.0f;

    // others parameters

//Skill parameters
    // buff parameters

    //character charge stack

    // gained EP parameters
    float skillEP = 30.0f;

    // hit count parameters
    float skillHitCount = 4;

    // reduced toughness parameters
    float skillReduction = 10.0f;

    // others parameters

//Ult parameters
    // buff parameters
    int ultDmgMitigrationBuffDuration = 2;
    float ultAggroUpBuffValue = 5.0f;
    int ultAggroUpBuffDuration = 2;
    int ultCounterAttackStackBuffDuration = 2;
    int ultCounterAttackStackBuffStack = 2;

    // character charge stack

    // gained EP parameters
    float ultEP = 5.0f;

    // hit count parameters

    // reduced toughness parameters

    // others parameters

//Gift parameters
    // buff parameters
    float giftDmgMitigrationBuffValue = 0.10f;

    // character charge stack

    // gained EP parameters
    float followUpEP = 5.0f;
    float enhancedFollowUpEP = 5.0f;

    // hit count parameters

    // reduced toughness parameters
    float followUpReduction = 10.0f;
    float enhancedFollowUpReduction = 10.0f;

    // others parameters


// additional ability parameters
    // additional1
    float ultHpClearRate_On = 0.5f;

    // additional2
    float additional2Res

    // additional3
    float additional3BuffValue = 0.30f;

    // others parameters
};

/*
ClaraTables contains all the trajectory tables related to the character Clara's parameter.
Tables: 
    Clara_BasicTrajectoryTable                    軌跡: 通常攻撃　攻撃力参照％
    Clara_SkillTrajectoryTable                    軌跡: 強化通常攻撃　攻撃力参照％
    Clara_SkillSvargTrajectoryTable               軌跡: 強化通常攻撃　隣接攻撃力参照％
    Clara_UltDmgReduceTrajectoryTable             軌跡: スキルバフ   与ダメージ割合％
    Clara_UltSvargTrajectoryTable                 軌跡: 必殺技回復　最大HP参照％_メイン
    Clara_GiftTrajectoryTable                     軌跡: 追加攻撃　　最大HP参照％

通常攻撃パラメータ:
    -----EP獲得量-----
    float basicAttackEP                           通常攻撃獲得EP
    -----靭性削り量-----
    float basicAttackReduction                    通常攻撃靭性削り
    -----命中回数-----
    float BasicAttackHitCount                     通常攻撃命中回数
    -----その他-----
    通常攻撃HP消費率

スキルパラメータ:
    -----EP獲得量-----
    float skillEP                                 スキル獲得EP
    -----命中回数-----
    float skillHitCount                           スキル命中回数
    -----バフパラメータ-----
    スキルダメージ増加バフ持続時間
    -----靭性削り量-----
    float skillReduction
    -----その他-----
    スキルHP消費率

必殺技パラメータ:
    -----EP獲得量-----
    float ultEP                                   必殺技獲得EP
    -----靭性削り量-----
    必殺技靭性削り
    -----バフパラメータ-----
    int ultDmgMitigrationBuffDuration
    float ultAggroUpBuffValue
    int ultAggroUpBuffDuration
    int ultCounterAttackStackBuffDuration
    int ultCounterAttackStackBuffStack

天賦パラメータ:
    -----EP獲得量-----
    float followUpEP                              追加攻撃獲得EP
    float enhancedFollowUpEP
    -----靭性削り量-----
    float followUpReduction                       追加攻撃靭性削り
    float enhancedFollowUpReduction
    -----命中回数-----
    追加攻撃命中回数
    -----チャージスタック-----
    追加攻撃チャージスタック最大数
    追加攻撃チャージスタックリセット値
    -----バフパラメータ-----
    float giftDmgMitigrationBuffValue
    -----その他-----
    必殺技戦闘中に失ったHP最大率
    必殺技HP消費率
    必殺技HP消費率オフ時のクリア率
    追加攻撃HP回復率

追加能力1:
    float ultHpClearRate_On                       必殺技HP消費率オン時のクリア率
追加能力2:
    float additional2HpBoost                      追加能力2のHP増加率
    float additional2HealedHp                     追加能力2治療量参照 -> 必殺技の累計値に加算される割合
追加能力3:
    float additional3BuffValue                    追加攻撃ダメージ増加率
    追加能力3のEP回復量
*/

