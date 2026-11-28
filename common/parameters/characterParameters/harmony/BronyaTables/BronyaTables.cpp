#include "BronyaTables.h"

BronyaTables::BronyaTables() {}

BronyaTables::~BronyaTables() {}

void BronyaTables::Inititalize(Status* status) {
	bronya_BasicTrajectoryTable.Initialize({ 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f }, status->basicTrajectory);
	bronya_SkillTrajectoryTable.Initialize({ 0.33f, 0.363f, 0.396f, 0.429f, 0.462f, 0.495f, 0.5363f, 0.5775f, 0.6188f, 0.66f, 0.693f, 0.726f }, status->skillTrajectory);
	bronya_UltAtttackBoostTrajectoryTable.Initialize({ 0.33f, 0.352f, 0.374f, 0.396f, 0.418f, 0.44f, 0.4675f, 0.495f, 0.5225f, 0.55f, 0.572f, 0.594f }, status->ultTrajectory);
	bronya_UltCritDmgTrajectoryTable.Initialize({ 0.12f, 0.124f, 0.128f, 0.132f, 0.136f, 0.14f, 0.145f, 0.15f, 0.155f, 0.16f, 0.164f, 0.168f }, status->ultTrajectory);
	bronya_UltConstantCritDmgTrajectoryTable.Initialize({ 0.12f, 0.128f, 0.136f, 0.144f, 0.152f, 0.16f, 0.17f, 0.18f, 0.19f, 0.20f, 0.208f, 0.216f }, status->ultTrajectory);
	bronya_GiftTrajectoryTable.Initialize({ 0.15f, 0.165f, 0.18f, 0.195f, 0.21f, 0.225f, 0.24375f, 0.2625f, 0.28125f, 0.30f, 0.315f, 0.33f }, status->giftTrajectory);
}
