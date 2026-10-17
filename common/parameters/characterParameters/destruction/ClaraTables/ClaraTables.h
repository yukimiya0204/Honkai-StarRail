#pragma once

#include "../../../CharacterTable.h"

class ClaraTables : public CharacterTable {
public:
	ClaraTables();
	~ClaraTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Clara_BasicTrajectoryTable;
	TrajectoryTable Clara_SkillTrajectoryTable;
	TrajectoryTable Clara_SkillSvargTrajectoryTable;
	TrajectoryTable Clara_UltDmgReduceTrajectoryTable;
	TrajectoryTable Clara_UltSvargTrajectoryTable;
	TrajectoryTable Clara_GiftTrajectoryTable;
};
