#include "NinjaRecordSoundHunt.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

NinjaRecordSoundHunt::NinjaRecordSoundHunt(int rank)
{
    id = LIGHTCONE_ID_Ninja_Record_Sound_Hunt;
    name = "Ninja Record: Sound Hunt";
    classkey = "NinjaRecordSoundHunt";
    this->rank = rank;
    path = PATH_DESTRUCTION;

    currentTurn = 0;
    necessaryTurn = 2;
}

float NinjaRecordSoundHunt::getHpRate() const
{
    const float table[] = {0.12f, 0.15f, 0.18f, 0.21f, 0.24f};
    return table[rank - 1];
}

float NinjaRecordSoundHunt::getCritDmgBoost() const
{
    const float table[] = {0.18f, 0.21f, 0.24f, 0.27f, 0.36f};
    return table[rank - 1];
}

void NinjaRecordSoundHunt::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_NINJA_RECORD_SOUND_HUNT_HP_UP;
    buff.type = BUFF_HP_UP;
    buff.isChar = true;
    buff.value = getHpRate();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void NinjaRecordSoundHunt::onWarmerHit(BattleContext& ctx, Enemy*)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    applyCritDmgBuff(ctx);
}

void NinjaRecordSoundHunt::onHealEnd(Character* target, BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    applyCritDmgBuff(ctx);
}

void NinjaRecordSoundHunt::applyCritDmgBuff(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if (!available) return;
    available = false;

    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_NINJA_RECORD_SOUND_HUNT_CRIT_DMG_UP;
    buff.type = BUFF_CRIT_DMG_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.value = getCritDmgBoost();
    buff.duration = 2;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;
    character->removeBuffByBuffId(BUFFID_NINJA_RECORD_SOUND_HUNT_CRIT_DMG_UP);
    character->addBuff(buff);
}

void NinjaRecordSoundHunt::onMyTurnStart(BattleContext&)
{
    if (!available) {
        currentTurn++;
        if (currentTurn >= necessaryTurn) {
            currentTurn = 0;
            available = true;
        }
    }
}