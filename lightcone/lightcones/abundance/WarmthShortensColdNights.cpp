#include "WarmthShortensColdNights.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\battle\BattleLog.h"

WarmthShortensColdNights::WarmthShortensColdNights(int rank)
{
    id = lightcone_ID_Warmth_Shortens_Cold_Nights;
    name = "Warmth Shortens Cold Nights";
    classkey = "WarmthShortensColdNights";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ABUNDANCE;
}





void WarmthShortensColdNights::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
    hpRateBuff.value = mTable.getHpRateTables();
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
    healRateBuff.value = mTable.getHealRateTables();
    healRateBuff.duration = -1;
    healRateBuff.stack = -1;
    healRateBuff.ableCount = -1;
    healRateBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(healRateBuff);
}

void WarmthShortensColdNights::onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    healMember(ctx);
}

void WarmthShortensColdNights::onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    healMember(ctx);
}

void WarmthShortensColdNights::healMember(BattleContext& ctx)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    for (Character* member : ctx.getParty()) {
        // 回復処理
        member->heal(static_cast<int>(member->status.MaxHp * mTable.getHealRateTables()));
        // ログに追加
        BattleLog::addDamage(
            static_cast<void*>(character),
            static_cast<void*>(member),
            false,
            static_cast<int>(member->status.MaxHp * mTable.getHealRateTables()),
            "CtoC",
            "heal"
        );
    }
}