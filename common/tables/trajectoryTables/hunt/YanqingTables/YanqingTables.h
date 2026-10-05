#pragma once

#include "../../CharacterTrajectoryTable.h"

class YanqingTables : public CharacterTrajectoryTable {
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
