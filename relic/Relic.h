#pragma once

#include <string>
#include "..\common\type\Types.h"
#include "..\common\type\Element.h"
#include "..\character\Status.h"



typedef enum{
    RELIC_HEAD,
    RELIC_HANDS,
    RELIC_BODY,
    RELIC_FEET,
    RELIC_SPHERE,
    RELIC_ROPE,
    RELIC_SLOT_MAX
}RelicSlot;

typedef enum{
    SUBSTAT_HP_FLAT,
    SUBSTAT_HP_PERCENT,
    SUBSTAT_ATK_FLAT,
    SUBSTAT_ATK_PERCENT,
    SUBSTAT_DEF_FLAT,
    SUBSTAT_DEF_PERCENT,
    SUBSTAT_SPD,
    SUBSTAT_SPD_PERCENT,
    SUBSTAT_CRIT_RATE,
    SUBSTAT_CRIT_DMG,
    SUBSTAT_BREAK_EFF,
    SUBSTAT_HEALINGBOOST,
    SUBSTAT_ENERGYREGENE,
    SUBSTAT_EFFECT_HIT,
    SUBSTAT_EFFECT_RES,
    SUBSTAT_COUNT
}SubStatusType;


typedef struct{
    SubStatusType type;
    float value;
}SubStatus;

typedef struct{
    std::string name;
    RelicSlot   slot;

    SubStatusType mainStatusType;
    float         mainStatusValue;

    SubStatus     subStatus[4];
    int           subStatusCount;

    int           setId;
}Relic;

Relic Relic_init();

Status Relic_toStatus(const Relic* r, const Status* baseStatus);

void Relic_Debug(int num, Status* s);
void Relic_PrintStatusDebug(const char* label, const Status& s);
