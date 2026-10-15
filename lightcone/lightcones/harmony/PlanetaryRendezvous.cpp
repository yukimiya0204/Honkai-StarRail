#include "PlanetaryRendezvous.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

PlanetaryRendezvous::PlanetaryRendezvous(int rank)
{
    id = LIGHTCONE_ID_Planetary_Rendezvous;
    name = "Planetary Rendezvous";
    classkey = "PlanetaryRendezvous";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_HARMONY;
}



void PlanetaryRendezvous::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_PLANETARY_RENDEZVOUS_DMG_UP_EXPLAIN;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isChar = true;
    buff.value = mTable.getDmgBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void PlanetaryRendezvous::onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(character->element == ctx.getCharacterByLightConeId(id)->element && !isActivated) 
    {
    isActivated = true;
        
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_PLANETARY_RENDEZVOUS_DMG_UP;
    buff.type = BUFF_ALL_DMG_UP;
    buff.isChar = true;
    buff.value = mTable.getDmgBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
    }
}