#pragma once

#include "../../LightCone.h"

class SeeYouAtTheEnd : public LightCone {
public:
    SeeYouAtTheEnd(int rank);
    void onEquip(Character* character) override;
private:
    float getCritDmgBoost() const;
    float getDmgBoost() const;
};