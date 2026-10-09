#pragma once

#include "../../../CharacterTable.h"

class YanqingTables : public CharacterTable {
public:
	YanqingTables();
	~YanqingTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Yanqing_BasicTrajectoryTable;
	TrajectoryTable Yanqing_SkillTrajectoryTable;
	TrajectoryTable Yanqing_UltTrajectoryTable;
	TrajectoryTable Yanqing_UltCritDmgTrajctoryTable;
	TrajectoryTable Yanqing_GiftCritRateTrajectoryTable;
	TrajectoryTable Yanqing_GiftCritDmgTrajectoryTable;
	TrajectoryTable Yanqing_GiftFixedRateTrajectoryTable;
	TrajectoryTable Yanqing_GiftFollowUpTrajectoryTable;
	TrajectoryTable Yanqing_GiftAdditionalTrajectoryTable;
};
