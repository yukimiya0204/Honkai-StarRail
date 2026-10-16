#include "Adversarial.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include <cstdio>

Adversarial::Adversarial(int rank)
{
    id = LIGHTCONE_ID_Adversarial;
    name = "Adversarial";
    classkey = "Adversarial";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_THEHUNT;
}



void Adversarial::onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    character->removeBuffByBuffId(BUFFID_ADVERSARIAL_SPD_UP);

    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_ADVERSARIAL_SPD_UP;
    buff.type = BUFF_SPD_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = false;
    buff.isDoT = false;
    buff.value = mTable.getSpeedBoostTables();
    buff.duration = 2;
    buff.stack = -1;
    buff.durationType = DURATION_TYPE_TURN;

    character->addBuff(buff);
    printf("[%s] 敵撃破により速度が%.0f%%上昇しました。\n", name.c_str(), mTable.getSpeedBoostTables() * 100.0f);
}
