#include "HolidayThermaeEscapade.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\damage\DamageCalc.h"

HolidayThermaeEscapade::HolidayThermaeEscapade(int rank)
{
    id = LIGHTCONE_ID_Holiday_Thermae_Escapade;
    name = "Holiday Thermae Escapade";
    classkey = "HolidayThermaeEscapade";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_NIHILITY;
}






void HolidayThermaeEscapade::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry dmgBuff = {};
    dmgBuff.sourceId = character->id;
    dmgBuff.uniqueId = -1;
    dmgBuff.either = BUFF;
    dmgBuff.buffId = BUFFID_HOLIDAY_THERMAE_ESCAPADE_DMG_UP;
    dmgBuff.type = BUFF_ALL_DMG_UP;
    dmgBuff.isChar = true;
    dmgBuff.value = mTable.getDmgBoostTables();
    dmgBuff.duration = -1;
    dmgBuff.stack = -1;
    dmgBuff.ableCount = -1;
    dmgBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(dmgBuff);
}

void HolidayThermaeEscapade::applyDebuff(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry debuff = {};
    debuff.sourceId = character->id;
    debuff.uniqueId = -1;
    debuff.either = DEBUFF;
    debuff.buffId = BUFFID_HOLIDAY_THERMAE_ESCAPADE_DMG_TAKEN_UP;
    debuff.type = BUFF_ALL_DMG_TAKEN_UP;
    debuff.isChar = true;
    debuff.value = mTable.getDmgTakenBoostTables();
    debuff.duration = 2;
    debuff.stack = -1;
    debuff.ableCount = -1;
    debuff.durationType = DURATION_TYPE_TURN;
    enemy->removeBuffByBuffId(BUFFID_HOLIDAY_THERMAE_ESCAPADE_DMG_TAKEN_UP);
    enemy->addBuff(debuff);
}

void HolidayThermaeEscapade::onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    for(Enemy* enemy : targetEnemies)
    {
        float rate = mDamageCalc.DebuffHitRate_calc
        (
            mTable.getBaseRate(),
            character->status.EffectHit, 
            enemy->status.EffectRes,
            0.0f
        );
        if(RandomGen::getRandomFloat() <= rate)
        {
            applyDebuff(ctx, enemy);
        }
    }
}