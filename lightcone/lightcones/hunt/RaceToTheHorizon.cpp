#include "RaceToTheHorizon.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

RaceToTheHorizon::RaceToTheHorizon(int rank)
{
    id = 256;
    name = "Race to the Horizon";
    classkey = "RaceToTheHorizon";
    this->rank = rank;
    path = PATH_THEHUNT;
}

float RaceToTheHorizon::getAtkBoost() const
{
    const float table[] = {0.12f, 0.15f, 0.18f, 0.21f, 0.24f};
    return table[rank - 1];
}

float RaceToTheHorizon::getCritDmgBoost() const
{
    const float table[] = {0.03f, 0.035f, 0.04f, 0.045f, 0.05f};
    return table[rank - 1];
}

void RaceToTheHorizon::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_RACE_TO_THE_HORIZON_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = getAtkBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void RaceToTheHorizon::onFollowUpAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(character->isBuffActive(BUFFID_RACE_TO_THE_HORIZON_CRIT_DMG_UP))
    {
        BuffEntry& buff = character->getBuff(BUFFID_RACE_TO_THE_HORIZON_CRIT_DMG_UP);
        if(buff.stack <= threshold) return;
        character->removeBuffEffect(buff);
        buff.stack++;
        buff.value = getCritDmgBoost() * buff.stack;
        character->applyBuffEffect(buff);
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
        buff.value = getCritDmgBoost();
        buff.duration = 2;
        buff.stack = 1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
        character->addBuff(buff);
    }
}
