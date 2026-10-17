#include "DreamvilleAdventure.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

DreamvilleAdventure::DreamvilleAdventure(int rank)
{
    id = lightcone_ID_Dreamville_Adventure;
    name = "Dreamville Adventure";
    classkey = "DreamvilleAdventure";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_HARMONY;
}



void DreamvilleAdventure::grantMatchingAbilityBoost(BattleContext& ctx, BuffId buffId, BuffType buffType, Effect effect)
{
    std::vector<Character*>& party = ctx.getParty();

    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = buffId;
    buff.type = buffType;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.value = mTable.getDmgBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    if(!isActivated)
    {
        isActivated = true;
        for (Character* member : party)
        {
            member->addBuff(buff);
        }
    }
    else
    {
        if(currentEffect == effect) return;

        if(currentEffect == BASIC_DMG_UP)
        {
            for (Character* member : party)
            {
                member->addBuff(buff);
                buff.type = BUFF_BASIC_DMG_UP;
                member->removeBuffByBuffId(buff.buffId);
            }
        }
        else if(currentEffect == SKILL_DMG_UP)
        {
            for (Character* member : party)
            {
                member->addBuff(buff);
                buff.type = BUFF_SKILL_DMG_UP;
                member->removeBuffByBuffId(buff.buffId);
            }
        }
        else if(currentEffect == ULT_DMG_UP)
        {
            for (Character* member : party)
            {
                member->addBuff(buff);
                buff.type = BUFF_ULT_DMG_UP;
                member->removeBuffByBuffId(buff.buffId);
            }
        }
        currentEffect = effect;
    }
}

void DreamvilleAdventure::onWarmerBasicAttack(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId)
{
    grantMatchingAbilityBoost(ctx, BUFFID_DREAMVILLE_ADVENTURE_BASIC_DMG_UP, BUFF_BASIC_DMG_UP, BASIC_DMG_UP);
}

void DreamvilleAdventure::onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId)
{
    grantMatchingAbilityBoost(ctx, BUFFID_DREAMVILLE_ADVENTURE_SKILL_DMG_UP, BUFF_SKILL_DMG_UP, SKILL_DMG_UP);
}

void DreamvilleAdventure::onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId)
{
    grantMatchingAbilityBoost(ctx, BUFFID_DREAMVILLE_ADVENTURE_ULT_DMG_UP, BUFF_ULT_DMG_UP, ULT_DMG_UP);
}