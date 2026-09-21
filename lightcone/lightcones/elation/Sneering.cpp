#include "Sneering.h"
#include "../../../character/Character.h"

Sneering::Sneering(int rank)
{
    id = 251;
    name = "Sneering";
    classkey = "Sneering";
    this->rank = rank;
}

void Sneering::onEquip(Character* character)
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    character->status.CritDmg += table[rank - 1];
}
