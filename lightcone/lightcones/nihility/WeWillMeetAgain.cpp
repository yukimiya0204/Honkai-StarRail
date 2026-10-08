#include "WeWillMeetAgain.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\battle\BattleLog.h"
#include "..\..\..\battle\BattleContext.h"

WeWillMeetAgain::WeWillMeetAgain(int rank)
{
    id = LIGHTCONE_ID_We_Will_Meet_Again;
    name = "We Will Meet Again";
    classkey = "WeWillMeetAgain";
    this->rank = rank;
    path = PATH_NIHILITY;
}

float WeWillMeetAgain::getAdditionalDmgRate() const
{
    const float table[] = {0.48f, 0.60f, 0.72f, 0.84f, 0.96f};
    return table[rank - 1];
}

void WeWillMeetAgain::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
  
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_WE_WILL_MEET_AGAIN_ADDITIONAL_DMG_EXPLAIN;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isChar = true;
    buff.value = getAdditionalDmgRate();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void WeWillMeetAgain::applyAdditionalDmg(BattleContext& ctx, std::vector<Enemy*>& enemies)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    int index = RandomGen::getRandomInt(0, enemies.size() - 1);
    Enemy* target = enemies[index];
    float dmg_total = 0.0f;
    std::vector<float*> statusList = std::move(elementStatus(ctx, target));
    Damage d;

    if(!target->isTargetable())
    {
        //ロブに追加
        BattleLog::addDamage(
            character->status.MaxHp, character->status.CurrentHp,
            character->status.MaxToughness, character->status.Toughness,
            character->status.MaxEP, character->status.CurrentEP,
            character->status.MaxShield, character->status.Shield,
            target->status.MaxHp, target->status.CurrentHp,
            target->status.MaxToughness, target->status.Toughness,
            target->status.MaxEP, target->status.CurrentEP,
            target->status.MaxShield, target->status.Shield,
            this->name, target->name, static_cast<int>(dmg_total), false,
            "CtoE",
            "additional_total"
        );
        target->takeDamage(static_cast<int>(dmg_total), character, "additional_total", ctx);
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
            d.BaseDmg_calc(character->status.RealAtk, getAdditionalDmgRate(), 0),
            d.DamageCalc_critMultiplier(isCrit, character->status.CritDmg),
            d.DamageCoefficient_calc(*statusList[0], character->status.Additional_DMG_Boost),
            d.WeakMultiplier(character->status.Weaken),
            d.DamageCalc_defMultiplier(target->status.Level,
            character->status.Level,  target->status.Def, 0.0f, character->status.def_Ignore),
            d.AttributeRes_calc(*statusList[1], *statusList[2]),
            d.DMGTaken_calc(*statusList[3], character->status.Additional_DMG_Taken),
            d.DMG_Mitigation_Multiplier(character->buffs),
            d.BreakMulti_calc(target->status.Toughness),
            &target->getStatus()
        );
        dmg_total += dmg;           
        // ログに追加
        BattleLog::addDamage(
            character->status.MaxHp, character->status.CurrentHp,
            character->status.MaxToughness, character->status.Toughness,
            character->status.MaxEP, character->status.CurrentEP,
            character->status.MaxShield, character->status.Shield,
            target->status.MaxHp, math.sub(target->status.CurrentHp, static_cast<int>(dmg_total)),
            target->status.MaxToughness, target->status.Toughness,
            target->status.MaxEP, target->status.CurrentEP,
            target->status.MaxShield, target->status.Shield,
            this->name, target->name, static_cast<int>(dmg_total), isCrit,
            "CtoE",
            "additional_total"
        );
        target->takeDamage(static_cast<int>(dmg), character, "additional_total", ctx);
    }   
}
    

std::vector<float*> WeWillMeetAgain::elementStatus(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<float*> statusList;
    switch(character->element)
    {
        case ELEMENT_PHYSICAL:
            statusList.push_back(&character->status.Physical_DMG_Boost);
            statusList.push_back(&enemy->status.Physical_RES);
            statusList.push_back(&character->status.Physical_RES_PEN);
            statusList.push_back(&character->status.Physical_DMG_Taken);
            break;
        case ELEMENT_FIRE:
            statusList.push_back(&character->status.Fire_DMG_Boost);
            statusList.push_back(&enemy->status.Fire_RES);
            statusList.push_back(&character->status.Fire_RES_PEN);
            statusList.push_back(&character->status.Fire_DMG_Taken);
            break;
        case ELEMENT_ICE:
            statusList.push_back(&character->status.Ice_DMG_Boost);
            statusList.push_back(&enemy->status.Ice_RES);
            statusList.push_back(&character->status.Ice_RES_PEN);
            statusList.push_back(&character->status.Ice_DMG_Taken);
            break;
        case ELEMENT_LIGHTNING:
            statusList.push_back(&character->status.Lightning_DMG_Boost);
            statusList.push_back(&enemy->status.Lightning_RES);
            statusList.push_back(&character->status.Lightning_RES_PEN);
            statusList.push_back(&character->status.Lightning_DMG_Taken);
            break;
        case ELEMENT_WIND:
            statusList.push_back(&character->status.Wind_DMG_Boost);
            statusList.push_back(&enemy->status.Wind_RES);
            statusList.push_back(&character->status.Wind_RES_PEN);
            statusList.push_back(&character->status.Wind_DMG_Taken);
            break;
        case ELEMENT_IMAGINARY:
            statusList.push_back(&character->status.Imaginary_DMG_Boost);
            statusList.push_back(&enemy->status.Imaginary_RES);
            statusList.push_back(&character->status.Imaginary_RES_PEN);
            statusList.push_back(&character->status.Imaginary_DMG_Taken);
            break;
        case ELEMENT_QUANTUM:
            statusList.push_back(&character->status.Quantum_DMG_Boost);
            statusList.push_back(&enemy->status.Quantum_RES);
            statusList.push_back(&character->status.Quantum_RES_PEN);
            statusList.push_back(&character->status.Quantum_DMG_Taken);
            break;
        default:
            break;
    }
    return statusList;
}

void WeWillMeetAgain::onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& enemies)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    applyAdditionalDmg(ctx, enemies);
}

void WeWillMeetAgain::onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& enemies)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    applyAdditionalDmg(ctx, enemies);
}