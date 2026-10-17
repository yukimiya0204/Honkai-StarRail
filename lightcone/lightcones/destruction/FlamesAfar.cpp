#include "FlamesAfar.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"

FlamesAfar::FlamesAfar(int rank)
 :available(true)
{
    id = lightcone_ID_Flames_Afar;
    name = "Flames Afar";
    classkey = "FlamesAfar";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_DESTRUCTION;

}



void FlamesAfar::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    mTable.getCurrentHp() = character->status.CurrentHp;
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_FLAMES_AFAR_DMG_UP_BY_HP_LOSS;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.value = mTable.getDmgBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    
    character->addBuff(buff);
}

void FlamesAfar::onWarmerHit(BattleContext& ctx , Enemy*, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if (!available || mTable.getCurrentHp() - character->status.CurrentHp < character->status.MaxHp * mTable.getThreshold()) 
    { 
        mTable.getCurrentHp() = character->status.CurrentHp; return; 
    }
    available = false;
    mTable.getCurrentHp() = character->status.CurrentHp;
    character->heal(static_cast<int>(character->status.MaxHp * mTable.getHealRate()));

    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_FLAMES_AFAR_DMG_UP;
    buff.type = BUFF_ALL_DMG_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.value = mTable.getDmgBoostTables();
    buff.duration = 2;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;

    character->removeBuffByBuffId(BUFFID_FLAMES_AFAR_DMG_UP);
    character->addBuff(buff);
}

void FlamesAfar::onMyTurnStart(BattleContext&, CharacterID characterId)
{
    if (available) return;
    mTable.getCurrentTurn()++;
    if (mTable.getCurrentTurn() >= mTable.getNecessaryTurn()) {
        mTable.getCurrentTurn() = 0;
        available = true;
    }
}