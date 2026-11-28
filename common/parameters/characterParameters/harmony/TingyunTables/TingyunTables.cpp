#include "TingyunTables.h"

TingyunTables::TingyunTables() {}

TingyunTables::~TingyunTables() {}

void TingyunTables::Inititalize(Status* status) {
	tingyun_BasicTrajectoryTable.Initialize({ 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f }, status->basicTrajectory);
	tingyun_SkillAttackTrajectoryTable.Initialize({ 0.25f, 0.275f, 0.30f, 0.325f, 0.35f, 0.375f, 0.4063f, 0.4375f, 0.4688f, 0.50f, 0.525f, 0.55f }, status->skillTrajectory);
	tingyun_SkillAttackLimitTrajectoryTable.Initialize({ 0.15f, 0.16f, 0.17f, 0.18f, 0.19f, 0.20f, 0.2125f, 0.225f, 0.2375f, 0.25f, 0.26f, 0.27f }, status->skillTrajectory);
	tingyun_SkillAdditionalTrajectoryTable.Initialize({ 0.20f, 0.22f, 0.24f, 0.26f, 0.28f, 0.30f, 0.325f, 0.35f, 0.375f, 0.40f, 0.42f, 0.44f }, status->skillTrajectory);
	tingyun_UltTrajectoryTable.Initialize({ 0.20f, 0.23f, 0.26f, 0.29f, 0.32f, 0.35f, 0.3875f, 0.425f, 0.4625f, 0.50f, 0.53f, 0.56f }, status->ultTrajectory);
	tingyun_GiftTrajectoryTable.Initialize({ 0.30f, 0.33f, 0.36f, 0.39f, 0.42f, 0.45f, 0.4875f, 0.525f, 0.5625f, 0.60f, 0.63f, 0.66f }, status->giftTrajectory);
}
