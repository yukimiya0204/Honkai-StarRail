#include "ClaraTables.h"

ClaraTables::ClaraTables() {}

ClaraTables::~ClaraTables() {}

void ClaraTables::Inititalize(Status* status) {
	Clara_BasicTrajectoryTable.Initialize({ 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f }, status->BasicTrajectory);
	Clara_SkillTrajectoryTable.Initialize({ 0.60f, 0.66f, 0.72f, 0.78f, 0.84f, 0.90f, 0.975f, 1.05f, 1.125f, 1.20f, 1.26f, 1.32f }, status->SkillTrajectory);
	Clara_SkillSvargTrajectoryTable.Initialize({ 0.60f, 0.66f, 0.72f, 0.78f, 0.84f, 0.90f, 0.975f, 1.05f, 1.125f, 1.20f, 1.26f, 1.32f }, status->ClaraSkillSvargTrajectory);
	Clara_UltDmgReduceTrajectoryTable.Initialize({ 0.15f, 0.16f, 0.17f, 0.18f, 0.19f, 0.20f, 0.2125f, 0.225f, 0.2375f, 0.25f, 0.26f, 0.27f }, status->ClaraUltDmgReduceTrajectory);
	Clara_UltSvargTrajectoryTable.Initialize({ 0.96f, 1.024f, 1.088f, 1.152f, 1.216f, 1.28f, 1.36f, 1.44f, 1.52f, 1.60f, 1.664f, 1.728f }, status->ClaraUltSvargTrajectory);
	Clara_GiftTrajectoryTable.Initialize({ 0.80f, 0.88f, 0.96f, 1.04f, 1.12f, 1.20f, 1.30f, 1.40f, 1.50f, 1.60f, 1.68f, 1.76f }, status->GiftTrajectory);
}
