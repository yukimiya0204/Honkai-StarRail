#include <sstream>

#include "BuffComent.h"
#include "BuffId.h"


std::string commentedBuff(BuffEntry& buff){
    std::ostringstream oss;
    switch (buff.buffId)
    {
    case DEBUFFID_HIMEKO_ADDITIONAL1:
        oss << "姫子の昇格２  value: " << buff.value << "duration: " << buff.duration;
        break;
    case BUFFID_HIMEKO_ADDITIONAL3:
        oss << "BUFFID_HIMEKO_ADDITIONAL3  value: " << buff.value << "duration: " << buff.duration;
        break;
    case BUFFID_HIMEKOLIGHTCONE_DMG_ALL_UP:
        oss << "BUFFID_HIMEKOLIGHTCONE_DMG_ALL_UP  value: " << buff.value << "duration" << buff.duration;
        break;
    case BUFFID_SEELE_ADDITIONAL1:
        oss << "BUFFID_SEELE_ADDITIONAL1  value: " << buff.value << "duration: " << buff.duration;
        break;
    case BUFFID_SEELE_ADDITIONAL2:
        oss << "BUFFID_SEELE_ADDITIONAL2  value: " << buff.value << "duration: " << buff.duration;
        break;
    case BUFFID_SEELE_SKILL_SPD_BOOST:
        oss << "BUFFID_SEELE_SKILL_SPD_BOOST  " << buff.value << "duration: " << buff.duration;
        break;
    case BUFFID_SEELE_GIFT_DMG_ALL_UP:
        oss << "BUFFID_SEELE_GIFT_DMG_ALL_UP  " << buff.value << "duration: " << buff.duration;
        break;
    //敵のバフ・デバフ
    case  DEBUFFID_SILVERMANESOLDIER_DEF_BOOST_DOWN:
        oss << "DEBUFFID_SILVERMANESOLDIER_DEF_BOOST_DOWN value" << buff.value << "duration " << buff.duration;
        break; 
    default:
        break;
    }

    return oss.str();
}
