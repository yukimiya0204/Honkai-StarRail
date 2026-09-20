#pragma once

#include "../../LightCone.h"

class DataBank : public LightCone {
public:
    DataBank(int rank);

    void onEquip(Character* character) override;

private:
    float getUltDmgBoost() const;

};
