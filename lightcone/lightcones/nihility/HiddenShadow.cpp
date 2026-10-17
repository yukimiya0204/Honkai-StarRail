#include "HiddenShadow.h"
#include "..\..\..\battle\BattleContext.h"

#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\battle\BattleLog.h"

HiddenShadow::HiddenShadow(int rank)
    : nextBasicBoosted(false)
{
    id = lightcone_ID_Hidden_Shadow;
    name = "Hidden Shadow";
    classkey = "HiddenShadow";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_NIHILITY;
}



void HiddenShadow::onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    nextBasicBoosted = true;
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_HIDDEN_SHADOW_BASIC_ATTACK_ADDITIONAL;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = false;
    buff.isDoT = false;
    buff.value = mTable.getBasicAttackBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    character->addBuff(buff);
}



void HiddenShadow::onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(!nextBasicBoosted) return;

    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    
    for(Enemy* enemy : targetEnemies)
    {
        if(!enemy->isTargetable())
        {
            //ロブに追加
            BattleLog::addDamage(
                static_cast<void*>(character),
                static_cast<void*>(enemy),
                false,
                static_cast<int>(dmg_total),
                "CtoE",
                "additional_total"
            );
            enemy->takeDamage(static_cast<int>(dmg_total), character, "additional_total", ctx);
        }
        else
        {

            // 乱数生成 of 初期化
            isCrit = RandomGen::getRandomFloat() < character->status.CritRate;
            // ダメージ計算
            dmg = mDamageCalc.Damage(character, enemy, Additional1, -1, isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg;
            // ログに追加
            BattleLog::addDamage(
                static_cast<void*>(character),
                static_cast<void*>(enemy),
                isCrit,
                static_cast<int>(dmg_total),
                "CtoE",
                "additional_total"
            );
            enemy->takeDamage(static_cast<int>(dmg_total), character, "additional_total", ctx);
        }
    }

    character->removeBuffByBuffId(BUFFID_HIDDEN_SHADOW_BASIC_ATTACK_ADDITIONAL);
    nextBasicBoosted = false;    

}
