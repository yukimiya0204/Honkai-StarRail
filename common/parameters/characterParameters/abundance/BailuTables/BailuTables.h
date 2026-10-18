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
    // Basic attack parameters
    float basicAttackEP = 20.0f;
    float basicAttackReduction = 10.0f;

    // Skill parameters
    float skillEP = 30.0f;
    float skillHitCount = 2;
    float skillHealMultiplier = 0.15f;

    // Ult parameters
    float ultEP = 5.0f;
    int ultBuffDuration = 2;

    // Additional ability parameters
    // Additional ability 1
    float additional1BuffValue = 0.10f;
    int additional1BuffDuration = 2;
    // Additional ability 2
    int ultBuffAbleCount_Off = 2;
    int ultAbleCount_On = 3;
    // Additional ability 3
    float additional3BuffValue = 0.10f;

};

/*
BailuTables contains all the trajectory tables related to the character Bailu's parameter.
Tables: 
通常攻撃パラメータ:
    Bailu_BasicTrajectoryTable                軌跡: 通常攻撃　攻撃力参照％
    float basicAttackEP                       通常攻撃獲得EP
    float basicAttackReduction                通常攻撃靭性削り

スキルパラメータ:
    Bailu_SkillTrajectoryTable                軌跡: スキル回復　最大HP参照％
    Bailu_SkillValueTrajectoryTable           軌跡: スキル回復　定数
    float skillEP                             スキル獲得EP
    float skillHitCount                       スキル命中回数
    float skillHealMultiplier                 スキル回復減衰率

必殺技パラメータ:
    Bailu_UltTrajectoryTable                  軌跡: 必殺技回復　最大HP参照％
    Bailu_UltValueTrajectoryTable             軌跡: 必殺技回復　定数
    float ultEP                               必殺技獲得EP
    int ultBuffDuration                       必殺技バフ持続時間

天賦パラメータ:
    Bailu_GiftTrajectoryTable                 軌跡: 天賦回復　最大HP参照％
    Bailu_GiftValueTrajectoryTable            軌跡: 天賦回復　定数
    Bailu_GiftForDeathTrajectoryTable         軌跡: 死亡時復活回復　最大HP参照％
    Bailu_GiftForDeathValueTrajectoryTable    軌跡: 死亡時復活回復　定数

追加能力パラメータ:
    -----追加能力1-----
    float additional1BuffValue                追加1バフ値
    int additional1BuffDuration               追加1バフ持続時間
    -----追加能力2-----
    int ultBuffAbleCount_Off                  必殺技バフ適用回数（追加能力2オフ時）
    int ultAbleCount_On                       必殺技バフ適用回数（追加能力2オン時）
    -----追加能力3-----
    float additional3BuffValue                追加3バフ値

そのほか:
    （該当する個別パラメータなし）
*/
