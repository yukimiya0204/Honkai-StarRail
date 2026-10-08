#include "CarveTheMoonWeaveTheClouds.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

CarveTheMoonWeaveTheClouds::CarveTheMoonWeaveTheClouds(int rank)
{
    id = LIGHTCONE_ID_Carve_The_Moon_Weave_The_Clouds;
    name = "Carve the Moon, Weave the Clouds";
    classkey = "CarveTheMoonWeaveTheClouds";
    this->rank = rank;
    path = PATH_HARMONY;
}

float CarveTheMoonWeaveTheClouds::getAtkBoost() const
{
    const float table[] = {0.10f, 0.125f, 0.15f, 0.175f, 0.20f};
    return table[rank - 1];
}

float CarveTheMoonWeaveTheClouds::getCritDmgBoost() const
{
    const float table[] = {0.12f, 0.15f, 0.18f, 0.21f, 0.24f};
    return table[rank - 1];
}

float CarveTheMoonWeaveTheClouds::getEnergyRegenBoost() const
{
    const float table[] = {0.06f, 0.075f, 0.09f, 0.105f, 0.12f};
    return table[rank - 1];
}

void CarveTheMoonWeaveTheClouds::onMyTurnStart(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    int effect = RandomGen::getRandomInt(Effect::EFFECT_ATK_UP, Effect::EFFECT_ENERGY_REGEN_UP);
    while (effect == previousEffect) effect = RandomGen::getRandomInt(Effect::EFFECT_ATK_UP, Effect::EFFECT_ENERGY_REGEN_UP);
    previousEffect = effect;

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
            buff.value = getAtkBoost();
        } else if (effect == EFFECT_CRIT_DMG_UP) {
            member->removeBuffByBuffId(BUFFID_CARVE_THE_MOON_CRIT_DMG_UP);
            buff.buffId = BUFFID_CARVE_THE_MOON_CRIT_DMG_UP;
            buff.type = BUFF_CRIT_DMG_UP;
            buff.value = getCritDmgBoost();
        } else if (effect == EFFECT_ENERGY_REGEN_UP) {
            member->removeBuffByBuffId(BUFFID_CARVE_THE_MOON_ENERGY_REGEN_UP);
            buff.buffId = BUFFID_CARVE_THE_MOON_ENERGY_REGEN_UP;
            buff.type = BUFF_ENERGY_REGENE_UP;
            buff.value = getEnergyRegenBoost();
        }
        member->addBuff(buff);
    }
}

void CarveTheMoonWeaveTheClouds::onWarmerDeath(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(previousEffect == EFFECT_ATK_UP) 
    {
        character->removeBuffByBuffId(BUFFID_CARVE_THE_MOON_ATK_UP);
    } 
    else if (previousEffect == EFFECT_CRIT_DMG_UP) 
    {
        character->removeBuffByBuffId(BUFFID_CARVE_THE_MOON_CRIT_DMG_UP);
    } 
    else if(previousEffect == EFFECT_ENERGY_REGEN_UP) 
    {
        character->removeBuffByBuffId(BUFFID_CARVE_THE_MOON_ENERGY_REGEN_UP);
    }
}