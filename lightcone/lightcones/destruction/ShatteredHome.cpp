#include "ShatteredHome.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

ShatteredHome::ShatteredHome(int rank)
{
    id = LIGHTCONE_ID_Shattered_Home;
    name = "Shattered Home";
    classkey = "ShatteredHome";
    this->rank = rank;
    path = PATH_DESTRUCTION;

    buff.type = BUFF_ALL_DMG_UP;
    buff.value = getDmgBoost();
}

float ShatteredHome::getDmgBoost() const
{
    const float table[] = {0.20f, 0.25f, 0.30f, 0.35f, 0.40f};
    return table[rank - 1];
}

void ShatteredHome::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_SHATTERED_HOME_DMG_ALL_UP;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = -1;
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] 通常ダメージブーストバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}

void ShatteredHome::onAttack(BattleContext& ctx, std::vector<Enemy*>&)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    character->applyBuffEffect(buff);
}

void ShatteredHome::onAttackEnd(BattleContext& ctx, std::vector<Enemy*>&)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    character->removeBuffEffect(buff);
}
