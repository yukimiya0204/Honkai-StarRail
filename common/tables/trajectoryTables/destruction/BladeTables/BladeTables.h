#pragma once

#include "../../CharacterTrajectoryTable.h"

class BladeTables : public CharacterTrajectoryTable {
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
};
