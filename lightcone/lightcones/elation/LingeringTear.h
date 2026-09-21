#pragma once

#include "../../LightCone.h"

class LingeringTear : public LightCone {
public:
    LingeringTear(int rank);
    void onEquip(Character* character) override;
private:
    
};
