#include "ThisIsMe.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

ThisIsMe::ThisIsMe(int rank)
{
    id = lightcone_ID_This_Is_Me;
    name = "This Is Me!";
    classkey = "ThisIsMe";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_PRESERVATION;
}





float ThisIsMe::getAdditiveValue(BattleContext& ctx, Unit_ID enemy_id) 
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(std::find(activatedEnemies.begin(), activatedEnemies.end(), enemy_id) != activatedEnemies.end())
    {
        return 0.0f;
    }
    activatedEnemies.push_back(enemy_id);
    return character->status.realDef * mTable.getMagnificationTables();
}


void ThisIsMe::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_THIS_IS_ME_DEF_UP;
    buff.type = BUFF_DEF_UP;
    buff.isChar = true;
    buff.value = mTable.getDefBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    character->addBuff(buff);

    BuffEntry buff2 = buff;
    buff2.buffId = BUFFID_THIS_IS_ME_BASE_DMG_UP_EXPLAIN;
    buff2.type = BUFF_DEBUFF_MAX;
    buff2.value = mTable.getDefBoostTables();
    character->addBuff(buff2);
}

void ThisIsMe::onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    activatedEnemies.clear();
}