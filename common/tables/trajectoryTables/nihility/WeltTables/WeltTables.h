#pragma once

#include "../../../CharacterTable.h"

class WeltTables : public CharacterTable {
public:
	WeltTables();
	~WeltTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Welt_BasicTrajectoryTable;
	TrajectoryTable Welt_SkillTrajectoryTable;
	TrajectoryTable Welt_SkillSpdDownTrajectoryTable;
	TrajectoryTable Welt_UltTrajectoryTable;
	TrajectoryTable Welt_UltActionPointDownTrajectoryTable;
	TrajectoryTable Welt_GiftTrajectoryTable;
};
