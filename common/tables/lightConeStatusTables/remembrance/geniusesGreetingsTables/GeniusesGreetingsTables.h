#pragma once

#include "../../../LightConeTable.h"

class GeniusesGreetingsTables : public LightConeTable {
public:
    GeniusesGreetingsTables();
    ~GeniusesGreetingsTables();

    void Inititalize(int* level) override;

private:
};
