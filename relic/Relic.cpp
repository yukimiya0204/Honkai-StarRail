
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
            s->HpValue += (int)value;
            break;
        case SUBSTAT_HP_PERCENT:
            s->AddedHpNotGame += (int)(baseStatus->Hp * value);
            break;
        case SUBSTAT_ATK_FLAT:
            s->AtkValue += (int)value;
            break;
        case SUBSTAT_ATK_PERCENT:
            s->AddedAtkNotGame += (int)(baseStatus->Atk * value);
            printf("[substat]%d\n", s->AddedAtkNotGame);
            break;
        case SUBSTAT_DEF_FLAT:
            s->DefValue += (int)value;
            break;
        case SUBSTAT_DEF_PERCENT:
            s->AddedDefNotGame += (int)(baseStatus->Def * value);
            break;
        case SUBSTAT_SPD:
            s->SpdValue += (int)value;
            break;
        case SUBSTAT_CRIT_RATE:
            s->CritRate += value;
            break;
        case SUBSTAT_CRIT_DMG:
            s->CritDmg += value;
            break;
        case SUBSTAT_BREAK_EFF:
            s->BreakEff += value;
            break;
        case SUBSTAT_HEALINGBOOST:
            s->HealingBoost += value;
            break;
        case SUBSTAT_ENERGYREGENE:
            s->EnergyRegene += value;
            break;
        case SUBSTAT_EFFECT_HIT:
            s->EffectHit += value;
            break;
        case SUBSTAT_EFFECT_RES:
            s->EffectRes += value;
            break;
        default:
            printf("[Relic applyStatusType関数]未対応のSubStatusType\n");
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
        printf("[Relic_toStatus]AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", s.AddedHpNotGame, s.AddedAtkNotGame, s.AddedDefNotGame, s.AddedSpdNotGame);
    }
   
    printf("[Relic_toStatus]適用後AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", s.AddedHpNotGame, s.AddedAtkNotGame, s.AddedDefNotGame, s.AddedSpdNotGame);
    return s;
}

