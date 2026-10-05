#pragma once

#include "../../CharacterTrajectoryTable.h"

class SeeleTables : public CharacterTrajectoryTable {
public:
	SeeleTables();
	~SeeleTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Seele_BasicTrajectoryTable;
	TrajectoryTable Seele_SkillTrajectoryTable;
	TrajectoryTable Seele_UltTrajectoryTable;
	TrajectoryTable Seele_GiftTrajectoryTable;
};
