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
    path = PATH_THEHUNT;
}

float Adversarial::getSpeedBoost() const
{
    const float table[] = {0.10f, 0.12f, 0.14f, 0.16f, 0.18f};
    return table[rank - 1];
}

void Adversarial::onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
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
    buff.value = getSpeedBoost();
    buff.duration = 2;
    buff.stack = -1;
    buff.durationType = DURATION_TYPE_TURN;

    character->addBuff(buff);
    printf("[%s] 敵撃破により速度が%.0f%%上昇しました。\n", name.c_str(), getSpeedBoost() * 100.0f);
}
