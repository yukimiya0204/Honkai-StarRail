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




