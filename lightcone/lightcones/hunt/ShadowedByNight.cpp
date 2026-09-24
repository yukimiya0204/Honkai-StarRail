#include "ShadowedByNight.h"
#include "../../../character/Character.h"

ShadowedByNight::ShadowedByNight(int rank)
{
    id = LIGHTCONE_ID_Shadowed_By_Night;
    name = "Shadowed by Night";
    classkey = "ShadowedByNight";
    this->rank = rank;
    path = PATH_THEHUNT;
}

float ShadowedByNight::getBreakEffect() const
{
    const float table[] = {0.28f, 0.35f, 0.42f, 0.49f, 0.56f};
    return table[rank - 1];
}

float ShadowedByNight::getSpdBoost() const
{
    const float table[] = {0.08f, 0.09f, 0.10f, 0.11f, 0.12f};
    return table[rank - 1];
}

void ShadowedByNight::onEquip(Character* character)
{
    BuffEntry buff = {};
    buff.sourceId = id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_SHADOWED_BY_NIGHT_BREAK_EFFECT_UP;
    buff.type = BUFF_BREAK_EFFECT_UP;
    buff.isChar = true;
    buff.value = getBreakEffect();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void ShadowedByNight::grantSpdBoost(Character* character)
{
    BuffEntry buff = {};
    buff.sourceId = id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_SHADOWED_BY_NIGHT_SPD_UP;
    buff.type = BUFF_SPD_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.value = getSpdBoost();
    buff.duration = 2;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;
    character->removeBuffByBuffId(BUFFID_SHADOWED_BY_NIGHT_SPD_UP);
    character->addBuff(buff);
}

void ShadowedByNight::onBattleStart(Character* character, BattleContext&)
{
    if(isActivated) return;
    grantSpdBoost(character);
    isActivated = true;
}

void ShadowedByNight::onWarmerBreakEff(Character* character, BattleContext&, Enemy*)
{
    if(isActivated) return;
    grantSpdBoost(character);
    isActivated = true;
}

void ShadowedByNight::onMyTurnStart(Character* character, BattleContext& ctx)
{
    if(isActivated)
    {
        isActivated = false;
    }
}