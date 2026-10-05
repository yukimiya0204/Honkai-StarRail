#pragma once

#include "../../CharacterTrajectoryTable.h"

class KafkaTables : public CharacterTrajectoryTable {
public:
	KafkaTables();
	~KafkaTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Kafka_BasicTrajectoryTable;
	TrajectoryTable Kafka_SkillTrajectoryTable;
	TrajectoryTable Kafka_SkillAdjacentTrajectoryTable;
	TrajectoryTable Kafka_SkillDoTTrajectoryTable;
	TrajectoryTable Kafka_SkillDoTAdjacentTrajectoryTable;
	TrajectoryTable Kafka_UltTrajectoryTable;
	TrajectoryTable Kafka_UltDoTQuickDebuffTrajectoryTable;
	TrajectoryTable Kafka_UltDoTDebuffTrajectoryTable;
	TrajectoryTable Kafka_GiftTrajectoryTable;
};
