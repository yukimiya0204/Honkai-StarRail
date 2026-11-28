#include "TheBirthOfTheSelfTables.h"

TheBirthOfTheSelfTables::TheBirthOfTheSelfTables() = default;
TheBirthOfTheSelfTables::~TheBirthOfTheSelfTables() = default;

void TheBirthOfTheSelfTables::Inititalize(int* level)
{
    theBirthOfTheSelf_FollowDmgBoostTable.Initialize({0.24f, 0.30f, 0.36f, 0.42f, 0.48f}, *level);
}
