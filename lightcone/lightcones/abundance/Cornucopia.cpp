#include "Cornucopia.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

Cornucopia::Cornucopia(int rank)
{
    id = LIGHTCONE_ID_Cornucopia;
    name = "Cornucopia";
    classkey = "Cornucopia";
    this->rank = rank;
    path = PATH_ABUNDANCE;
}

float Cornucopia::getHealingBoost() const
{
    const float table[] = {0.12f, 0.15f, 0.18f, 0.21f, 0.24f};
    return table[rank - 1];
}

void Cornucopia::applyHealingBoostBuff(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    character->status.HealingBoost += getHealingBoost();
}

void Cornucopia::removeHealingBoostBuff(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    character->status.HealingBoost -= getHealingBoost();
}
void Cornucopia::onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    applyHealingBoostBuff(ctx);
}

void Cornucopia::onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    removeHealingBoostBuff(ctx);
}

void Cornucopia::onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    applyHealingBoostBuff(ctx);
}

void Cornucopia::onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    removeHealingBoostBuff(ctx);
}

/*
void Cornucopia::onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>&, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_CORNOCOPIA_HEALING_BOOST;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = getHealingBoost(); 
    buff.duration = 3; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN; 
    printf("[%s] 治療量ブーストバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}
*/



