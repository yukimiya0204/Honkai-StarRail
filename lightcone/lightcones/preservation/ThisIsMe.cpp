#include "ThisIsMe.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

ThisIsMe::ThisIsMe(int rank)
{
    id = LIGHTCONE_ID_This_Is_Me;
    name = "This Is Me!";
    classkey = "ThisIsMe";
    this->rank = rank;
    path = PATH_PRESERVATION;
}

float ThisIsMe::getDefBoost() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

float ThisIsMe::getMagnification() const
{
    const float table[] = {0.60f, 0.75f, 0.90f, 1.05f, 1.20f};
    return table[rank - 1];
}

float ThisIsMe::getAdditiveValue(BattleContext& ctx, Unit_ID enemy_id) 
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(std::find(activatedEnemies.begin(), activatedEnemies.end(), enemy_id) != activatedEnemies.end())
    {
        return 0.0f;
    }
    activatedEnemies.push_back(enemy_id);
    return character->status.RealDef * getMagnification();
}


void ThisIsMe::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_THIS_IS_ME_DEF_UP;
    buff.type = BUFF_DEF_UP;
    buff.isChar = true;
    buff.value = getDefBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    character->addBuff(buff);

    BuffEntry buff2 = buff;
    buff2.buffId = BUFFID_THIS_IS_ME_BASE_DMG_UP_EXPLAIN;
    buff2.type = BUFF_DEBUFF_MAX;
    buff2.value = getDefBoost();
    character->addBuff(buff2);
}

void ThisIsMe::onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& enemies)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    activatedEnemies.clear();
}