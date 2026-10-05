#pragma once

#include "../../CharacterTrajectoryTable.h"

class ClaraTables : public CharacterTrajectoryTable {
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
