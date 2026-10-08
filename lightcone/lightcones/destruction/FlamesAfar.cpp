#include "FlamesAfar.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"

FlamesAfar::FlamesAfar(int rank)
 :available(true)
{
    id = LIGHTCONE_ID_Flames_Afar;
    name = "Flames Afar";
    classkey = "FlamesAfar";
    this->rank = rank;
    path = PATH_DESTRUCTION;

    healRate = 0.15f;
    threshold = 0.25f;
    currentHp = 0;
    necessaryTurn = 3;
    currentTurn = 0;
}

float FlamesAfar::getDmgBoost() const
{
    const float table[] = {0.25f, 0.31f, 0.37f, 0.43f, 0.50f};
    return table[rank - 1];
}

void FlamesAfar::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    currentHp = character->status.CurrentHp;
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_FLAMES_AFAR_DMG_UP_BY_HP_LOSS;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.value = getDmgBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    
    character->addBuff(buff);
}

void FlamesAfar::onWarmerHit(BattleContext& ctx , Enemy*)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if (!available || currentHp - character->status.CurrentHp < character->status.MaxHp * threshold) 
    { 
        currentHp = character->status.CurrentHp; return; 
    }
    available = false;
    currentHp = character->status.CurrentHp;
    character->heal(static_cast<int>(character->status.MaxHp * healRate));

    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_FLAMES_AFAR_DMG_UP;
    buff.type = BUFF_ALL_DMG_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.value = getDmgBoost();
    buff.duration = 2;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;

    character->removeBuffByBuffId(BUFFID_FLAMES_AFAR_DMG_UP);
    character->addBuff(buff);
}

void FlamesAfar::onMyTurnStart(BattleContext&)
{
    if (available) return;
    currentTurn++;
    if (currentTurn >= necessaryTurn) {
        currentTurn = 0;
        available = true;
    }
}