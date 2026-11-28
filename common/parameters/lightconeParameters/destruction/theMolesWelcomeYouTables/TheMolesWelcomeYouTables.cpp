#include "TheMolesWelcomeYouTables.h"

TheMolesWelcomeYouTables::TheMolesWelcomeYouTables() = default;
TheMolesWelcomeYouTables::~TheMolesWelcomeYouTables() = default;

void TheMolesWelcomeYouTables::Inititalize(int* level)
{
    theMolesWelcomeYou_AtkBoostTable.Initialize({0.12f, 0.15f, 0.18f, 0.21f, 0.24f}, *level);
}
