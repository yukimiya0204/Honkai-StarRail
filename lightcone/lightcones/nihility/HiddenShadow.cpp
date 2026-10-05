#include "HiddenShadow.h"
#include "..\..\..\battle\BattleContext.h"

#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\battle\BattleLog.h"
#include "..\..\..\battle\BattleContext.h"

HiddenShadow::HiddenShadow(int rank)
    : nextBasicBoosted(false)
{
    id = LIGHTCONE_ID_Hidden_Shadow;
    name = "Hidden Shadow";
    classkey = "HiddenShadow";
    this->rank = rank;
    path = PATH_NIHILITY;
}

float HiddenShadow::getBasicAttackBoost() const
{
    const float table[] = {0.60f, 0.75f, 0.90f, 1.05f, 1.20f};
    return table[rank - 1];
}

void HiddenShadow::onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>&)
{
    Character* character = ctx.getCharacterByLightCone(*this);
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
    buff.value = getBasicAttackBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    character->addBuff(buff);
}



void HiddenShadow::onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(!nextBasicBoosted) return;

    float dmg_total = 0.0f;
    Damage d;

    for(Enemy* enemy : targetEnemies)
    {
        if(!enemy->isTargetable())
        {
            //ロブに追加
            BattleLog::addDamage(
                character->status.MaxHp, character->status.CurrentHp,
                character->status.MaxToughness, character->status.Toughness,
                character->status.MaxEP, character->status.CurrentEP,
                character->status.MaxShield, character->status.Shield,
                enemy->status.MaxHp, enemy->status.CurrentHp,
                enemy->status.MaxToughness, enemy->status.Toughness,
                enemy->status.MaxEP, enemy->status.CurrentEP,
                enemy->status.MaxShield, enemy->status.Shield,
                this->name, enemy->name, static_cast<int>(dmg_total), false,
                "CtoE",
                "additional_total"
            );
            enemy->takeDamage(static_cast<int>(dmg_total), character, "additional_total", ctx);
        }
        else
        {

            // 乱数生成 of 初期化
            float roll = RandomGen::getRandomFloat();
            bool isCrit = false;

            if(roll < character->status.CritRate)
            {
                isCrit = true;    
            }
            // ダメージ計算
            float dmg = d.Damage_calc
            (
                d.BaseDmg_calc(character->status.RealAtk, getBasicAttackBoost(), 0),
                d.DamageCalc_critMultiplier(isCrit, character->status.CritDmg),
                d.DamageCoefficient_calc(character->status.Imaginary_DMG_Boost, 0.0f),
                d.WeakMultiplier(character->status.Weaken),
                d.DamageCalc_defMultiplier(enemy->status.Level,
                character->status.Level,  enemy->status.Def, 0.0f, character->status.def_Ignore),
                d.AttributeRes_calc(enemy->status.Imaginary_RES, character->status.Imaginary_RES_PEN),
                d.DMGTaken_calc(character->status.Imaginary_DMG_Taken, 0.0f),
                d.DMG_Mitigation_Multiplier(enemy->buffs),
                d.BreakMulti_calc(enemy->status.Toughness),
                &enemy->getStatus()
            );
            dmg_total += dmg;
            // ログに追加
            BattleLog::addDamage(
                character->status.MaxHp, character->status.CurrentHp,
                character->status.MaxToughness, character->status.Toughness,
                character->status.MaxEP, character->status.CurrentEP,
                character->status.MaxShield, character->status.Shield,
                enemy->status.MaxHp, math.sub(enemy->status.CurrentHp, static_cast<int>(dmg_total)),
                enemy->status.MaxToughness, enemy->status.Toughness,
                enemy->status.MaxEP, enemy->status.CurrentEP,
                enemy->status.MaxShield, enemy->status.Shield,
                this->name, enemy->name, static_cast<int>(dmg_total), isCrit,
                "CtoE",
                "additional_total"
            );
            enemy->takeDamage(static_cast<int>(dmg_total), character, "additional_total", ctx);
        }
    }

    character->removeBuffByBuffId(BUFFID_HIDDEN_SHADOW_BASIC_ATTACK_ADDITIONAL);
    nextBasicBoosted = false;    

}
