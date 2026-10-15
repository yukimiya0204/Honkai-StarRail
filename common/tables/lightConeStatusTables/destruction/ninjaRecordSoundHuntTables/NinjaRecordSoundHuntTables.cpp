#include "NinjaRecordSoundHuntTables.h"

NinjaRecordSoundHuntTables::NinjaRecordSoundHuntTables() = default;
NinjaRecordSoundHuntTables::~NinjaRecordSoundHuntTables() = default;

void NinjaRecordSoundHuntTables::Inititalize(int* level)
{
    NinjaRecordSoundHunt_HpRateTable.Initialize({0.12f, 0.15f, 0.18f, 0.21f, 0.24f}, *level);
    NinjaRecordSoundHunt_CritDmgBoostTable.Initialize({0.18f, 0.21f, 0.24f, 0.27f, 0.36f}, *level);
}
