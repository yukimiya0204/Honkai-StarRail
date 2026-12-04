#include "ShadowedByNight.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

ShadowedByNight::ShadowedByNight(int rank)
{
    id = lightcone_ID_Shadowed_By_Night;
    name = "Shadowed by Night";
    classkey = "ShadowedByNight";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_THEHUNT;
}





void ShadowedByNight::onEquip(CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_SHADOWED_BY_NIGHT_BREAK_EFFECT_UP;
    buff.type = BUFF_BREAK_EFFECT_UP;
    buff.isChar = true;
    buff.value = mTable.getBreakEffectTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void ShadowedByNight::grantSpdBoost()
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_SHADOWED_BY_NIGHT_SPD_UP;
    buff.type = BUFF_SPD_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.value = mTable.getSpdBoostTables();
    buff.duration = 2;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;
    character->removeBuffByBuffId(BUFFID_SHADOWED_BY_NIGHT_SPD_UP);
    character->addBuff(buff);
}

void ShadowedByNight::onBattleStart(CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    if(isActivated) return;
    grantSpdBoost();
    isActivated = true;
}

void ShadowedByNight::onWarmerBreakEff(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    if(isActivated) return;
    grantSpdBoost();
    isActivated = true;
}

void ShadowedByNight::onMyTurnStart(CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    if(isActivated)
    {
        isActivated = false;
    }
}