#include "WeltTables.h"

WeltTables::WeltTables() {}

WeltTables::~WeltTables() {}

void WeltTables::Inititalize(Status* status) {
	welt_BasicTrajectoryTable.Initialize({ 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f }, status->basicTrajectory);
	welt_SkillTrajectoryTable.Initialize({ 0.36f, 0.396f, 0.432f, 0.468f, 0.504f, 0.54f, 0.585f, 0.63f, 0.675f, 0.72f, 0.756f, 0.792f }, status->skillTrajectory);
	welt_SkillSpdDownTrajectoryTable.Initialize({ 0.65f, 0.66f, 0.67f, 0.68f, 0.69f, 0.70f, 0.7125f, 0.725f, 0.7375f, 0.75f, 0.76f, 0.77f }, status->skillTrajectory);
	welt_UltTrajectoryTable.Initialize({ 0.90f, 0.96f, 1.02f, 1.08f, 1.14f, 1.20f, 1.275f, 1.35f, 1.425f, 1.50f, 1.56f, 1.62f }, status->ultTrajectory);
	welt_UltActionPointDownTrajectoryTable.Initialize({ 0.06f, 0.066f, 0.072f, 0.078f, 0.084f, 0.09f, 0.098f, 0.105f, 0.113f, 0.12f, 0.126f, 0.132f }, status->ultTrajectory);
	welt_GiftTrajectoryTable.Initialize({ 0.50f, 0.55f, 0.60f, 0.65f, 0.70f, 0.75f, 0.813f, 0.875f, 0.938f, 1.00f, 1.05f, 1.10f }, status->giftTrajectory);
}
