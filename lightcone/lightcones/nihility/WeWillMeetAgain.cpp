#include "WeWillMeetAgain.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\battle\BattleLog.h"

WeWillMeetAgain::WeWillMeetAgain(int rank)
{
    id = LIGHTCONE_ID_We_Will_Meet_Again;
    name = "We Will Meet Again";
    classkey = "WeWillMeetAgain";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_NIHILITY;
}



void WeWillMeetAgain::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
  
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_WE_WILL_MEET_AGAIN_ADDITIONAL_DMG_EXPLAIN;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isChar = true;
    buff.value = mTable.getAdditionalDmgRateTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void WeWillMeetAgain::applyAdditionalDmg(Character* character, BattleContext& ctx, std::vector<Enemy*>& enemies)
{
    int index = RandomGen::getRandomInt(0, enemies.size() - 1);
    Enemy* target = enemies[index];
    float dmg_total = 0.0f;
    float dmg = 0.0f;

    if(!target->isTargetable())
    {
        //ロブに追加
        BattleLog::addDamage(
            static_cast<void*>(character),
            static_cast<void*>(target),
            false,
            static_cast<int>(dmg_total),
            "CtoE",
            "additional_total"
        );
        target->takeDamage(static_cast<int>(dmg_total), character, "additional_total", ctx);
    }
    else
    {
        // 乱数生成 of 初期化
        bool isCrit = character->isCritical();
        // ダメージ計算
        dmg = 
        dmg_total += dmg;           
        // ログに追加
        BattleLog::addDamage(
            static_cast<void*>(character),
            static_cast<void*>(target),
            isCrit,
            static_cast<int>(dmg_total),
            "CtoE",
            "additional_total"
        );
        target->takeDamage(static_cast<int>(dmg), character, "additional_total", ctx);
    }   
}
    


void WeWillMeetAgain::onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    applyAdditionalDmg(character, ctx, enemies);
}

void WeWillMeetAgain::onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    applyAdditionalDmg(character, ctx, enemies);
}