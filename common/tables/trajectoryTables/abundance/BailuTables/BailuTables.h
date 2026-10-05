#pragma once

#include "../../CharacterTrajectoryTable.h"
class BailuTables : public CharacterTrajectoryTable {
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
};


