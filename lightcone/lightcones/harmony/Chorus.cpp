#include "Chorus.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

Chorus::Chorus(int rank)
{
    id = lightcone_ID_Chorus;
    name = "合唱";
    classkey = "Chorus";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_HARMONY;
}



void Chorus::onBattleStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    std::vector<Character*> party = ctx.getParty();
        BuffEntry buff;
        buff.sourceId = character->id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_CHORUS_ATK_UP;
        buff.type = BUFF_ATK_UP;
        buff.isOwnBuff = false;
        buff.isChar = true;
        buff.isSkill = false;
        buff.isDoT = false;
        buff.value = mTable.getAttackBoostTables();
        buff.duration = -1;
        buff.stack = -1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
        
        for(Character* p : party)
        {
            p->removeBuffByBuffId(BUFFID_CHORUS_ATK_UP);
            p->addBuff(buff);
        }
}