#include <cstdio>

#include "BuffComent.h"


void buffComent(BuffEntry buff){
    switch (buff.buffId)
    {
    case BUFFID_HIMEKO_ADDITIONAL3:
        printf("himeko buff !!!!!!!!!!!!!!!!!\n");
        break;
    
    default:
        break;
    }

}

void debuffComent(BuffEntry debuff){
    switch (debuff.buffId)
    {
    case DEBUFFID_HIMEKO_ADDITIONAL1:
        printf("himeko debuff !!!!!!!!!!!!!!!!!\n");
        break;
    
    default:
        break;
    }

}