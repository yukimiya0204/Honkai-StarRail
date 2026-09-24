#include "PostOpConversation.h"
#include "../../../character/Character.h"

PostOpConversation::PostOpConversation(int rank)
{
    id = LIGHTCONE_ID_Post_Op_Conversation;
    name = "Post-Op Conversation";
    classkey = "PostOpConversation";
    this->rank = rank;
    path = PATH_ABUNDANCE;
}

float PostOpConversation::getEnergyRegenRate() const {
    const float table[] = {0.08f, 0.10f, 0.12f, 0.14f, 0.16f};
    return table[rank - 1];
}

float PostOpConversation::getHealingBoost() const {
    const float table[] = {0.12f, 0.15f, 0.18f, 0.21f, 0.24f};
    return table[rank - 1];
}

void PostOpConversation::onEquip(Character* character)
{
    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_POST_OP_CONVERSATION_ENERGY_REGEN_UP;
    buff.type = BUFF_ENERGY_REGENE_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isSustain = false;
    buff.value = getEnergyRegenRate();
    buff.duration = -1;
    buff.stack = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    printf("[%s] EP回復効率アップバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}

void PostOpConversation::onUltimate(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies)
{
    character->status.HealingBoost += getHealingBoost();
}

void PostOpConversation::onUltimateEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies)
{
    character->status.HealingBoost -= getHealingBoost();
}
