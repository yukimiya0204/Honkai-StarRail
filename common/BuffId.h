#pragma

#include <string>
#include "../character/Status.h"

typedef enum{
    //バフかデバフかその他だけ
BUFF,
DEBUFF,
NEITHER
}BuffOrDebuff;

typedef enum{
//姫子
DEBUFFID_HIMEKO_ADDITIONAL1,
BUFFID_HIMEKO_ADDITIONAL3,
BUFFID_HIMEKOLIGHTCONE_DMG_ALL_UP,
BUFFID_SEELE_ADDITIONAL1,
BUFFID_SEELE_ADDITIONAL2,
BUFFID_SEELE_SKILL_SPD_BOOST,
BUFFID_SEELE_GIFT_DMG_ALL_UP
}BuffId;

std::string commentedBuff(BuffEntry& buff);