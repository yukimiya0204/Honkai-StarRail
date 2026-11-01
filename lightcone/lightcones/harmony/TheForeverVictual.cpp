#include "TheForeverVictual.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

TheForeverVictual::TheForeverVictual(int rank)
{
    id = lightcone_ID_The_Forever_Victual;
    name = "The Forever Victual";
    classkey = "TheForeverVictual";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_HARMONY;
}





void TheForeverVictual::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_THE_FOREVER_VICTUAL_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = mTable.getAtk1BoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void TheForeverVictual::onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if (mTable.getStackCount() >= mTable.getThreshold()) return;
    mTable.getStackCount()++;

    if(mTable.getStackCount() == 1)
    {
        BuffEntry buff = {};
        buff.sourceId = character->id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_THE_FOREVER_VICTUAL_DMG_UP;
        buff.type = BUFF_ALL_DMG_UP;
        buff.isChar = true;
        buff.value = mTable.getAtk2BoostTables();
        buff.duration = -1;
        buff.stack = mTable.getStackCount();
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
    
        character->addBuff(buff);
    }
    else
    {
        BuffEntry* buff = character->getCharacterBuff(BUFFID_THE_FOREVER_VICTUAL_DMG_UP);
        if(buff == nullptr)
        {
            printf("[TheForeverVictual::onWarmerSkillEnd] Buff not found.\n");
            return;
        }
        character->removeBuffEffect(*buff);
        buff->value = static_cast<float>(mTable.getStackCount()) * mTable.getAtk2BoostTables();
        buff->stack = mTable.getStackCount();
        character->applyBuffEffect(*buff);
    }

}