#pragma once

#include "../../CharacterTrajectoryTable.h"

class SilverWolfTables : public CharacterTrajectoryTable {
public:
	SilverWolfTables();
	~SilverWolfTables();
	void Inititalize(Status* status) override;

	TrajectoryTable SilverWolf_BasicTrajectoryTable;
	TrajectoryTable SilverWolf_SkillTrajectoryTable;
	TrajectoryTable SilverWolf_SkillBaseRateTrajectoryTable;
	TrajectoryTable SilverWolf_SkillAllElementResDownTrajectoryTable;
	TrajectoryTable SilverWolf_UltTrajectoryTable;
	TrajectoryTable SilverWolf_UltBaseRateTrajectoryTable;
	TrajectoryTable SilverWolf_UltDefDownTrajectoryTable;
	TrajectoryTable SilverWolf_GiftAtkDownTrajectoryTable;
	TrajectoryTable SilverWolf_GiftDefDownTrajectoryTable;
	TrajectoryTable SilverWolf_GiftSpdDownTrajectoryTable;
	TrajectoryTable SilverWolf_GiftBaseRateTrajectoryTable;
};
