#include "TheBirthOfTheSelf.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"

TheBirthOfTheSelf::TheBirthOfTheSelf(int rank)
{
    id = LIGHTCONE_ID_The_Birth_Of_The_Self;
    name = "The Birth of the Self";
    classkey = "TheBirthOfTheSelf";
    this->rank = rank;
    path = PATH_ERUDITION;

    isActivated = false;
}

float TheBirthOfTheSelf::getFollowDmgBoost() const
{
    const float table[] = {0.24f, 0.30f, 0.36f, 0.42f, 0.48f};
    return table[rank - 1];
}

void TheBirthOfTheSelf::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_THE_BIRTH_OF_THE_SELF_FOLLOW_DMG_UP;
    buff.type = BUFF_FOLLOW_DMG_UP;
    buff.isChar = true;
    buff.value = getFollowDmgBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void TheBirthOfTheSelf::onWarmerInspectEnemy(BattleContext& ctx , Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if (enemy->status.CurrentHp * 2 > enemy->status.MaxHp) return;  

    if (!isActivated) {
        character->status.Follow_DMG_Boost += getFollowDmgBoost();
        isActivated = true;
    }
}

void TheBirthOfTheSelf::onWarmerInspectEnemyEnd(BattleContext& ctx , Enemy*)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if (isActivated) {
        character->status.Follow_DMG_Boost -= getFollowDmgBoost();
        isActivated = false;
    }
}