#pragma once

#include "../../../CharacterTable.h"

class SilverWolf_EnhancedTables : public CharacterTable {
public:
	SilverWolf_EnhancedTables();
	~SilverWolf_EnhancedTables();
	void Inititalize(Status* status) override;

	TrajectoryTable SilverWolf_Enhanced_BasicTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_SkillTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_SkillBaseRateTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_SkillAllElementResDownTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_UltTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_UltBaseRateTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_UltDefDownTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_GiftAtkDownTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_GiftDefDownTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_GiftSpdDownTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_GiftBaseRateTrajectoryTable;
};
