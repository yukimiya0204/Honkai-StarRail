#include "HolidayThermaeEscapade.h"
#include "../../../character/Character.h"
#include "../../../enemy/Enemy.h"
#include "../../../battle/DamageCalc.h"

HolidayThermaeEscapade::HolidayThermaeEscapade(int rank)
{
    id = LIGHTCONE_ID_Holiday_Thermae_Escapade;
    name = "Holiday Thermae Escapade";
    classkey = "HolidayThermaeEscapade";
    this->rank = rank;
    path = PATH_NIHILITY;
}

float HolidayThermaeEscapade::getDmgBoost() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

float HolidayThermaeEscapade::getDmgTakenBoost() const
{
    const float table[] = {0.10f, 0.115f, 0.13f, 0.145f, 0.16f};
    return table[rank - 1];
}


void HolidayThermaeEscapade::onEquip(Character* character)
{
    BuffEntry dmgBuff = {};
    dmgBuff.sourceId = id;
    dmgBuff.uniqueId = -1;
    dmgBuff.either = BUFF;
    dmgBuff.buffId = BUFFID_HOLIDAY_THERMAE_ESCAPADE_DMG_UP;
    dmgBuff.type = BUFF_DMG_ALL_UP;
    dmgBuff.isChar = true;
    dmgBuff.value = getDmgBoost();
    dmgBuff.duration = -1;
    dmgBuff.stack = -1;
    dmgBuff.ableCount = -1;
    dmgBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(dmgBuff);
}

void HolidayThermaeEscapade::applyDebuff(Character* character, BattleContext& ctx, Enemy* enemy)
{
    BuffEntry debuff = {};
    debuff.sourceId = id;
    debuff.uniqueId = -1;
    debuff.either = DEBUFF;
    debuff.buffId = BUFFID_HOLIDAY_THERMAE_ESCAPADE_DMG_TAKEN_UP;
    debuff.type = BUFF_DMG_TAKEN_ALL_UP;
    debuff.isChar = false;
    debuff.value = getDmgTakenBoost();
    debuff.duration = 2;
    debuff.stack = -1;
    debuff.ableCount = -1;
    debuff.durationType = DURATION_TYPE_TURN;
    enemy->removeBuffByBuffId(BUFFID_HOLIDAY_THERMAE_ESCAPADE_DMG_TAKEN_UP);
    enemy->addBuff(debuff);
}

void HolidayThermaeEscapade::onInspectEnemy(Character* character, BattleContext& ctx, Enemy* enemy)
{
    Damage d;
    float rate = d.DebuffHitRate_calc
    (
        baseRate,
        character->status.EffectHit, 
        enemy->status.EffectRes,
        0.0f
    );
    if( RandomGen::getRandomFloat() <= rate)
    {
        applyDebuff(character, ctx, enemy);
    }
}