#include "HeyOverHere.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

HeyOverHere::HeyOverHere(int rank)
{
    id = lightcone_ID_Hey_Over_Here;
    name = "Hey, Over Here";
    classkey = "HeyOverHere";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ABUNDANCE;
}






void HeyOverHere::onEquip(BattleContext& ctx, CharacterID characterId) 
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
    buff.value = mTable.getHpRateTables(); 
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] HP率アップバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}

void HeyOverHere::onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
    buff.value = mTable.getHealingBoostTables(); 
    buff.duration = 2; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN; 
    printf("[%s] スキル発動時に治療量ブーストバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}