#include "TheForeverVictual.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

TheForeverVictual::TheForeverVictual(int rank)
{
    id = LIGHTCONE_ID_The_Forever_Victual;
    name = "The Forever Victual";
    classkey = "TheForeverVictual";
    this->rank = rank;
    path = PATH_HARMONY;
}

float TheForeverVictual::getAtk1Boost() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

float TheForeverVictual::getAtk2Boost() const
{
    const float table[] = {0.08f, 0.10f, 0.12f, 0.14f, 0.16f};
    return table[rank - 1];
}

void TheForeverVictual::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_THE_FOREVER_VICTUAL_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = getAtk1Boost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void TheForeverVictual::onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>&, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if (stackCount >= threshold) return;
    stackCount++;

    if(stackCount == 1)
    {
        BuffEntry buff = {};
        buff.sourceId = character->id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_THE_FOREVER_VICTUAL_DMG_UP;
        buff.type = BUFF_ALL_DMG_UP;
        buff.isChar = true;
        buff.value = getAtk2Boost();
        buff.duration = -1;
        buff.stack = stackCount;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
    
        character->addBuff(buff);
    }
    else
    {
        BuffEntry& buff = character->getBuff(BUFFID_THE_FOREVER_VICTUAL_DMG_UP);
        character->removeBuffEffect(buff);
        buff.value = static_cast<float>(stackCount) * getAtk2Boost();
        buff.stack = stackCount;
        character->applyBuffEffect(buff);
    }

}