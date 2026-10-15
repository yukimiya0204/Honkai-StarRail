#pragma once

#include "../../../LightConeTable.h"

class ALittleGetawayTables : public LightConeTable {
public:
    ALittleGetawayTables();
    ~ALittleGetawayTables();

    void Inititalize(int* level) override;

private:
};
