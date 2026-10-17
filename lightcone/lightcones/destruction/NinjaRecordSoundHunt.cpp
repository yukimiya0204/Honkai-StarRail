#include "NinjaRecordSoundHunt.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

NinjaRecordSoundHunt::NinjaRecordSoundHunt(int rank)
{
    id = lightcone_ID_Ninja_Record_Sound_Hunt;
    name = "Ninja Record: Sound Hunt";
    classkey = "NinjaRecordSoundHunt";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_DESTRUCTION;

}





void NinjaRecordSoundHunt::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_NINJA_RECORD_SOUND_HUNT_HP_UP;
    buff.type = BUFF_HP_UP;
    buff.isChar = true;
    buff.value = mTable.getHpRateTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void NinjaRecordSoundHunt::onWarmerHit(BattleContext& ctx, Enemy*, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    applyCritDmgBuff(ctx);
}

void NinjaRecordSoundHunt::onHealEnd(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    applyCritDmgBuff(ctx);
}

void NinjaRecordSoundHunt::applyCritDmgBuff(BattleContext& ctx)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
    buff.value = mTable.getCritDmgBoostTables();
    buff.duration = 2;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;
    character->removeBuffByBuffId(BUFFID_NINJA_RECORD_SOUND_HUNT_CRIT_DMG_UP);
    character->addBuff(buff);
}

void NinjaRecordSoundHunt::onMyTurnStart(BattleContext&, CharacterID characterId)
{
    if (!available) {
        mTable.getCurrentTurn()++;
        if (mTable.getCurrentTurn() >= mTable.getNecessaryTurn()) {
            mTable.getCurrentTurn() = 0;
            available = true;
        }
    }
}