#pragma once

#include "../../LightCone.h"

class LandausChoice : public LightCone {
public:
    LandausChoice(int rank);
    void onEquip(Character* character) override;
private:
    float getAggroAndMigrationBoost() const;
};