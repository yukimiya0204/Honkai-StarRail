#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class TomorrowTogetherTables : public lightconeTable {
public:
    TomorrowTogetherTables();
    ~TomorrowTogetherTables();

    void Inititalize(int* level) override;

private:
};
