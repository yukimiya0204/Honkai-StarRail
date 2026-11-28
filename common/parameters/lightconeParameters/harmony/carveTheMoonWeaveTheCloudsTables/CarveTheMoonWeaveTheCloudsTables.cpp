#include "CarveTheMoonWeaveTheCloudsTables.h"

CarveTheMoonWeaveTheCloudsTables::CarveTheMoonWeaveTheCloudsTables() = default;
CarveTheMoonWeaveTheCloudsTables::~CarveTheMoonWeaveTheCloudsTables() = default;

void CarveTheMoonWeaveTheCloudsTables::Inititalize(int* level)
{
    carveTheMoonWeaveTheClouds_AtkBoostTable.Initialize({0.10f, 0.125f, 0.15f, 0.175f, 0.20f}, *level);
    carveTheMoonWeaveTheClouds_CritDmgBoostTable.Initialize({0.12f, 0.15f, 0.18f, 0.21f, 0.24f}, *level);
    carveTheMoonWeaveTheClouds_EnergyRegenBoostTable.Initialize({0.06f, 0.075f, 0.09f, 0.105f, 0.12f}, *level);
}
