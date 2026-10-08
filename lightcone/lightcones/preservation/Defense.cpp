#include "Defense.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\battle\BattleLog.h"
#include "..\..\..\battle\BattleContext.h"

Defense::Defense(int rank)
{
    id = LIGHTCONE_ID_Defense;
    name = "Defense";
    classkey = "Defense";
    this->rank = rank;
    path = PATH_PRESERVATION;
}

float Defense::getHpHealRate() const
{
    const float table[] = {0.10f, 0.15f, 0.20f, 0.25f, 0.30f};
    return table[rank - 1];
}

void Defense::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_DEFENSE_HP_HEAL;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = getHpHealRate(); 
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] 低HP時防御力アップバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}

void Defense::onUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    float heal = character->status.MaxHp * getHpHealRate();
    character->heal(static_cast<int>(heal));
    //ロブに追加
    BattleLog::addDamage
    (
        character->status.MaxHp, character->status.CurrentHp,
        character->status.MaxToughness, character->status.Toughness,
        character->status.MaxEP, character->status.CurrentEP,
        character->status.MaxShield, character->status.Shield,
        character->status.MaxHp, character->status.CurrentHp,
        character->status.MaxToughness, character->status.Toughness,
        character->status.MaxEP, character->status.CurrentEP,
        character->status.MaxShield, character->status.Shield,
        this->name, character->name, static_cast<int>(heal), false,
        "CtoC",
        "heal_total"
    );
    
}
