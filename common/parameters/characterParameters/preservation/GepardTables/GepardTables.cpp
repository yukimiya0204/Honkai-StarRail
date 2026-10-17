#include "GepardTables.h"

GepardTables::GepardTables() {}

GepardTables::~GepardTables() {}

void GepardTables::Inititalize(Status* status) {
	Gepard_BasicTrajectoryTable.Initialize({ 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f }, status->BasicTrajectory);
	Gepard_SkillTrajectoryTable.Initialize({ 1.00f, 1.10f, 1.20f, 1.30f, 1.40f, 1.50f, 1.625f, 1.75f, 1.875f, 2.00f, 2.10f, 2.20f }, status->SkillTrajectory);
	Gepard_SkillAdditionalDamageTrajectoryTable.Initialize({ 0.30f, 0.33f, 0.36f, 0.39f, 0.42f, 0.45f, 0.4875f, 0.525f, 0.5625f, 0.60f, 0.63f, 0.66f }, status->SkillTrajectory);
	Gepard_UltDefenseTrajectoryTable.Initialize({ 0.30f, 0.31875f, 0.3375f, 0.35625f, 0.375f, 0.39f, 0.405f, 0.42f, 0.435f, 0.45f, 0.465f, 0.48f }, status->UltTrajectory);
	Gepard_UltDefenseValueTrajectoryTable.Initialize({ 150.0f, 240.0f, 307.5f, 375.0f, 420.0f, 465.0f, 498.75f, 532.5f, 566.25f, 600.0f, 633.75f, 667.5f }, status->UltTrajectory);
	Gepard_GiftTrajectoryTable.Initialize({ 0.25f, 0.275f, 0.30f, 0.325f, 0.35f, 0.375f, 0.40625f, 0.4375f, 0.46875f, 0.50f, 0.525f, 0.55f }, status->GiftTrajectory);
}
