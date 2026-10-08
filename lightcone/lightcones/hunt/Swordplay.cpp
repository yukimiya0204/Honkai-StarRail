#include "Swordplay.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"

Swordplay::Swordplay(int rank)
{
    id = LIGHTCONE_ID_Swordplay;
    name = "Swordplay";
    classkey = "Swordplay";
    this->rank = rank;
    path = PATH_THEHUNT;
}

float Swordplay::getDmgBoost() const
{
    const float table[] = {0.08f, 0.10f, 0.12f, 0.14f, 0.16f};
    return table[rank - 1];
}

void Swordplay::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_SWORDPLAY_DMG_UP_EXPLAIN;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isChar = true;
    buff.value = getDmgBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void Swordplay::onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& enemies)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(!isActivated)
    {
        isActivated = true;
        affectedEnemies.clear();
        affectedEnemies = enemies;

        BuffEntry buff = {};
        buff.sourceId = character->id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_SWORDPLAY_DMG_UP;
        buff.type = BUFF_ALL_DMG_UP;
        buff.isChar = true;
        buff.value = getDmgBoost();
        buff.duration = -1;
        buff.stack = 1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
        character->addBuff(buff);
    }
    else
    {
        std::vector<Enemy*> newEnemies;
        for (Enemy* enemy : enemies) {
            if (std::find(affectedEnemies.begin(), affectedEnemies.end(), enemy) == affectedEnemies.end()) {
                newEnemies.push_back(enemy);
            }
        }
        affectedEnemies = std::move(newEnemies);
        if(!affectedEnemies.empty())
        {
            BuffEntry buff = character->getBuff(BUFFID_SWORDPLAY_DMG_UP);
            if(buff.stack < maxStack)
            {
                character->removeBuffEffect(buff);
                buff.stack++;
                buff.value = getDmgBoost() * buff.stack;
                character->applyBuffEffect(buff);
            }
        }
        else
        {
            character->removeBuffByBuffId(BUFFID_SWORDPLAY_DMG_UP);
            isActivated = false;
        }
    }
}

