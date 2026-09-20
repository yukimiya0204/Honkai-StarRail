#include "DataBank.h"
#include "../../../character/Character.h"

DataBank::DataBank(int rank)
{
    id = LIGHTCONE_ID_Data_Bank;
    name = "Data Bank";
    classkey = "DataBank";
    this->rank = rank;
    path = PATH_ERUDITION;
    DmgBoost = getDmgBoost();
}

float DataBank::getDmgBoost() const
{
    const float table[] = {0.28f, 0.35f, 0.42f, 0.49f, 0.56f};
    return table[rank - 1];
}

void DataBank::onEquip(Character* character)
{
    character->status.Ult_DMG_Boost += DmgBoost;
}
