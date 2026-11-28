#include "BailuTables.h"

BailuTables::BailuTables() {}

BailuTables::~BailuTables() {}

void BailuTables::Inititalize(Status* status) {

    bailu_BasicTrajectoryTable.Initialize({ 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f }, status->basicTrajectory);
    bailu_SkillTrajectoryTable.Initialize({ 0.078f, 0.083f, 0.088f, 0.093f, 0.098f, 0.101f, 0.105f, 0.109f, 0.113f, 0.117f, 0.121f, 0.125f }, status->skillTrajectory);
    bailu_SkillValueTrajectoryTable.Initialize({ 78.0f, 124.8f, 159.9f, 195.0f, 218.4f, 241.8f, 259.35f, 276.9f, 294.45f, 312.0f, 329.55f, 347.1f }, status->skillTrajectory);
    bailu_UltTrajectoryTable.Initialize({ 0.09f, 0.095625f, 0.10125f, 0.106875f, 0.1125f, 0.117f, 0.1215f, 0.126f, 0.1305f, 0.135f, 0.1395f, 0.144f }, status->ultTrajectory);
    bailu_UltValueTrajectoryTable.Initialize({ 90.0f, 144.0f, 184.5f, 225.0f, 252.0f, 279.0f, 299.25f, 319.5f, 339.75f, 360.0f, 380.25f, 400.5f }, status->ultTrajectory);
    bailu_GiftTrajectoryTable.Initialize({ 0.036f, 0.03825f, 0.0405f, 0.04275f, 0.045f, 0.0468f, 0.0486f, 0.0504f, 0.0522f, 0.054f, 0.0558f, 0.0576f }, status->giftTrajectory);
    bailu_GiftValueTrajectoryTable.Initialize({ 36.0f, 57.6f, 73.8f, 90.0f, 100.8f, 111.6f, 119.7f, 127.8f, 135.9f, 144.0f, 152.1f, 160.2f }, status->giftTrajectory);
    bailu_GiftForDeathTrajectoryTable.Initialize({ 0.12f, 0.1275f, 0.135f, 0.1425f, 0.15f, 0.156f, 0.162f, 0.168f, 0.174f, 0.18f, 0.186f, 0.192f }, status->giftTrajectory);
    bailu_GiftForDeathValueTrajectoryTable.Initialize({ 120.0f, 192.0f, 246.0f, 300.0f, 336.0f, 372.0f, 399.0f, 426.0f, 453.0f, 480.0f, 507.0f, 534.0f }, status->giftTrajectory);

    
}
