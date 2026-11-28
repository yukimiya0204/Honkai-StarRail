#include "KafkaTables.h"

KafkaTables::KafkaTables() {}

KafkaTables::~KafkaTables() {}

void KafkaTables::Inititalize(Status* status) {
	kafka_BasicTrajectoryTable.Initialize({ 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f }, status->basicTrajectory);
	kafka_SkillTrajectoryTable.Initialize({ 1.10f, 1.21f, 1.32f, 1.43f, 1.54f, 1.65f, 1.7875f, 1.925f, 2.0625f, 2.20f, 2.31f, 2.42f }, status->skillTrajectory);
	kafka_SkillAdjacentTrajectoryTable.Initialize({ 0.30f, 0.33f, 0.36f, 0.39f, 0.42f, 0.45f, 0.48750f, 0.525f, 0.5625f, 0.60f, 0.63f, 0.66f }, status->skillTrajectory);
	kafka_SkillDoTTrajectoryTable.Initialize({ 0.60f, 0.615f, 0.63f, 0.645f, 0.66f, 0.675f, 0.69375f, 0.7125f, 0.73125f, 0.75f, 0.765f, 0.78f }, status->skillTrajectory);
	kafka_SkillDoTAdjacentTrajectoryTable.Initialize({ 0.40f, 0.41f, 0.42f, 0.43f, 0.44f, 0.45f, 0.46250f, 0.475f, 0.48750f, 0.50f, 0.51f, 0.52f }, status->skillTrajectory);
	kafka_UltTrajectoryTable.Initialize({ 0.48f, 0.512f, 0.544f, 0.576f, 0.608f, 0.64f, 0.68f, 0.72f, 0.76f, 0.80f, 0.832f, 0.864f }, status->ultTrajectory);
	kafka_UltDoTQuickDebuffTrajectoryTable.Initialize({ 1.00f, 1.02f, 1.04f, 1.06f, 1.08f, 1.10f, 1.125f, 1.15f, 1.175f, 1.20f, 1.22f, 1.24f }, status->ultTrajectory);
	kafka_UltDoTDebuffTrajectoryTable.Initialize({ 1.16f, 1.26875f, 1.3775f, 1.48625f, 1.595f, 1.758125f, 1.975625f, 2.2475f, 2.57375f, 2.90f, 3.041375f, 3.18275f }, status->ultTrajectory);
	kafka_GiftTrajectoryTable.Initialize({ 0.42f, 0.518f, 0.616f, 0.714f, 0.812f, 0.91f, 1.0325f, 1.155f, 1.2775f, 1.40f, 1.498f, 1.596f }, status->giftTrajectory);
}
