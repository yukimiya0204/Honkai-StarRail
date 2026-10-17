#include "BladeTables.h"

BladeTables::BladeTables() {}

BladeTables::~BladeTables() {}

void BladeTables::Inititalize(Status* status) {
	Blade_BasicTrajectoryTable.Initialize({ 0.25f, 0.30f, 0.35f, 0.40f, 0.45f, 0.50f, 0.55f}, status->BasicTrajectory);
	Blade_EnhancedBasicTrajectoryTable.Initialize({ 0.65f, 0.78f, 0.91f, 1.04f, 1.17f, 1.30f, 1.43f }, status->BasicTrajectory);
    Blade_EnhancedBasicAdjacentTrajectoryTable.Initialize({ 0.26f, 0.312f, 0.364f, 0.416f, 0.468f, 0.52f, 0.572f }, status->BasicTrajectory);
	Blade_SkillTrajectoryTable.Initialize({ 0.12f, 0.148f, 0.176f, 0.204f, 0.232f, 0.26f, 0.295f, 0.33f, 0.365f, 0.40f, 0.428f, 0.456f }, status->SkillTrajectory);
    Blade_UltTrajectoryTable.Initialize({ 0.90f, 0.96f, 1.02f, 1.08f, 1.14f, 1.20f, 1.275f, 1.35f, 1.425f, 1.50f, 1.56f, 1.62f }, status->UltTrajectory);
    Blade_UltHpTotalTrajectoryTable.Initialize({ 0.72f, 0.768f, 0.816f, 0.864f, 0.912f, 0.96f, 1.02f, 1.08f, 1.14f, 1.20f, 1.246f, 1.296f }, status->UltTrajectory);
    Blade_UltAdjacentTrajectoryTable.Initialize({ 0.36f, 0.384f, 0.408f, 0.432f, 0.456f, 0.48f, 0.51f, 0.54f, 0.57f, 0.60f, 0.624f, 0.648f }, status->UltTrajectory);
    Blade_UltAdjacentHpTotalTrajectoryTable.Initialize({ 0.36f, 0.384f, 0.408f, 0.432f, 0.456f, 0.48f, 0.51f, 0.54f, 0.57f, 0.60f, 0.624f, 0.648f }, status->UltTrajectory);
    Blade_FollowUpTrajectoryTable.Initialize({ 0.65f, 0.715f, 0.78f, 0.845f, 0.91f, 0.975f, 1.05625f, 1.1375f, 1.21875f, 1.30f, 1.365f, 1.43f }, status->GiftTrajectory);
}
