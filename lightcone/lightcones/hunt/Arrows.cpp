#include <cstdio>

#include "Arrows.h"
#include "../../../character/Character.h"
#include "../../../loader/JsonLoader.h"
#include "../../../battle/BattleContext.h"


Arrows::Arrows(int rank) {
    id = LIGHTCONE_ID_Arrows;
    name       = "";
    classkey   = "Arrows";
    this->rank = rank;
    path       = PATH_THEHUNT;

    
}

// 重畳数に応じたブースト値（1〜5段階）
float Arrows::CritRateTable() const 
{
    // 重畳1: 6%, 2: 7%, 3: 8%, 4: 9%, 5: 10%
    const float table[] = { 0.06f, 0.07f, 0.08f, 0.09f, 0.10f };
    return table[rank - 1];
}


void Arrows::onEquiped() 
{

}