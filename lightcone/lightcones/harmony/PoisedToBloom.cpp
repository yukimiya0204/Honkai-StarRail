#include "PoisedToBloom.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

PoisedToBloom::PoisedToBloom(int rank)
{
    id = LIGHTCONE_ID_Poised_To_Bloom;
    name = "Poised to Bloom";
    classkey = "PoisedToBloom";
    this->rank = rank;
    path = PATH_HARMONY;
}


float PoisedToBloom::getAtkBoost() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

float PoisedToBloom::getCritDmgBoost() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

void PoisedToBloom::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_POISED_TO_BLOOM_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = getAtkBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void PoisedToBloom::onBattleStart(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Character*> samePathMembers;
    int samePathCount = 0;

    for (Character* member : party) {
        if(member->lightCone->id == id) return;
        if (member->path == character->path) 
        {
            samePathCount++;
            samePathMembers.push_back(member);
        }
    }

    if (samePathCount < threshold) return;

    for (Character* member : samePathMembers) {

        BuffEntry buff = {};
        buff.sourceId = character->id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_POISED_TO_BLOOM_CRIT_DMG_UP;
        buff.type = BUFF_CRIT_DMG_UP;
        buff.isChar = true;
        buff.value = getCritDmgBoost();
        buff.duration = -1;
        buff.stack = -1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
        member->addBuff(buff);
    }
}