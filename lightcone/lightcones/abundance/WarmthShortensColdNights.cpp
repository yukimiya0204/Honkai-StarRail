#include "WarmthShortensColdNights.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\battle\BattleLog.h"

WarmthShortensColdNights::WarmthShortensColdNights(int rank)
{
    id = LIGHTCONE_ID_Warmth_Shortens_Cold_Nights;
    name = "Warmth Shortens Cold Nights";
    classkey = "WarmthShortensColdNights";
    this->rank = rank;
    path = PATH_ABUNDANCE;
}

float WarmthShortensColdNights::getHpRate() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

float WarmthShortensColdNights::getHealRate() const
{
    const float table[] = {0.02f, 0.025f, 0.03f, 0.035f, 0.04f};
    return table[rank - 1];
}

void WarmthShortensColdNights::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry hpRateBuff;
    hpRateBuff.sourceId = character->id;
    hpRateBuff.uniqueId = -1;
    hpRateBuff.either = BUFF;
    hpRateBuff.buffId = BUFFID_WARMTH_SHORTENS_COLD_NIGHTS_HP_UP;
    hpRateBuff.type = BUFF_HP_UP;
    hpRateBuff.isOwnBuff = false;
    hpRateBuff.isChar = true;
    hpRateBuff.isSkill = true;
    hpRateBuff.isDoT = false;
    hpRateBuff.value = getHpRate();
    hpRateBuff.duration = -1;
    hpRateBuff.stack = -1;
    hpRateBuff.ableCount = -1;
    hpRateBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(hpRateBuff);

    BuffEntry healRateBuff;
    healRateBuff.sourceId = character->id;
    healRateBuff.uniqueId = -1;
    healRateBuff.either = BUFF;
    healRateBuff.buffId = BUFFID_WARMTH_SHORTENS_COLD_NIGHTS_HEALING_BOOST;
    healRateBuff.type = BUFF_DEBUFF_MAX;
    healRateBuff.isOwnBuff = false;
    healRateBuff.isChar = true;
    healRateBuff.isSkill = true;
    healRateBuff.isDoT = false;
    healRateBuff.value = getHealRate();
    healRateBuff.duration = -1;
    healRateBuff.stack = -1;
    healRateBuff.ableCount = -1;
    healRateBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(healRateBuff);
}

void WarmthShortensColdNights::onBasicAttack(BattleContext& ctx, std::vector<Enemy*>&, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    healMember(ctx);
}

void WarmthShortensColdNights::onSkill(BattleContext& ctx, std::vector<Enemy*>&, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    healMember(ctx);
}

void WarmthShortensColdNights::healMember(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    for (Character* member : ctx.getParty()) {
        member->heal(static_cast<int>(member->status.MaxHp * getHealRate()));
        //ログに追加
        BattleLog::addDamage
        (
            character->status.MaxHp, character->status.CurrentHp,
            character->status.MaxToughness, character->status.Toughness,
            character->status.MaxEP, character->status.CurrentEP,
            character->status.MaxShield, character->status.Shield,
            member->status.MaxHp, member->status.CurrentHp,
            member->status.MaxToughness, member->status.Toughness,
            member->status.MaxEP, member->status.CurrentEP,
            member->status.MaxShield, member->status.Shield,
            this->name, member->name, static_cast<int>(member->status.MaxHp * getHealRate()), false,
            "CtoC",
            "heal"
        );
    }
}