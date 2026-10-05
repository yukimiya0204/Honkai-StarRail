#pragma once

#include "../../CharacterTrajectoryTable.h"

class BronyaTables : public CharacterTrajectoryTable {
public:
	BronyaTables();
	~BronyaTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Bronya_BasicTrajectoryTable;
	TrajectoryTable Bronya_SkillTrajectoryTable;
	TrajectoryTable Bronya_UltAtttackBoostTrajectoryTable;
	TrajectoryTable Bronya_UltCritDmgTrajectoryTable;
	TrajectoryTable Bronya_UltConstantCritDmgTrajectoryTable;
	TrajectoryTable Bronya_GiftTrajectoryTable;
};
