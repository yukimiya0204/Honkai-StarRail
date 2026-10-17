#include "ReturnToDarkness.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"

ReturnToDarkness::ReturnToDarkness(int rank)
{
    id = lightcone_ID_Return_To_Darkness;
    name = "Return to Darkness";
    classkey = "ReturnToDarkness";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_THEHUNT;
}





void ReturnToDarkness::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_RETURN_TO_DARKNESS_CRIT_RATE_UP;
    buff.type = BUFF_CRIT_RATE_UP;
    buff.isChar = true;
    buff.value = mTable.getCritRateBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void ReturnToDarkness::onWarmerCriticalHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(wasActivated) return;

    float roll = RandomGen::getRandomFloat();
    if(roll < mTable.getBaseRateTables())
    {
        character->removeBuffByEnemySourceId(enemy->id, enemy->enemy_id);
        wasActivated = true;
    }
}

void ReturnToDarkness::onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    wasActivated = false;
}