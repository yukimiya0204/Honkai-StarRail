#include <cstdio>
#include <cstring>

#include "RelicSet.h"
#include "../loader/jsonloader/RelicJson.h"



RelicSet::RelicSet(){
    for(int i = 0; i < RELIC_SLOT_MAX;i++){
        slots[i] = Relic_init();
        equipped[i] = false;
    }
}

void RelicSet::equip(RelicSlot slot, const Relic& relic){
    slots[slot] = relic;
    equipped[slot] = true;
}

int RelicSet::countSetPieces(int setId)const{
    int count = 0;

    for(int i = 0; i < RELIC_SLOT_MAX;i++){
        if(equipped[i] && slots[i].setId == setId)
            count++;
    }

    return count;
}


RelicSetDef RelicSet::getSetDef(int setId){
    return RelicJson::loadRelicSet(setId);
}

void RelicSet::applySetEffects(Character* character){
    bool checked[RELIC_SLOT_MAX] = { false };

    for(int i = 0; i < RELIC_SLOT_MAX; i++){
        if(!equipped[i] || checked[i]) continue;

        int setId = slots[i].setId;
        if(setId < 0) continue;
        for(int k = 0; k < RELIC_SLOT_MAX; k++){
            if(equipped[k] && slots[k].setId == setId) checked[k] = true;
        }
        RelicSetDef def = getSetDef(setId);
        int count = countSetPieces(setId);

        if(count >= def.effect1.requireCount){
            character->status = Status_add(
                character->status,
                def.effect1.bonusStatus
            );
        }

        if(count >= def.effect2.requireCount){
            character->status = Status_add(
                character->status,
                def.effect2.bonusStatus
            );
        }
    }
}

/////////////////////////
//メインでこれだけ呼ばれる
////////////////////
void RelicSet::apply(Character* character){
      //printf("＊＊＊＊＊[デバック] MaxEP = %.1f\n", character->status.MaxEP);
    Status total = Status_zero();
      //printf("＊＊＊＊＊[デバック] MaxEP = %.1f\n", character->status.MaxEP);
    for(int i = 0;i < RELIC_SLOT_MAX; i++){
        if(!equipped[i]) continue;

        Status relicStatus = Relic_toStatus(
            &slots[i],
            &character->status
        );

        total = Status_add(relicStatus, total);
        printf("[apply]AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", total.AddedHpNotGame, total.AddedAtkNotGame, total.AddedDefNotGame, total.AddedSpdNotGame);
    }
    printf("[total]AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", total.AddedHpNotGame, total.AddedAtkNotGame, total.AddedDefNotGame, total.AddedSpdNotGame);
    printf("[character]AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", character->status.AddedHpNotGame, character->status.AddedAtkNotGame, character->status.AddedDefNotGame, character->status.AddedSpdNotGame);
    //printf("＊＊＊＊＊[デバック] MaxEP = %.1f\n", character->status.MaxEP);
    character->status = Status_add(character->status, total);
    printf("[atkValue]%d\n", character->status.AtkValue);
    printf("[character]AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", character->status.AddedHpNotGame, character->status.AddedAtkNotGame, character->status.AddedDefNotGame, character->status.AddedSpdNotGame);
    //printf("＊＊＊＊＊[デバック] MaxEP = %.1f\n", character->status.MaxEP);
    applySetEffects(character);
    printf("[character]AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", character->status.AddedHpNotGame, character->status.AddedAtkNotGame, character->status.AddedDefNotGame, character->status.AddedSpdNotGame);
}