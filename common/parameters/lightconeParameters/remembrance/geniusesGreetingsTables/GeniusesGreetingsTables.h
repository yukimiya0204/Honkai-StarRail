#pragma once

#include "../../../LightconeTable.h"

class GeniusesGreetingsTables : public lightconeTable {
public:
    GeniusesGreetingsTables();
    ~GeniusesGreetingsTables();

    void Inititalize(int* level) override;

private:
};
