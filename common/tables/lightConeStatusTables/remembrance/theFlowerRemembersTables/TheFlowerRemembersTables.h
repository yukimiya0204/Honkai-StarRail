#pragma once

#include "../../../LightConeTable.h"

class TheFlowerRemembersTables : public LightConeTable {
public:
    TheFlowerRemembersTables();
    ~TheFlowerRemembersTables();

    void Inititalize(int* level) override;

private:
};
