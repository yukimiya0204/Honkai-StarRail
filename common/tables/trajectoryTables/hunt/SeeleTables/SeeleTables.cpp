#include "SeeleTables.h"

SeeleTables::SeeleTables() {}

SeeleTables::~SeeleTables() {}

void SeeleTables::Inititalize(Status* status) {
	Seele_BasicTrajectoryTable.Initialize({ 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f }, status->BasicTrajectory);
	Seele_SkillTrajectoryTable.Initialize({ 1.80f, 1.98f, 2.16f, 2.34f, 2.52f, 2.70f, 2.925f, 3.15f, 3.375f, 3.60f, 3.78f, 3.96f }, status->SkillTrajectory);
	Seele_UltTrajectoryTable.Initialize({ 3.60f, 3.96f, 4.32f, 4.68f, 5.04f, 5.40f, 5.85f, 6.30f, 6.75f, 7.20f, 7.56f, 7.92f }, status->UltTrajectory);
	Seele_GiftTrajectoryTable.Initialize({ 0.40f, 0.44f, 0.48f, 0.52f, 0.56f, 0.60f, 0.65f, 0.70f, 0.75f, 0.80f, 0.84f, 0.88f }, status->GiftTrajectory);
}
