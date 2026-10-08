#include "TheMolesWelcomeYou.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

TheMolesWelcomeYou::TheMolesWelcomeYou(int rank)
{
    id = LIGHTCONE_ID_The_Moles_Welcome;
    name = "The Moles Welcome You";
    classkey = "TheMolesWelcomeYou";
    this->rank = rank;
    path = PATH_DESTRUCTION;
}

float TheMolesWelcomeYou::getAtkBoost() const
{
    const float table[] = {0.12f, 0.15f, 0.18f, 0.21f, 0.24f};
    return table[rank - 1];
}

void TheMolesWelcomeYou::addAttackBoost(BattleContext& ctx, bool& activated)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if (activated) return;
    activated = true;

    if(character->isBuffActive(BUFFID_THE_MOLES_WELCOME_YOU_ATK_UP))
    {
        BuffEntry& existingBuff = character->getBuff(BUFFID_THE_MOLES_WELCOME_YOU_ATK_UP);
        character->removeBuffEffect(existingBuff);

        existingBuff.stack++;
        existingBuff.value = getAtkBoost() * existingBuff.stack;
        character->applyBuffEffect(existingBuff);
        return;
    }
    else
    {
        BuffEntry buff = {};
        buff.sourceId = character->id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_THE_MOLES_WELCOME_YOU_ATK_UP;
        buff.type = BUFF_ATK_UP;
        buff.isChar = true;
        buff.value = getAtkBoost();
        buff.duration = -1;
        buff.stack = 1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
        character->addBuff(buff);
    }
}

void TheMolesWelcomeYou::onWarmerBasicAttackEnd(BattleContext& ctx , std::vector<Enemy*>&)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    addAttackBoost(ctx, basicActivated);
}

void TheMolesWelcomeYou::onWarmerSkillEnd(BattleContext& ctx , std::vector<Enemy*>&)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    addAttackBoost(ctx, skillActivated);
}

void TheMolesWelcomeYou::onWarmerUltimateEnd(BattleContext& ctx , std::vector<Enemy*>&)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    addAttackBoost(ctx, ultimateActivated);
}