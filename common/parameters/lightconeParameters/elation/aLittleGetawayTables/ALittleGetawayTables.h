#pragma once

#include "../../../LightconeTable.h"

class ALittleGetawayTables : public lightconeTable {
public:
    ALittleGetawayTables();
    ~ALittleGetawayTables();

    void Inititalize(int* level) override;

private:
};
