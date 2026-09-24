#include "ThisIsMe.h"
#include "../../../character/Character.h"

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

float ThisIsMe::getAdditiveValue(Character* character, Unit_ID enemy_id) 
{
    if(std::find(activatedEnemies.begin(), activatedEnemies.end(), enemy_id) != activatedEnemies.end())
    {
        return 0.0f;
    }
    activatedEnemies.push_back(enemy_id);
    return character->status.RealDef * getMagnification();
}


void ThisIsMe::onEquip(Character* character)
{
    BuffEntry buff = {};
    buff.sourceId = id;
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

void ThisIsMe::onUltimateEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& enemies)
{
    activatedEnemies.clear();
}