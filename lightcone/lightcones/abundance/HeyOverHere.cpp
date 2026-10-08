#include "HeyOverHere.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

HeyOverHere::HeyOverHere(int rank)
{
    id = LIGHTCONE_ID_Hey_Over_Here;
    name = "Hey, Over Here";
    classkey = "HeyOverHere";
    this->rank = rank;
    path = PATH_ABUNDANCE;
}

float HeyOverHere::getHpRate() const {
    const float table[] = {0.08f, 0.09f, 0.10f, 0.11f, 0.12f};
    return table[rank - 1];
}

float HeyOverHere::getHealingBoost() const {
    const float table[] = {0.16f, 0.19f, 0.22f, 0.25f, 0.28f};
    return table[rank - 1];
}


void HeyOverHere::onEquip(BattleContext& ctx) 
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_HEY_OVER_HERE_HP_RATE_UP;
    buff.type = BUFF_HP_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = getHpRate(); 
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] HP率アップバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}

void HeyOverHere::onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_HEY_OVER_HERE_HEALING_BOOST;
    buff.type = BUFF_HEALING_RATE_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = getHealingBoost(); 
    buff.duration = 2; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN; 
    printf("[%s] スキル発動時に治療量ブーストバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}