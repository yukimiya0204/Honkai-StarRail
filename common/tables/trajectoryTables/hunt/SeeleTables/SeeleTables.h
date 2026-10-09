#pragma once

#include "../../../CharacterTable.h"

class SeeleTables : public CharacterTable {
public:
	SeeleTables();
	~SeeleTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Seele_BasicTrajectoryTable;
	TrajectoryTable Seele_SkillTrajectoryTable;
	TrajectoryTable Seele_UltTrajectoryTable;
	TrajectoryTable Seele_GiftTrajectoryTable;
};
