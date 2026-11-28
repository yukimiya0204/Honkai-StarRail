
#include "Relic.h"

Relic Relic_init(){
    Relic r;
    
    r.name = "";
    r.slot = RELIC_HEAD;

    r.mainStatusType = SUBSTAT_HP_FLAT;
    r.mainStatusValue = 0.0f;

    r.subStatusCount = 0;

    r.setId = -1;

    for(int i = 0; i < 4; i++){
        r.subStatus[i].type = SUBSTAT_HP_FLAT;
        r.subStatus[i].value = 0.0f;
    }

    return r;
}



static void applyStatusValue(Status* s, SubStatusType type, float value, const Status* baseStatus){
    switch(type){
        case SUBSTAT_HP_FLAT:
            s->hpValue += (int)value;
            break;
        case SUBSTAT_HP_PERCENT:
            s->hpBoost += value;
            break;
        case SUBSTAT_ATK_FLAT:
            s->AtkValue += (int)value;
            break;
        case SUBSTAT_ATK_PERCENT:
            s->atkBoost += value;
            //printf("[substat]%d\n", s->AddedAtkNotGame);
            break;
        case SUBSTAT_DEF_FLAT:
            s->defValue += (int)value;
            break;
        case SUBSTAT_DEF_PERCENT:
            s->defBoost += value;
            break;
        case SUBSTAT_SPD:
            s->spdValue += (int)value;
            break;
        case SUBSTAT_SPD_PERCENT:
            s->spdBoost += value;
            break;
        case SUBSTAT_CRIT_RATE:
            s->critRate += value;
            break;
        case SUBSTAT_CRIT_DMG:
            s->CritDmg += value;
            break;
        case SUBSTAT_BREAK_EFF:
            s->breakEff += value;
            break;
        case SUBSTAT_HEALINGBOOST:
            s->outGoingHealingBoost += value;
            break;
        case SUBSTAT_ENERGYREGENE:
            s->energyRegene += value;
            break;
        case SUBSTAT_EFFECT_HIT:
            s->EffectHit += value;
            break;
        case SUBSTAT_EFFECT_RES:
            s->effectRes += value;
            break;
        default:
            //printf("[Relic applyStatusType関数]未対応のSubStatusType\n");
            Relic_Debug(0, nullptr);
            break;
    }
}
///////////////////////////////
///RelicSet.cpp の apply関数で呼ばれる
///////////////////////////////

Status Relic_toStatus(const Relic* r, const Status* baseStatus){
    Status s = Status_zero();

    applyStatusValue(&s, r->mainStatusType, r->mainStatusValue, baseStatus);

    for(int i = 0; i < r->subStatusCount; i++){
        applyStatusValue(&s, r->subStatus[i].type, r->subStatus[i].value, baseStatus);
        Relic_Debug(1, &s);
        //printf("[Relic_toStatus]AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", s.AddedHpNotGame, s.AddedAtkNotGame, s.AddedDefNotGame, s.AddedSpdNotGame);
    }
    Relic_Debug(2, &s);
    //printf("[Relic_toStatus]適用後AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", s.AddedHpNotGame, s.AddedAtkNotGame, s.AddedDefNotGame, s.AddedSpdNotGame);
    return s;
}

void Relic_Debug(int num, Status* s){
    switch(num){
        case 0: printf("[Relic applyStatusType関数]未対応のSubStatusType\n"); break;
        case 1: if(s) Relic_PrintStatusDebug("[Relic_toStatus]", *s);        break;
        case 2: if(s) Relic_PrintStatusDebug("[Relic_toStatus]適用後", *s);   break;
        default: break;
    }
}

// 共通のデバッグ出力関数
void Relic_PrintStatusDebug(const char* label, const Status& s) {
    printf("%s AddedHpNotGame=%d, AddedAtkNotGame=%d, AddedDefNotGame=%d, AddedSpdNotGame=%d\n", 
           label, s.addedHpNotGame, s.addedAtkNotGame, s.addedDefNotGame, s.addedSpdNotGame);
}
