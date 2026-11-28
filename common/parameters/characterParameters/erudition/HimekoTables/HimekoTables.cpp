#include "HimekoTables.h"

HimekoTables::HimekoTables() {}

HimekoTables::~HimekoTables() {}

void HimekoTables::Inititalize(Status* status) {
	himeko_BasicTrajectoryTable.Initialize({ 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f }, status->basicTrajectory);
	himeko_SkillSingleTrajectoryTable.Initialize({ 1.00f, 1.10f, 1.20f, 1.30f, 1.40f, 1.50f, 1.62f, 1.75f, 1.87f, 2.00f, 2.00f, 2.20f }, status->skillTrajectory_Main);
	himeko_SkillAdjacentTrajectoryTable.Initialize({ 0.40f, 0.44f, 0.48f, 0.52f, 0.56f, 0.60f, 0.65f, 0.70f, 0.75f, 0.80f, 0.80f, 0.88f }, status->skillTrajectory_Sub);
	himeko_UltTrajectoryTable.Initialize({ 1.38f, 1.472f, 1.564f, 1.656f, 1.748f, 1.84f, 1.955f, 2.07f, 2.185f, 2.30f, 2.392f, 2.484f }, status->ultTrajectory);
	himeko_GiftTrajectoryTable.Initialize({ 0.70f, 0.77f, 0.84f, 0.91f, 0.98f, 1.05f, 1.1375f, 1.225f, 1.3125f, 1.40f, 1.47f, 1.54f }, status->giftTrajectory);
}
