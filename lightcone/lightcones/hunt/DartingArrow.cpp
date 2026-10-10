#include "DartingArrow.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

DartingArrow::DartingArrow(int rank)
{
    id = LIGHTCONE_ID_Darting_Arrow;
    name = "Darting Arrow";
    classkey = "DartingArrow";
    this->rank = rank;
    path = PATH_THEHUNT;
}

float DartingArrow::getAttackBoost() const
{
    const float table[] = {0.24f, 0.30f, 0.36f, 0.42f, 0.48f};
    return table[rank - 1];
}

void DartingArrow::onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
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
    buff.value = getAttackBoost();
    buff.duration = 3;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;

    character->removeBuffByBuffId(BUFFID_DARTING_ARROW_ATK_UP);
    character->addBuff(buff);
}
