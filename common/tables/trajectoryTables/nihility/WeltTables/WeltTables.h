#pragma once

#include "../../CharacterTrajectoryTable.h"

class WeltTables : public CharacterTrajectoryTable {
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
