#include "Cornucopia.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

Cornucopia::Cornucopia(int rank)
{
    id = lightcone_ID_Cornucopia;
    name = "Cornucopia";
    classkey = "Cornucopia";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ABUNDANCE;
}



void Cornucopia::applyHealingBoostBuff(BattleContext& ctx)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    character->status.outGoingHealingBoost += mTable.getHealingBoostTables();
}

void Cornucopia::removeHealingBoostBuff(BattleContext& ctx)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    character->status.outGoingHealingBoost -= mTable.getHealingBoostTables();
}
void Cornucopia::onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    applyHealingBoostBuff(ctx);
}

void Cornucopia::onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    removeHealingBoostBuff(ctx);
}

void Cornucopia::onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    applyHealingBoostBuff(ctx);
}

void Cornucopia::onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    removeHealingBoostBuff(ctx);
}

/*
void Cornucopia::onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
    buff.value = mTable.getHealingBoostTables(); 
    buff.duration = 3; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN; 
    printf("[%s] 治療量ブーストバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}
*/


