#include "TheMolesWelcomeYou.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

TheMolesWelcomeYou::TheMolesWelcomeYou(int rank)
{
    id = lightcone_ID_The_Moles_Welcome;
    name = "The Moles Welcome You";
    classkey = "TheMolesWelcomeYou";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_DESTRUCTION;
}



void TheMolesWelcomeYou::addAttackBoost(BattleContext& ctx, bool& activated)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if (activated) return;
    activated = true;

    if(character->isBuffIdActive(BUFFID_THE_MOLES_WELCOME_YOU_ATK_UP))
    {
        BuffEntry* existingBuff = character->getCharacterBuff(BUFFID_THE_MOLES_WELCOME_YOU_ATK_UP);
        character->removeBuffEffect(*existingBuff);

        existingBuff->stack++;
        existingBuff->value = mTable.getAtkBoostTables() * existingBuff->stack;
        character->applyBuffEffect(*existingBuff);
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
        buff.value = mTable.getAtkBoostTables();
        buff.duration = -1;
        buff.stack = 1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
        character->addBuff(buff);
    }
}

void TheMolesWelcomeYou::onWarmerBasicAttackEnd(BattleContext& ctx , std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    addAttackBoost(ctx, basicActivated);
}

void TheMolesWelcomeYou::onWarmerSkillEnd(BattleContext& ctx , std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    addAttackBoost(ctx, skillActivated);
}

void TheMolesWelcomeYou::onWarmerUltimateEnd(BattleContext& ctx , std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    addAttackBoost(ctx, ultimateActivated);
}