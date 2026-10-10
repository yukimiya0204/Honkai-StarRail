#include "SomethingIrreplaceable.h"
#include "..\..\..\character\Character.h"   
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"
#include <cstdio>

SomethingIrreplaceable::SomethingIrreplaceable(int rank) {
    id = LIGHTCONE_ID_Something_Irreplaceable;
    classkey   = "SomethingIrreplaceable";
    name       = "かけがえのないもの";
    this->rank = rank;
    path       = PATH_DESTRUCTION;

    AttackBoost = getAttackBoost();
    DmgBoost = getDmgBoost();
    HpHeal = getHpBoost();

    New_CurrentHp = 0;
    buffOn = false;
    
}
//攻撃力パーセント　テーブル
float SomethingIrreplaceable::getAttackBoost() const {
    const float table[] = {0.24, 0.28, 0.32, 0.36, 0.40};
    return table[rank - 1];
}
//与ダメパーセント　テーブル
float SomethingIrreplaceable::getDmgBoost() const {
    const float table[] = {0.24, 0.28, 0.32, 0.36, 0.40};
    return table[rank - 1];
}
//回復量パーセント　テーブル
float SomethingIrreplaceable::getHpBoost() const {
    const float table[] = {0.08, 0.09, 0.10, 0.11, 0.12};
    return table[rank - 1];
}

void SomethingIrreplaceable::applyAttackBoostBuff(BattleContext& ctx) {
    Character* character = ctx.getCharacterByLightCone(*this);
    if(!buffOn){
        buffOn = true;
        character->status.CurrentHp += character->status.Atk * HpHeal;
        Status_ClampHp(&(character->status));

         BuffEntry buff;
            buff.sourceId = character->id;
            buff.either     = BUFF;
            buff.buffId     = BUFFID_SOMETHINGIRREPLACEABLE_DMG_UP;
            buff.type     = BUFF_ALL_ELEMENT_DMG_UP;
            buff.isSkill    = false;
            buff.isDoT  = false;
            buff.value    = getDmgBoost();
            buff.duration = -1;
            buff.stack    = 0;
            buff.durationType = DURATION_TYPE_OWN_TURN;  
        character->addBuff(buff);
        

        printf("[%s] 与ダメージ +%.0f%% (自ターン終了まで)\n",
        name.c_str(), getDmgBoost() * 100.0f);
    }
}

void SomethingIrreplaceable::onEquip(BattleContext& ctx){
    Character* character = ctx.getCharacterByLightCone(*this);
    character->status.AtkBoost += AttackBoost;
}

void SomethingIrreplaceable::onTurnStart(BattleContext& ctx){
    Character* character = ctx.getCharacterByLightCone(*this);
    if(buffOn){
        buffOn = false;
    }
}

void SomethingIrreplaceable::onKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select){
    Character* character = ctx.getCharacterByLightCone(*this);
    applyAttackBoostBuff(ctx);
    character->status.CurrentHp += character->status.Atk * HpHeal;
    Status_ClampHp(&(character->status));
    
};
void SomethingIrreplaceable::onHit(BattleContext& ctx, Enemy*){
    Character* character = ctx.getCharacterByLightCone(*this);
    applyAttackBoostBuff(ctx);
    character->status.CurrentHp += character->status.Atk * HpHeal;
    Status_ClampHp(&(character->status));
};
