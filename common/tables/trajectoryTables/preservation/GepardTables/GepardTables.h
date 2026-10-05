#pragma once

#include "../../CharacterTrajectoryTable.h"

class GepardTables : public CharacterTrajectoryTable {
public:
	GepardTables();
	~GepardTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Gepard_BasicTrajectoryTable;
	TrajectoryTable Gepard_SkillTrajectoryTable;
	TrajectoryTable Gepard_SkillAdditionalDamageTrajectoryTable;
	TrajectoryTable Gepard_UltDefenseTrajectoryTable;
	TrajectoryTable Gepard_UltDefenseValueTrajectoryTable;
	TrajectoryTable Gepard_GiftTrajectoryTable;
};
