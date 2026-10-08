#pragma once

#include "../../CharacterTrajectoryTable.h"

class HimekoTables : public CharacterTrajectoryTable {
public:
	HimekoTables();
	~HimekoTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Himeko_BasicTrajectoryTable;
	TrajectoryTable Himeko_SkillSingleTrajectoryTable;
	TrajectoryTable Himeko_SkillAdjacentTrajectoryTable;
	TrajectoryTable Himeko_UltTrajectoryTable;
	TrajectoryTable Himeko_GiftTrajectoryTable;
};
