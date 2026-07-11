#include <cstdio>

#include "Seele.h"
#include "../../battle/DamageCalc.h"
#include "../../battle/BattleSimulator.h"




Seele::Seele(){
    //Character基底クラスのメンバを設定
    
    name = "Seele";
    element = ELEMENT_IMAGINARY;
    path = PATH_THEHUNT;

    //固有ステート初期化
        trailblazingCharges = 0;
        canFollowUp         = false;
    //ステータスはCharacterFactory::create()で注入されるので
    //設定しない
}

Seele::~Seele(){
    //何もしない
}