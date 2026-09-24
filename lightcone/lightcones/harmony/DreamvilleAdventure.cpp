#include "DreamvilleAdventure.h"
#include "../../../character/Character.h"
#include "../../../battle/BattleContext.h"

DreamvilleAdventure::DreamvilleAdventure(int rank)
{
    id = LIGHTCONE_ID_Dreamville_Adventure;
    name = "Dreamville Adventure";
    classkey = "DreamvilleAdventure";
    this->rank = rank;
    path = PATH_HARMONY;
}

float DreamvilleAdventure::getDmgBoost() const
{
    const float table[] = {0.12f, 0.14f, 0.16f, 0.18f, 0.20f};
    return table[rank - 1];
}

void DreamvilleAdventure::grantMatchingAbilityBoost(BattleContext& ctx, BuffId buffId, BuffType buffType, Effect effect)
{
    std::vector<Character*>& party = ctx.getParty();

    BuffEntry buff = {};
    buff.sourceId = id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = buffId;
    buff.type = buffType;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.value = getDmgBoost();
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
                member->removeBuffEffect(buff);
                member->removeBuffByBuffId(buff.buffId);
            }
        }
        else if(currentEffect == SKILL_DMG_UP)
        {
            for (Character* member : party)
            {
                member->addBuff(buff);
                buff.type = BUFF_SKILL_DMG_UP;
                member->removeBuffEffect(buff);
                member->removeBuffByBuffId(buff.buffId);
            }
        }
        else if(currentEffect == ULT_DMG_UP)
        {
            for (Character* member : party)
            {
                member->addBuff(buff);
                buff.type = BUFF_ULT_DMG_UP;
                member->removeBuffEffect(buff);
                member->removeBuffByBuffId(buff.buffId);
            }
        }
        currentEffect = effect;
    }
}

void DreamvilleAdventure::onBasicAttack(Character*, BattleContext& ctx, std::vector<Enemy*>&)
{
    grantMatchingAbilityBoost(ctx, BUFFID_DREAMVILLE_ADVENTURE_BASIC_DMG_UP, BUFF_BASIC_DMG_UP, BASIC_DMG_UP);
}

void DreamvilleAdventure::onSkill(Character*, BattleContext& ctx, std::vector<Enemy*>&)
{
    grantMatchingAbilityBoost(ctx, BUFFID_DREAMVILLE_ADVENTURE_SKILL_DMG_UP, BUFF_SKILL_DMG_UP, SKILL_DMG_UP);
}

void DreamvilleAdventure::onUltimate(Character*, BattleContext& ctx, std::vector<Enemy*>&)
{
    grantMatchingAbilityBoost(ctx, BUFFID_DREAMVILLE_ADVENTURE_ULT_DMG_UP, BUFF_ULT_DMG_UP, ULT_DMG_UP);
}