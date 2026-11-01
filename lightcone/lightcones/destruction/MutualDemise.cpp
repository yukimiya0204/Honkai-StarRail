#include "MutualDemise.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

MutualDemise::MutualDemise(int rank)
    : critRateActive(false)
{
    id = lightcone_ID_Mutual_Demise;
    name = "Mutual Demise";
    classkey = "MutualDemise";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_DESTRUCTION;

    critRateActive = false;
}



void MutualDemise::onTurnStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    const bool shouldBeActive = character->status.CurrentHp < character->status.MaxHp * mTable.getStandardHp();
    if(shouldBeActive && critRateActive) return;

    if(shouldBeActive && !critRateActive)
    {
        BuffEntry buff;
        buff.sourceId = character->id;
        buff.uniqueId = -1; 
        buff.either = BUFF;
        buff.buffId = BUFFID_MUTUAL_DEMISE_CRIT_RATE_UP;
        buff.type = BUFF_CRIT_RATE_UP;
        buff.isOwnBuff = false;
        buff.isChar = true;
        buff.isSkill = true;
        buff.isDoT = false;
        buff.value = mTable.getCritRateTables(); 
        buff.duration = -1; 
        buff.stack = -1; 
        buff.durationType = DURATION_TYPE_FOREVER; 
        printf("[%s] 通常ダメージブーストバフが適用されました。\n", name.c_str());

        character->addBuff(buff);
        critRateActive = true;
    }
    else if(!shouldBeActive && critRateActive)
    {
        BuffEntry* buff = character->getCharacterBuff(BUFFID_MUTUAL_DEMISE_CRIT_RATE_UP);
        if(buff == nullptr)
        {
            printf("[MutualDemise::onTurnStart] Buff not found.\n");
            return;
        }
        character->removeBuffEffect(*buff);
        character->removeBuffByBuffId(BUFFID_MUTUAL_DEMISE_CRIT_RATE_UP);
        critRateActive = false;
    }
}
