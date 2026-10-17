#include "DartingArrow.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

DartingArrow::DartingArrow(int rank)
{
    id = LIGHTCONE_ID_Darting_Arrow;
    name = "Darting Arrow";
    classkey = "DartingArrow";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_THEHUNT;
}



void DartingArrow::onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_DARTING_ARROW_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = false;
    buff.isDoT = false;
    buff.value = mTable.getAttackBoostTables();
    buff.duration = 3;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;

    character->removeBuffByBuffId(BUFFID_DARTING_ARROW_ATK_UP);
    character->addBuff(buff);
}
