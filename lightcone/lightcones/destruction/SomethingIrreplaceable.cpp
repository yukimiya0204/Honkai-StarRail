#include "SomethingIrreplaceable.h"
#include "..\..\..\character\Character.h"   
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"
#include <cstdio>

SomethingIrreplaceable::SomethingIrreplaceable(int rank) {
    id = lightcone_ID_Something_Irreplaceable;
    classkey   = "SomethingIrreplaceable";
    name       = "かけがえのないもの";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path       = PATH_DESTRUCTION;


    buffOn = false;
    
}
//攻撃力パーセント　テーブル

//与ダメパーセント　テーブル

//回復量パーセント　テーブル


void SomethingIrreplaceable::applyAttackBoostBuff(BattleContext& ctx) {
    Character* character = ctx.getCharacterBylightcone(*this);
    if(!buffOn){
        buffOn = true;
        character->status.CurrentHp += character->status.Atk * mTable.getHpHeal();
        Status_ClampHp(&(character->status));

         BuffEntry buff;
            buff.sourceId = character->id;
            buff.either     = BUFF;
            buff.buffId     = BUFFID_SOMETHINGIRREPLACEABLE_DMG_UP;
            buff.type     = BUFF_ALL_ELEMENT_DMG_UP;
            buff.isSkill    = false;
            buff.isDoT  = false;
            buff.value    = mTable.getDmgBoostTables();
            buff.duration = -1;
            buff.stack    = 0;
            buff.durationType = DURATION_TYPE_OWN_TURN;  
        character->addBuff(buff);
        

        printf("[%s] 与ダメージ +%.0f%% (自ターン終了まで)\n",
        name.c_str(), mTable.getDmgBoostTables() * 100.0f);
    }
}

void SomethingIrreplaceable::onEquip(BattleContext& ctx, CharacterID characterId){
    Character* character = ctx.getCharacterBylightcone(*this);
    character->status.AtkBoost += mTable.getAttackBoost();
}

void SomethingIrreplaceable::onTurnStart(BattleContext& ctx, CharacterID characterId){
    Character* character = ctx.getCharacterBylightcone(*this);
    if(buffOn){
        buffOn = false;
    }
}

void SomethingIrreplaceable::onKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId){
    Character* character = ctx.getCharacterBylightcone(*this);
    applyAttackBoostBuff(ctx);
    character->status.CurrentHp += character->status.Atk * mTable.getHpHeal();
    Status_ClampHp(&(character->status));
    
};
void SomethingIrreplaceable::onHit(BattleContext& ctx, Enemy*, CharacterID characterId){
    Character* character = ctx.getCharacterBylightcone(*this);
    applyAttackBoostBuff(ctx);
    character->status.CurrentHp += character->status.Atk * mTable.getHpHeal();
    Status_ClampHp(&(character->status));
};
