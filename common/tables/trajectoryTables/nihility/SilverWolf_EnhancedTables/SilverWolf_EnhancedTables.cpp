#include "SilverWolf_EnhancedTables.h"

SilverWolf_EnhancedTables::SilverWolf_EnhancedTables() {}

SilverWolf_EnhancedTables::~SilverWolf_EnhancedTables() {}

void SilverWolf_EnhancedTables::Inititalize(Status* status) {
	SilverWolf_Enhanced_BasicTrajectoryTable.Initialize({ 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f }, status->BasicTrajectory);
	SilverWolf_Enhanced_SkillTrajectoryTable.Initialize({ 1.10f, 1.21f, 1.32f, 1.43f, 1.54f, 1.65f, 1.7875f, 1.925f, 2.0625f, 2.20f, 2.31f, 2.42f }, status->SkillTrajectory);
	SilverWolf_Enhanced_SkillBaseRateTrajectoryTable.Initialize({ 1.00f, 1.10f, 1.20f, 1.30f, 1.40f, 1.50f, 1.625f, 1.75f, 1.875f, 2.00f, 2.10f, 2.20f }, status->SkillTrajectory);
	SilverWolf_Enhanced_SkillAllElementResDownTrajectoryTable.Initialize({ 0.10f, 0.11f, 0.12f, 0.13f, 0.14f, 0.15f, 0.1625f, 0.175f, 0.1875f, 0.20f, 0.21f, 0.22f }, status->SkillTrajectory);
	SilverWolf_Enhanced_UltTrajectoryTable.Initialize({ 0.30f, 0.32f, 0.34f, 0.36f, 0.38f, 0.40f, 0.425f, 0.45f, 0.475f, 0.50f, 0.52f, 0.54f }, status->UltTrajectory);
	SilverWolf_Enhanced_UltBaseRateTrajectoryTable.Initialize({ 2.10f, 2.24f, 2.38f, 2.52f, 2.66f, 2.80f, 2.975f, 3.15f, 3.325f, 3.50f, 3.64f, 3.78f }, status->UltTrajectory);
	SilverWolf_Enhanced_UltDefDownTrajectoryTable.Initialize({ 0.10f, 0.11f, 0.12f, 0.13f, 0.14f, 0.15f, 0.1625f, 0.175f, 0.1875f, 0.20f, 0.21f, 0.22f }, status->UltTrajectory);
	SilverWolf_Enhanced_GiftAtkDownTrajectoryTable.Initialize({ 0.15f, 0.155f, 0.16f, 0.165f, 0.17f, 0.175f, 0.18125f, 0.1875f, 0.19375f, 0.20f, 0.205f, 0.21f }, status->GiftTrajectory);
	SilverWolf_Enhanced_GiftDefDownTrajectoryTable.Initialize({ 0.15f, 0.165f, 0.18f, 0.195f, 0.21f, 0.225f, 0.24375f, 0.2625f, 0.28125f, 0.30f, 0.315f, 0.33f }, status->GiftTrajectory);
	SilverWolf_Enhanced_GiftSpdDownTrajectoryTable.Initialize({ 0.50f, 0.51f, 0.52f, 0.53f, 0.54f, 0.55f, 0.5625f, 0.575f, 0.5875f, 0.60f, 0.61f, 0.62f }, status->GiftTrajectory);
	SilverWolf_Enhanced_GiftBaseRateTrajectoryTable.Initialize({ 0.25f, 0.275f, 0.30f, 0.325f, 0.35f, 0.375f, 0.40625f, 0.4375f, 0.46875f, 0.50f, 0.525f, 0.55f }, status->GiftTrajectory);
}
