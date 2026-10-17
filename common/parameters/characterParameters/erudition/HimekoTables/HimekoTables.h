#pragma once

#include "../../../CharacterTable.h"

class HimekoTables : public CharacterTable {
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
