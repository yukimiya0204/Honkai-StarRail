#include "PostOpConversationTables.h"

PostOpConversationTables::PostOpConversationTables() = default;
PostOpConversationTables::~PostOpConversationTables() = default;

void PostOpConversationTables::Inititalize(int* level)
{
    PostOpConversation_EnergyRegenRateTable.Initialize({0.08f, 0.10f, 0.12f, 0.14f, 0.16f}, *level);
    PostOpConversation_HealingBoostTable.Initialize({0.12f, 0.15f, 0.18f, 0.21f, 0.24f}, *level);
}
