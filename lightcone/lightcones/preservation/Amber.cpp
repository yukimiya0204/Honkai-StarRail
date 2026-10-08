#include "Amber.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

Amber::Amber(int rank)
    : lowHpBoostActive(false)
{
    id = LIGHTCONE_ID_Amber;
    name = "琥珀";
    classkey = "Amber";
    this->rank = rank;
    path = PATH_PRESERVATION;
}

float Amber::getDefBoost() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

void Amber::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_AMBER_DEF_UP;
    buff.type = BUFF_DEF_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = getDefBoost(); 
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] 防御力アップバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}

void Amber::updateLowHpBoost(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    auto it = std::find_if(character->buffs.begin(), character->buffs.end(), [character](const BuffEntry& buff) {
        return buff.sourceId == character->id && buff.buffId == BUFFID_AMBER_LOW_HP_DEF_UP;
    });

    const bool lowHp = character->status.CurrentHp * 2 < character->status.MaxHp;

    if(lowHp == lowHpBoostActive) return;
    if (lowHp) 
    {
        if (it == character->buffs.end()) 
        {
            BuffEntry buff;
            buff.sourceId = character->id;
            buff.uniqueId = -1; 
            buff.either = BUFF;
            buff.buffId = BUFFID_AMBER_LOW_HP_DEF_UP;
            buff.type = BUFF_DEF_UP;
            buff.isOwnBuff = false;
            buff.isChar = true;
            buff.isSkill = true;
            buff.isDoT = false;
            buff.value = getDefBoost(); 
            buff.duration = -1; 
            buff.stack = -1; 
            buff.durationType = DURATION_TYPE_FOREVER; 
            printf("[%s] 低HP時防御力アップバフが適用されました。\n", name.c_str());

            character->addBuff(buff);
        }
    } 
    else 
    {
        if (it != character->buffs.end()) 
        {
            character->removeBuffEffect(*it);
            character->removeBuffByBuffId(BUFFID_AMBER_LOW_HP_DEF_UP);
        }
    }
    lowHpBoostActive = lowHp;
}

void Amber::onTurnStart(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    updateLowHpBoost(ctx);
}
