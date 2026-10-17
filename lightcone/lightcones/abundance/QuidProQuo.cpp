#include "QuidProQuo.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

QuidProQuo::QuidProQuo(int rank)
{
    id = lightcone_ID_Quid_Pro_Quo;
    name = "Quid Pro Quo";
    classkey = "QuidProQuo";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ABUNDANCE;
}



void QuidProQuo::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_QUID_PRO_QUO_ENERGY_REGEN_UP;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getEPTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    printf("[%s] EP回復効率アップバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}
void QuidProQuo::onMyTurnStart(BattleContext& ctx, CharacterID characterId)
{
    std::vector<Character*> targetParty;
    for (Character* member : ctx.getParty()) {
        if (member->status.CurrentEP < member->status.MaxEP * 0.5f){
            targetParty.push_back(member);
        }
    }
    if(!targetParty.empty())
    {
        int roll = RandomGen::getRandomInt(0, targetParty.size() - 1);
        Character* target = targetParty[roll];
        target->gainEP(mTable.getEPTables());
    }
}