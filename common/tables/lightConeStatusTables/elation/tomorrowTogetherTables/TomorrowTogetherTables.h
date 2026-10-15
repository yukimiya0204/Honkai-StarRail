#pragma once

#include "../../../LightConeTable.h"

class TomorrowTogetherTables : public LightConeTable {
public:
    TomorrowTogetherTables();
    ~TomorrowTogetherTables();

    void Inititalize(int* level) override;

private:
};
