#include "PostOpConversation.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

PostOpConversation::PostOpConversation(int rank)
{
    id = lightcone_ID_Post_Op_Conversation;
    name = "Post-Op Conversation";
    classkey = "PostOpConversation";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ABUNDANCE;
}





void PostOpConversation::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_POST_OP_CONVERSATION_ENERGY_REGEN_UP;
    buff.type = BUFF_ENERGY_REGENE_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getEnergyRegenRateTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    printf("[%s] EP回復効率アップバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}

void PostOpConversation::onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    character->status.outGoingHealingBoost += mTable.getHealingBoostTables();
}

void PostOpConversation::onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    character->status.outGoingHealingBoost -= mTable.getHealingBoostTables();
}
