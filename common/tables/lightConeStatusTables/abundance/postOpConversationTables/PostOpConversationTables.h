#pragma once

#include "../../../LightConeTable.h"
class PostOpConversationTables : public LightConeTable {
public:
    PostOpConversationTables();
    ~PostOpConversationTables();

    void Inititalize(int* level) override;
    
    TrajectoryTable PostOpConversation_EnergyRegeneRateTable;
    TrajectoryTable PostOpConversation_HealingBoostTable;
};
