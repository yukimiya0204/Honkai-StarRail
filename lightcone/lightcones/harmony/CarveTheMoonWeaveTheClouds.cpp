#include "CarveTheMoonWeaveTheClouds.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

CarveTheMoonWeaveTheClouds::CarveTheMoonWeaveTheClouds(int rank)
{
    id = lightcone_ID_Carve_The_Moon_Weave_The_Clouds;
    name = "Carve the Moon, Weave the Clouds";
    classkey = "CarveTheMoonWeaveTheClouds";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_HARMONY;
}







void CarveTheMoonWeaveTheClouds::onMyTurnStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    int effect = RandomGen::getRandomInt(Effect::EFFECT_ATK_UP, Effect::EFFECT_ENERGY_REGEN_UP);
    while (effect == mTable.getPreviousEffect()) effect = RandomGen::getRandomInt(Effect::EFFECT_ATK_UP, Effect::EFFECT_ENERGY_REGEN_UP);
    mTable.getPreviousEffect() = effect;

    for (Character* member : ctx.getParty()) 
    {
        BuffEntry buff = {};
        buff.sourceId = character->id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.isOwnBuff = true;
        buff.isChar = true;
        buff.duration = -1;
        buff.stack = -1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;

        if (effect == EFFECT_ATK_UP) {
            member->removeBuffByBuffId(BUFFID_CARVE_THE_MOON_ATK_UP);
            buff.buffId = BUFFID_CARVE_THE_MOON_ATK_UP;
            buff.type = BUFF_ATK_UP;
            buff.value = mTable.getAtkBoostTables();
        } else if (effect == EFFECT_CRIT_DMG_UP) {
            member->removeBuffByBuffId(BUFFID_CARVE_THE_MOON_CRIT_DMG_UP);
            buff.buffId = BUFFID_CARVE_THE_MOON_CRIT_DMG_UP;
            buff.type = BUFF_CRIT_DMG_UP;
            buff.value = mTable.getCritDmgBoostTables();
        } else if (effect == EFFECT_ENERGY_REGEN_UP) {
            member->removeBuffByBuffId(BUFFID_CARVE_THE_MOON_ENERGY_REGEN_UP);
            buff.buffId = BUFFID_CARVE_THE_MOON_ENERGY_REGEN_UP;
            buff.type = BUFF_ENERGY_REGENE_UP;
            buff.value = mTable.getEnergyRegenBoostTables();
        }
        member->addBuff(buff);
    }
}

void CarveTheMoonWeaveTheClouds::onWarmerDeath(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(mTable.getPreviousEffect() == EFFECT_ATK_UP) 
    {
        character->removeBuffByBuffId(BUFFID_CARVE_THE_MOON_ATK_UP);
    } 
    else if (mTable.getPreviousEffect() == EFFECT_CRIT_DMG_UP) 
    {
        character->removeBuffByBuffId(BUFFID_CARVE_THE_MOON_CRIT_DMG_UP);
    } 
    else if(mTable.getPreviousEffect() == EFFECT_ENERGY_REGEN_UP) 
    {
        character->removeBuffByBuffId(BUFFID_CARVE_THE_MOON_ENERGY_REGEN_UP);
    }
}