#pragma once

#include "../../../LightconeTable.h"

class MushyShroomysAdventuresTables : public lightconeTable {
public:
    MushyShroomysAdventuresTables();
    ~MushyShroomysAdventuresTables();

    void Inititalize(int* level) override;

private:
};
