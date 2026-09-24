#include "FinalVictor.h"
#include "../../../character/Character.h"
#include "../../../enemy/Enemy.h"

FinalVictor::FinalVictor(int rank)
{
    id = LIGHTCONE_ID_Final_Victor;
    name = "Final Victor";
    classkey = "FinalVictor";
    this->rank = rank;
    path = PATH_THEHUNT;
}

float FinalVictor::getAtkBoost() const
{
    const float table[] = {0.12f, 0.14f, 0.16f, 0.18f, 0.20f};
    return table[rank - 1];
}

float FinalVictor::getCritDmgBoost() const
{
    const float table[] = {0.08f, 0.09f, 0.10f, 0.11f, 0.12f};
    return table[rank - 1];
}

void FinalVictor::onEquip(Character* character)
{
    BuffEntry buff = {};
    buff.sourceId = id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_FINAL_VICTOR_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = getAtkBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void FinalVictor::onWarmerCriticalHit(Character* character, BattleContext& ctx, Enemy* enemy)
{
    if(!isCritOnAttack) 
    {
        isCritOnAttack = true;
        BuffEntry buff = {};
        buff.sourceId = id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_FINAL_VICTOR_CRIT_DMG_UP;
        buff.type = BUFF_CRIT_DMG_UP;
        buff.isChar = true;
        buff.value = getCritDmgBoost();
        buff.duration = -1;
        buff.stack = 1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
        character->addBuff(buff);
    }
    else
    {
        BuffEntry& buff = character->getBuff(BUFFID_FINAL_VICTOR_CRIT_DMG_UP);
        if(buff.stack == maxStackCount)
        {
            return;
        }
        else
        {
            character->removeBuffEffect(buff);
            buff.stack ++;
            buff.value = getCritDmgBoost() * buff.stack;
            character->applyBuffEffect(buff);
        }
        
    }
}

void FinalVictor::onTurnEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies)
{
    BuffEntry& buff = character->getBuff(BUFFID_FINAL_VICTOR_CRIT_DMG_UP);
    character->removeBuffByBuffId(BUFFID_FINAL_VICTOR_CRIT_DMG_UP);
}
