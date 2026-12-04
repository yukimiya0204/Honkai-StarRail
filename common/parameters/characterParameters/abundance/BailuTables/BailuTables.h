#pragma once

#include "../../../CharacterTable.h"
//@class : BailuTables :
//
//@class : detail
// @@
//
//@class public
// @func : getBasicTrajectoryMultiplier
// @func : Get
// @func : getBasicAttackEP
// @func : getBasicAttackReduction
// @func : getSkillTrajectoryMultiplier
// @func : getSkillValueTrajectoryMultiplier
// @func : getSkillEP
// @func : getSkillHitCount
// @func : getSkillHealMultiplier
// @func : getUltTrajectoryMultiplier
// @func : getUltValueTrajectoryMultiplier
// @func : getUltEP
// @func : getUltBuffDuration
// @func : getFollowUpTrajectoryMultiplier
// @func : getGiftValueTrajectoryMultiplier
// @func : getGiftForDeathTrajectoryMultiplier
// @func : getGiftForDeathValueTrajectoryMultiplier
// @func : getAdditional1BuffValue
// @func : getAdditional1BuffDuration
// @func : getUltBuffAbleCount_Off
// @func : getUltBuffAbleCount_On
// @func : getAdditional3BuffValue

class BailuTables : public CharacterTable {
public:
    BailuTables();
    ~BailuTables();
    void Inititalize(Status* status) override;


    // Basic attack parameters
    inline float getBasicTrajectoryMultiplier() const { return bailu_BasicTrajectoryTable.Get(); }
    inline float getBasicAttackEP() { return basicAttackEP; }
    inline float getBasicAttackReduction() { return basicAttackReduction; }

    // Skill parameters
    inline float getSkillTrajectoryMultiplier() const { return bailu_SkillTrajectoryTable.Get(); }
    inline float getSkillValueTrajectoryMultiplier() const { return bailu_SkillValueTrajectoryTable.Get(); }
    inline float getSkillEP() { return skillEP; }
    inline float getSkillHitCount() { return skillHitCount; }
    inline float getSkillHealMultiplier() { return skillHealMultiplier; }

    // Ult parameters
    inline float getUltTrajectoryMultiplier() const { return bailu_UltTrajectoryTable.Get(); }
    inline float getUltValueTrajectoryMultiplier() const { return bailu_UltValueTrajectoryTable.Get(); }
    inline float getUltEP() { return ultEP; }
    inline int getUltBuffDuration() { return ultBuffDuration; }

    // Gift parameters
    inline float getFollowUpTrajectoryMultiplier() const { return bailu_GiftTrajectoryTable.Get(); }
    inline float getGiftValueTrajectoryMultiplier() const { return bailu_GiftValueTrajectoryTable.Get(); }
    inline float getGiftForDeathTrajectoryMultiplier() const { return bailu_GiftForDeathTrajectoryTable.Get(); }
    inline float getGiftForDeathValueTrajectoryMultiplier() const { return bailu_GiftForDeathValueTrajectoryTable.Get(); }

    // Additional ability parameters
    // Additional ability 1
    inline float getAdditional1BuffValue() { return additional1BuffValue; }
    inline int getAdditional1BuffDuration() { return additional1BuffDuration; }
    // Additional ability 2
    inline int getUltBuffAbleCount_Off() { return ultBuffAbleCount_Off; }
    inline int getUltBuffAbleCount_On() { return ultBuffAbleCount_On; }
    // Additional ability 3
    inline float getAdditional3BuffValue() { return additional3BuffValue; }

private:
//Basic attack parameters
    // trajectory multiplier parameters
    TrajectoryTable bailu_BasicTrajectoryTable;
    // buff parameters

    // gained EP parameters
    const float basicAttackEP = 20.0f;

    // hit count parameters

    // reduced toughness parameters
    const float basicAttackReduction = 10.0f;

    // others parameters

//Skill parameters
    // trajectory multiplier parameters
    TrajectoryTable bailu_SkillTrajectoryTable;
    TrajectoryTable bailu_SkillValueTrajectoryTable;
    // buff parameters

    //character charge stack

    // gained EP parameters
    const float skillEP = 30.0f;

    // hit count parameters
    const float skillHitCount = 2;

    // reduced toughness parameters

    // others parameters
    const float skillHealMultiplier = 0.15f;

//Ult parameters
    // trajectory multiplier parameters
    TrajectoryTable bailu_UltTrajectoryTable;
    TrajectoryTable bailu_UltValueTrajectoryTable;
    // buff parameters
    const int ultBuffAbleCount_Off = 2;               
    // character charge stack

    // gained EP parameters
    const float ultEP = 5.0f;

    // hit count parameters

    // reduced toughness parameters

    // others parameters
    const int ultBuffDuration = 2;

//Gift parameters
    // trajectory multiplier parameters
    TrajectoryTable bailu_GiftTrajectoryTable;
    TrajectoryTable bailu_GiftValueTrajectoryTable;
    TrajectoryTable bailu_GiftForDeathTrajectoryTable;
    TrajectoryTable bailu_GiftForDeathValueTrajectoryTable;
    // buff parameters

    // character charge stack

    // gained EP parameters

    // hit count parameters

    // reduced toughness parameters

    // others parameters

// additional ability parameters
    // additional1
    const float additional1BuffValue = 0.10f;
    const int additional1BuffDuration = 2;

    // additional2
    const int ultBuffAbleCount_On = 3;

    // additional3
    const float additional3BuffValue = 0.10f;

    // others parameters

};

/*
BailuTables contains all the trajectory tables related to the character Bailu's parameter.
Tables: 

    Bailu_BasicTrajectoryTable                  軌跡: 通常攻撃　攻撃力参照％
    Bailu_SkillTrajectoryTable                  軌跡: スキル回復　最大HP参照％
    Bailu_SkillValueTrajectoryTable             軌跡: スキル回復　定数
    Bailu_UltTrajectoryTable                    軌跡: 必殺技回復　最大HP参照％
    Bailu_UltValueTrajectoryTable               軌跡: 必殺技回復　定数
    Bailu_GiftTrajectoryTable                   軌跡: 天賦回復　最大HP参照％
    Bailu_GiftValueTrajectoryTable              軌跡: 天賦回復　定数
    Bailu_GiftForDeathTrajectoryTable           軌跡: 死亡時復活回復　最大HP参照％
    Bailu_GiftForDeathValueTrajectoryTable      軌跡: 死亡時復活回復　定数

通常攻撃パラメータ:

    -----バフパラメータ-----

    -----チャージスタック-----

    -----EP獲得量-----
    float basicAttackEP                         通常攻撃 獲得EP

    -----命中回数-----

    -----靭性削り量-----
    float basicAttackReduction                  通常攻撃 靭性削り

    -----その他-----

スキルパラメータ:

    -----バフパラメータ-----

    -----チャージスタック-----

    -----EP獲得量-----
    float skillEP                               スキル 獲得EP

    -----命中回数-----
    float skillHitCount                         スキル 命中回数

    -----靭性削り量-----

    -----その他-----
    float skillHealMultiplier                   スキル 回復減衰率

必殺技パラメータ:

    -----バフパラメータ-----
    int ultBuffAbleCount_Off                    必殺技 バフ 適用回数(追加能力2オフ時)

    -----チャージスタック-----

    -----EP獲得量-----
    float ultEP                                 必殺技 獲得EP

    -----命中回数-----

    -----靭性削り量-----

    -----その他-----
    int ultBuffDuration                         必殺技 バフ 継続ターン

天賦パラメータ:

    -----バフパラメータ-----

    -----チャージスタック-----

    -----EP獲得量-----

    -----命中回数-----

    -----靭性削り量-----

    -----その他-----

追加能力1:
    float additional1BuffValue                  追加能力1 バフ なんの値
    int additional1BuffDuration                 追加能力1 バフ なんの持続時間

追加能力2:
    int ultBuffAbleCount_On                     追加能力2 必殺技 バフ適用回数（追加能力2オン時）

追加能力3:
    float additional3BuffValue                  追加能力3 バフ値

そのほか:
    （該当する個別パラメータなし）
*/
