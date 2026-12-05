#pragma once

#include "../../character/Status.h"
//@class : CharacterTable : キャラクター・敵のパラメータを管理
//
//@class : detail
// @@配列と変数を定義し、そのキャラクターのステータスに応じて値が変化する。
//
//@class public
// @func : Inititalize

class CharacterTable {
public:
    virtual void Inititalize(Status* status) = 0;
private:
    Status* status;
};


//Basic attack parameters
    // buff parameters

    // gained EP parameters

    // hit count parameters

    // reduced toughness parameters

    // others parameters


//Skill parameters
    // buff parameters

    //character charge stack

    // gained EP parameters

    // hit count parameters

    // reduced toughness parameters

    // others parameters


//Ult parameters
    // buff parameters

    // character charge stack

    // gained EP parameters

    // hit count parameters

    // reduced toughness parameters

    // others parameters


//Gift parameters
    // buff parameters

    // character charge stack

    // gained EP parameters

    // hit count parameters

    // reduced toughness parameters

    // others parameters



// additional ability parameters
    // additional1

    // additional2

    // additional3


    // others parameters
    


/*
??Tables contains all the trajectory tables related to the character Blade's parameter.
Tables: 
                    軌跡: 
                    軌跡: 


通常攻撃パラメータ:
    -----バフパラメータ-----

    -----チャージスタック-----
    
    -----EP獲得量-----

    -----命中回数-----
    
    -----靭性削り量-----
    
    -----その他-----

スキルパラメータ:
    -----バフパラメータ-----

    -----チャージスタック-----
    
    -----EP獲得量-----

    -----命中回数-----
    
    -----靭性削り量-----
    
    -----その他-----

必殺技パラメータ:
    -----バフパラメータ-----

    -----チャージスタック-----
    
    -----EP獲得量-----

    -----命中回数-----
    
    -----靭性削り量-----
    
    -----その他-----

天賦パラメータ:
    -----バフパラメータ-----

    -----チャージスタック-----
    
    -----EP獲得量-----

    -----命中回数-----
    
    -----靭性削り量-----
    
    -----その他-----
  

追加能力1:
    
追加能力2:
    
追加能力3:
    
*/
