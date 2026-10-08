#include "MutualDemise.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

MutualDemise::MutualDemise(int rank)
    : critRateActive(false)
{
    id = LIGHTCONE_ID_Mutual_Demise;
    name = "Mutual Demise";
    classkey = "MutualDemise";
    this->rank = rank;
    path = PATH_DESTRUCTION;

    standardHp = 0.80f;
    critRateActive = false;
}

float MutualDemise::getCritRate() const
{
    const float table[] = {0.12f, 0.15f, 0.18f, 0.21f, 0.24f};
    return table[rank - 1];
}

void MutualDemise::onTurnStart(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    const bool shouldBeActive = character->status.CurrentHp < character->status.MaxHp * standardHp;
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
        buff.value = getCritRate(); 
        buff.duration = -1; 
        buff.stack = -1; 
        buff.durationType = DURATION_TYPE_FOREVER; 
        printf("[%s] 通常ダメージブーストバフが適用されました。\n", name.c_str());

        character->addBuff(buff);
        critRateActive = true;
    }
    else if(!shouldBeActive && critRateActive)
    {
        BuffEntry& buff = character->getBuff(BUFFID_MUTUAL_DEMISE_CRIT_RATE_UP);
        character->removeBuffEffect(buff);
        character->removeBuffByBuffId(BUFFID_MUTUAL_DEMISE_CRIT_RATE_UP);
        critRateActive = false;
    }
}

