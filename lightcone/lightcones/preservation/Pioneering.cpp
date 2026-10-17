#include "Pioneering.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\battle\BattleLog.h"
#include "..\..\..\character\Character.h"

Pioneering::Pioneering(int rank)
{
    id = lightcone_ID_Pioneering;
    name = "Pioneering";
    classkey = "Pioneering";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_PRESERVATION;
}



void Pioneering::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_PIONEERING_HP_HEAL;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getHpHealRateTables(); 
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] 低HP時回復バフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}

void Pioneering::onWarmerBreakEff(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    float heal = character->status.MaxHp * mTable.getHpHealRateTables();
    character->heal(static_cast<int>(heal));
    BattleLog::addDamage(
        static_cast<void*>(character),
        static_cast<void*>(character),
        false,
        static_cast<int>(heal),
        "CtoC",
        "heal_total"
    );
    
}