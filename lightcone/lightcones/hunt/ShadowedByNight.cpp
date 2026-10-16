#include "ShadowedByNight.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

ShadowedByNight::ShadowedByNight(int rank)
{
    id = LIGHTCONE_ID_Shadowed_By_Night;
    name = "Shadowed by Night";
    classkey = "ShadowedByNight";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_THEHUNT;
}





void ShadowedByNight::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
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

void ShadowedByNight::grantSpdBoost(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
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

void ShadowedByNight::onBattleStart(BattleContext& ctx , CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(isActivated) return;
    grantSpdBoost(ctx);
    isActivated = true;
}

void ShadowedByNight::onWarmerBreakEff(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(isActivated) return;
    grantSpdBoost(ctx);
    isActivated = true;
}

void ShadowedByNight::onMyTurnStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(isActivated)
    {
        isActivated = false;
    }
}