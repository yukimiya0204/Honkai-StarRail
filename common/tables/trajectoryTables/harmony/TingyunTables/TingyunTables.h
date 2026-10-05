#pragma once

#include "../../CharacterTrajectoryTable.h"

class TingyunTables : public CharacterTrajectoryTable {
public:
	TingyunTables();
	~TingyunTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Tingyun_BasicTrajectoryTable;
	TrajectoryTable Tingyun_SkillAttackTrajectoryTable;
	TrajectoryTable Tingyun_SkillAttackLimitTrajectoryTable;
	TrajectoryTable Tingyun_SkillAdditionalTrajectoryTable;
	TrajectoryTable Tingyun_UltTrajectoryTable;
	TrajectoryTable Tingyun_GiftTrajectoryTable;
};
