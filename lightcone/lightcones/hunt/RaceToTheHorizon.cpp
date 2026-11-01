#include "RaceToTheHorizon.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

RaceToTheHorizon::RaceToTheHorizon(int rank)
{
    id = 256;
    name = "Race to the Horizon";
    classkey = "RaceToTheHorizon";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_THEHUNT;
}





void RaceToTheHorizon::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_RACE_TO_THE_HORIZON_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = mTable.getAtkBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void RaceToTheHorizon::onFollowUpAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(character->isBuffIdActive(BUFFID_RACE_TO_THE_HORIZON_CRIT_DMG_UP))
    {
        BuffEntry* buff = character->getCharacterBuff(BUFFID_RACE_TO_THE_HORIZON_CRIT_DMG_UP);
        if(buff->stack <= mTable.getThreshold()) return;
        character->removeBuffEffect(*buff);
        buff->stack++;
        buff->value = mTable.getCritDmgBoostTables() * buff->stack;
        character->applyBuffEffect(*buff);
    }
    else
    {
        BuffEntry buff = {};
        buff.sourceId = character->id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_RACE_TO_THE_HORIZON_CRIT_DMG_UP;
        buff.type = BUFF_CRIT_DMG_UP;
        buff.isOwnBuff = true;
        buff.isChar = true;
        buff.value = mTable.getCritDmgBoostTables();
        buff.duration = 2;
        buff.stack = 1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
        character->addBuff(buff);
    }
}
