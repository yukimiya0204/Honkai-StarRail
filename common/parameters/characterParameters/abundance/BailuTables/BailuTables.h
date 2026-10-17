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

    // gained EP parameters
    float basicAttackEP;
    float skillEP;
    float ultEP;

    //reduced toughness parameters
    float basicAttackReduction;

    // hit count parameters
    float skillHitCount;
    // buff parameters
    float ultBuffValue;
    int ultBuffDuration;
    float Additional1BuffValue;
    int Additional1BuffDuration;
    float Additional3BuffValue;

    // others parameters
    float SkillHealMultiplier;

};

/*
BailuTables contains all the trajectory tables related to the character Bailu's parameter.
Tables: 
    Bailu_BasicTrajectoryTable              軌跡: 通常攻撃　攻撃力参照％
    Bailu_SkillTrajectoryTable              軌跡: スキル回復　最大HP参照％
    Bailu_SkillValueTrajectoryTable 　　    軌跡: スキル回復　定数
    Bailu_UltTrajectoryTable                軌跡: 必殺技回復　最大HP参照％
    Bailu_UltValueTrajectoryTable           軌跡: 必殺技回復　定数
    Bailu_GiftTrajectoryTable               軌跡: 天賦回復　　最大HP参照％
    Bailu_GiftValueTrajectoryTable          軌跡: 天賦回復　　定数
    Bailu_GiftForDeathTrajectoryTable       軌跡: 死亡時復活回復　最大HP参照％
    Bailu_GiftForDeathValueTrajectoryTable  軌跡: 死亡時復活回復　定数



SkillHitCount 
*/

