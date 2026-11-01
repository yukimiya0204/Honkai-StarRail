#include "Swordplay.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"

Swordplay::Swordplay(int rank)
{
    id = lightcone_ID_Swordplay;
    name = "Swordplay";
    classkey = "Swordplay";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_THEHUNT;
}



void Swordplay::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_SWORDPLAY_DMG_UP_EXPLAIN;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isChar = true;
    buff.value = mTable.getDmgBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void Swordplay::onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
        buff.value = mTable.getDmgBoostTables();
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
            BuffEntry* buff = character->getCharacterBuff(BUFFID_SWORDPLAY_DMG_UP);
            if(buff == nullptr)
            {
                printf("[Swordplay::onWarmerAttackEnd] Buff not found.\n");
                return;
            }
            if(buff->stack < mTable.getMaxStack())
            {
                character->removeBuffEffect(*buff);
                buff->stack++;
                buff->value = mTable.getDmgBoostTables() * buff->stack;
                character->applyBuffEffect(*buff);
            }
        }
        else
        {
            character->removeBuffByBuffId(BUFFID_SWORDPLAY_DMG_UP);
            isActivated = false;
        }
    }
}
