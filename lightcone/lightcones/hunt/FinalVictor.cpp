#include "FinalVictor.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"

FinalVictor::FinalVictor(int rank)
{
    id = lightcone_ID_Final_Victor;
    name = "Final Victor";
    classkey = "FinalVictor";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_THEHUNT;
}





void FinalVictor::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_FINAL_VICTOR_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = mTable.getAtkBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void FinalVictor::onWarmerCriticalHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(!isCritOnAttack) 
    {
        isCritOnAttack = true;
        BuffEntry buff = {};
        buff.sourceId = character->id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_FINAL_VICTOR_CRIT_DMG_UP;
        buff.type = BUFF_CRIT_DMG_UP;
        buff.isChar = true;
        buff.value = mTable.getCritDmgBoostTables();
        buff.duration = -1;
        buff.stack = 1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
        character->addBuff(buff);
    }
    else
    {
        BuffEntry* buff = character->getCharacterBuff(BUFFID_FINAL_VICTOR_CRIT_DMG_UP);
        if(buff == nullptr)
        {
            printf("[FinalVictor::onWarmerCriticalHit] Buff not found.\n");
            return;
        }
        if(buff->stack == mTable.getMaxStackCount())
        {
            return;
        }
        else
        {
            character->removeBuffEffect(*buff);
            buff->stack ++;
            buff->value = mTable.getCritDmgBoostTables() * buff->stack;
            character->applyBuffEffect(*buff);
        }
        
    }
}

void FinalVictor::onTurnEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    character->removeBuffByBuffId(BUFFID_FINAL_VICTOR_CRIT_DMG_UP);
}
