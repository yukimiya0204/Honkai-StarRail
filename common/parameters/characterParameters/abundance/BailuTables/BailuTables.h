#pragma once

#include "../../../CharacterTable.h"
class BailuTables : public CharacterTable {
public:
    BailuTables();
    ~BailuTables();
    void Inititalize(Status* status) override;

    TrajectoryTable Bailu_BasicTrajectoryTable;
    TrajectoryTable Bailu_SkillTrajectoryTable;
    TrajectoryTable Bailu_SkillValueTrajectoryTable;
    TrajectoryTable Bailu_UltTrajectoryTable;
    TrajectoryTable Bailu_UltValueTrajectoryTable;
    TrajectoryTable Bailu_GiftTrajectoryTable;
    TrajectoryTable Bailu_GiftValueTrajectoryTable;
    TrajectoryTable Bailu_GiftForDeathTrajectoryTable;
    TrajectoryTable Bailu_GiftForDeathValueTrajectoryTable;

    // Basic attack parameters
    inline float getBasicAttackEP() { return basicAttackEP; }
    inline float getBasicAttackReduction() { return basicAttackReduction; }

    // Skill parameters
    inline float getSkillEP() { return skillEP; }
    inline float getSkillHitCount() { return skillHitCount; }
    inline float getSkillHealMultiplier() { return skillHealMultiplier; }

    // Ult parameters
    inline float getUltEP() { return ultEP; }
    inline int getUltBuffDuration() { return ultBuffDuration; }

    // Additional ability parameters
    // Additional ability 1
    inline float getAdditional1BuffValue() { return additional1BuffValue; }
    inline int getAdditional1BuffDuration() { return additional1BuffDuration; }
    // Additional ability 2
    inline int getUltBuffAbleCount_Off() { return ultBuffAbleCount_Off; }
    inline int getUltAbleCount_On() { return ultAbleCount_On; }
    // Additional ability 3
    inline float getAdditional3BuffValue() { return additional3BuffValue; }

private:
//Basic attack parameters
    // buff parameters

    // gained EP parameters
    float basicAttackEP = 20.0f;

    // hit count parameters

    // reduced toughness parameters
    float basicAttackReduction = 10.0f;

    // others parameters

//Skill parameters
    // buff parameters

    //character charge stack

    // gained EP parameters
    float skillEP = 30.0f;

    // hit count parameters
    float skillHitCount = 2;

    // reduced toughness parameters

    // others parameters
    float skillHealMultiplier = 0.15f;

//Ult parameters
    // buff parameters

    // character charge stack

    // gained EP parameters
    float ultEP = 5.0f;

    // hit count parameters

    // reduced toughness parameters

    // others parameters
    int ultBuffDuration = 2;

//Gift parameters
    // buff parameters

    // character charge stack

    // gained EP parameters

    // hit count parameters

    // reduced toughness parameters

    // others parameters

// additional ability parameters
    // additional1
    float additional1BuffValue = 0.10f;
    int additional1BuffDuration = 2;

    // additional2
    int ultBuffAbleCount_Off = 2;
    int ultAbleCount_On = 3;

    // additional3
    float additional3BuffValue = 0.10f;

    // others parameters

};

/*
BailuTables contains all the trajectory tables related to the character Bailu's parameter.
Tables: 

    Bailu_BasicTrajectoryTable                軌跡: 通常攻撃　攻撃力参照％

    Bailu_SkillTrajectoryTable                軌跡: スキル回復　最大HP参照％
    Bailu_SkillValueTrajectoryTable           軌跡: スキル回復　定数

    Bailu_UltTrajectoryTable                  軌跡: 必殺技回復　最大HP参照％
    Bailu_UltValueTrajectoryTable             軌跡: 必殺技回復　定数

    Bailu_GiftTrajectoryTable                 軌跡: 天賦回復　最大HP参照％
    Bailu_GiftValueTrajectoryTable            軌跡: 天賦回復　定数
    Bailu_GiftForDeathTrajectoryTable         軌跡: 死亡時復活回復　最大HP参照％
    Bailu_GiftForDeathValueTrajectoryTable    軌跡: 死亡時復活回復　定数

通常攻撃パラメータ:

    -----バフパラメータ-----

    -----チャージスタック-----

    -----EP獲得量-----
    float basicAttackEP                       通常攻撃獲得EP

    -----命中回数-----

    -----靭性削り量-----
    float basicAttackReduction                通常攻撃靭性削り

    -----その他-----

スキルパラメータ:

    -----バフパラメータ-----

    -----チャージスタック-----

    -----EP獲得量-----
    float skillEP                             スキル獲得EP

    -----命中回数-----
    float skillHitCount                       スキル命中回数

    -----靭性削り量-----

    -----その他-----
    float skillHealMultiplier                 スキル回復減衰率

必殺技パラメータ:

    -----バフパラメータ-----
    int ultBuffDuration                       必殺技バフ持続時間

    -----チャージスタック-----

    -----EP獲得量-----
    float ultEP                               必殺技獲得EP

    -----命中回数-----

    -----靭性削り量-----

    -----その他-----

天賦パラメータ:

    -----バフパラメータ-----

    -----チャージスタック-----

    -----EP獲得量-----

    -----命中回数-----

    -----靭性削り量-----

    -----その他-----

追加能力1:
    float additional1BuffValue                追加1バフ値
    int additional1BuffDuration               追加1バフ持続時間

追加能力2:
    int ultBuffAbleCount_Off                  必殺技バフ適用回数（追加能力2オフ時）
    int ultAbleCount_On                       必殺技バフ適用回数（追加能力2オン時）

追加能力3:
    float additional3BuffValue                追加3バフ値

そのほか:
    （該当する個別パラメータなし）
*/

