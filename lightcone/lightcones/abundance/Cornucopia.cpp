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



void Cornucopia::applyHealingBoostBuff()
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    character->status.outGoingHealingBoost += mTable.getHealingBoostTables();
}

void Cornucopia::removeHealingBoostBuff()
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    character->status.outGoingHealingBoost -= mTable.getHealingBoostTables();
}
void Cornucopia::onWarmerSkill(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    applyHealingBoostBuff();
}

void Cornucopia::onWarmerSkillEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    removeHealingBoostBuff();
}

void Cornucopia::onWarmerUltimate(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    applyHealingBoostBuff();
}

void Cornucopia::onWarmerUltimateEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    removeHealingBoostBuff();
}

/*
void Cornucopia::onWarmerUltimate(std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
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


