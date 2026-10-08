#include "QuidProQuo.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

QuidProQuo::QuidProQuo(int rank)
{
    id = LIGHTCONE_ID_Quid_Pro_Quo;
    name = "Quid Pro Quo";
    classkey = "QuidProQuo";
    this->rank = rank;
    path = PATH_ABUNDANCE;
}

float QuidProQuo::getEP() const
{
    const float table[] = {8.0f, 10.0f, 12.0f, 14.0f, 16.0f};
    return table[rank - 1];
}

void QuidProQuo::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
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
    buff.value = getEP();
    buff.duration = -1;
    buff.stack = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    printf("[%s] EP回復効率アップバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}
void QuidProQuo::onMyTurnStart(BattleContext& ctx)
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
        target->gainEP(getEP());
    }
}