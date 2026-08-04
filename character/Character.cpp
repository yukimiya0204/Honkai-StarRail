#include <cstdio>
#include <algorithm>


#include "Character.h"
#include "../battle/BattleLog.h"
#include "../common/DoTCalc.h"
#include "../loader/JsonLoader.h"
#include "../battle/BattleContext.h"




Character::Character()
    :id(0)
    ,name("")
    ,element(ELEMENT_PHYSICAL)
    ,path(PATH_THEHUNT)
    ,lightCone(nullptr) 
    ,oneMore(false)
    ,isAdditionalTurn(false)
    ,remainingExtraTurn(0)
    {
        status = Status_init();
    }
Character::~Character(){

};



void Character::heal(int amount){
    if(amount < 0) amount = 0;

    status.CurrentHp += amount;
    Status_ClampHp(&status);

    printf("[%s] %d回復 -> %d/%d\n",
    name.c_str(), amount,
    status.CurrentHp, status.MaxHp);
}
/*
int Character::addActionPoint(){
    return ActionPoints += status.Spd;
}

float Character::getAV() const{
    return (BASE_AV - ActionPoints)/status.Spd;
}
*/

void Character::gainEP(float amount){
    status.CurrentEP += amount;
    Status_ClampEP(&status);
}

bool Character::canUseUltimate()const{
    return status.CurrentEP >= status.AbleEP;
}

void Character::consumeEP(){
    status.CurrentEP -= status.AbleEP;
    if(status.CurrentEP < 0){
        printf("ERROR: Because of the minus CurrentEP\n");
    }
}

bool Character::isAlive(){
    return Status_isAlive(&status);
}


//isGameのtrueはあまり使わない
void Character::Status_Atk_calc(bool isGame){
    if(isGame){
        printf("[%s atk in game 1] AddedAtkNotGame=%d AddedAtkValue=%d AddedAtkGame=%d AddedAtk=%d Atk=%d\n",
       name.c_str(),
       status.AddedAtkNotGame,
       status.AtkValue,
       status.AddedAtkGame,
       status.AddedAtk,
       status.Atk);
    //status.AddedAtkGame = (status.Atk * status.AtkBoost);
    status.AddedAtk = (status.Atk * status.AtkBoost) + status.AtkValue;//ゲーム中の攻撃力増加分
    status.RealAtk  = status.Atk + status.AddedAtk;//ゲーム中の攻撃力合計

    printf("[%s atk in game 2] AddedAtkNotGame=%d AddedAtkValue=%d AddedAtkGame=%d AddedAtk=%d Atk=%d\n",
       name.c_str(),
       status.AddedAtkNotGame,
       status.AtkValue,
       status.AddedAtkGame,
       status.AddedAtk,
       status.Atk);
    }else{
    printf("[%s atk not in game 1] AddedAtkNotGame=%d AddedAtkValue=%d AddedAtkGame=%d AddedAtk=%d Atk=%d\n",
       name.c_str(),
       status.AddedAtkNotGame,
       status.AtkValue,
       status.AddedAtkGame,
       status.AddedAtk,
       status.Atk);
        
    status.AddedAtkNotGame = status.AtkValue + (status.Atk * status.AtkBoost);//ゲーム中の攻撃力増加分
    status.RealAtk  = status.Atk + status.AddedAtkNotGame;//ゲーム中の攻撃力合計

    printf("[%s atk not in game 2] AddedAtkNotGame=%d AddedAtkValue=%d AddedAtkGame=%d AddedAtk=%d Atk=%d\n",
       name.c_str(),
       status.AddedAtkNotGame,
       status.AtkValue,
       status.AddedAtkGame,
       status.AddedAtk,
       status.Atk);
    }
}


//756 + 26
void Character::Status_Hp_calc(bool isGame) {
    if(isGame){
    status.AddedHpNotGame = status.HpValue;
    status.AddedHpGame = (status.Hp * status.HpBoost); // HP増加分
    status.AddedHp = status.AddedHpGame + status.AddedHpNotGame;
    status.MaxHp = status.Hp + status.AddedHp;    // 最大HPに加算
    status.CurrentHp  += status.AddedHp;     // 現在HPに加算
    }else{
    status.AddedHpNotGame = status.HpValue + (status.HpValue * status.HpBoost); // HP増加分
    status.MaxHp = status.Hp + status.AddedHpNotGame;    // 最大HPに加算
    status.CurrentHp =  status.MaxHp;     // 現在HPに加算
    }
}

void Character::Status_Def_calc(bool isGame) {
    if (isGame) {
        status.AddedDefNotGame = status.DefValue;
        status.AddedDefGame = (status.Def * status.DefBoost);
        status.AddedDef = status.AddedDefGame + status.AddedDefNotGame; // ゲーム中の防御力増加分
        status.RealDef = status.Def + status.AddedDef;                  // ゲーム中の防御力合計
    } else {
        status.AddedDefNotGame = status.DefValue + (status.Def * status.DefBoost);    // ゲーム外での防御力増加分
        status.RealDef = status.Def + status.AddedDefNotGame;          // ゲーム外での防御力合計
    }
}

void Character::Status_Spd_calc(bool isGame) {
    if (isGame) {
        status.AddedSpdNotGame = status.SpdValue;
        status.AddedSpdGame = (status.Spd * status.SpdBoost);
        status.AddedSpd = status.AddedSpdGame + status.AddedSpdNotGame; // ゲーム中の速度増加分
        status.RealSpd = status.Spd + status.AddedSpd;                  // ゲーム中の速度合計
    } else {
        status.AddedSpdNotGame = status.SpdValue + (status.Spd * status.SpdBoost);                     // ゲーム外での速度増加分
        status.RealSpd = status.Spd + status.AddedSpdNotGame;          // ゲーム外での速度合計
    }
}

//------------------------------------
//ステータスバフ・デバフ処理
//-----------------------------------

void Character::addBuff(BuffEntry buff){
    buffs.push_back(buff);
    applyBuffEffect(buff);
}



void Character::tickBuffs(const BattleContext& ctx){

    // まず全バフの効果を status から取り除く
    for(auto& buff : buffs){
        removeBuffEffect(buff);
    }
    tickDebuffs(ctx);

    // durationを減らして期限切れを削除
    for(auto& buff : buffs){
        if(buff.durationType == DURATION_TYPE_TURN ) {
            buff.duration--;
            printf("[Duration] %dターン\n", buff.duration);//デバック
        }
    }

    buffs.erase(
        std::remove_if(buffs.begin(), buffs.end(),
            [](const BuffEntry& b){ return b.duration <= 0; }),
        buffs.end()
    );

    // 残ったバフの効果を再適用
    for(auto& buff : buffs){
        applyBuffEffect(buff);
    }


}

void Character::tickBuffsOwnTurn(){
     for(auto& buff : buffs){
        removeBuffEffect(buff);
    }

    // OWN_TURN タイプを全部削除
    buffs.erase(
        std::remove_if(buffs.begin(), buffs.end(),
            [](const BuffEntry& b){
                return b.durationType == DURATION_TYPE_OWN_TURN;
            }),
        buffs.end()
    );

    for(auto& buff : buffs){
        applyBuffEffect(buff);
    }
}

// バフ効果をstatusに適用
void Character::applyBuffEffect(const BuffEntry& buff){
    switch(buff.type){
     //======基礎ステータス======
        case BUFF_HP_UP: status.HpBoost += buff.value; break;
        case BUFF_ATK_UP: status.AtkBoost += buff.value; break;
        case BUFF_DEF_UP: status.DefBoost += buff.value; break;
        case BUFF_SPD_UP: status.SpdBoost += buff.value; break;
        case DEBUFF_HP_DOWN: status.HpBoost -= buff.value; break;
        case DEBUFF_ATK_DOWN: status.AtkBoost -= buff.value; break;
        case DEBUFF_DEF_DOWN: status.DefBoost -= buff.value; break;
        case DEBUFF_SPD_DOWN: status.SpdBoost -= buff.value; break;

        //=======会心============
        case BUFF_CRIT_RATE_UP: status.CritRate += buff.value; break;
        case BUFF_CRIT_DMG_UP: status.CritDmg += buff.value; break;
        case DEBUFF_CRIT_RATE_DOWN: status.CritRate -= buff.value; break;
        case DEBUFF_CRIT_DMG_DOWN: status.CritDmg -= buff.value; break;

        //=====属性与ダメージ=====
        case BUFF_PHYSICAL_DMG_UP: status.Physical_DMG_Boost += buff.value; break;
        case BUFF_FIRE_DMG_UP: status.Fire_DMG_Boost += buff.value; break;
        case BUFF_ICE_DMG_UP: status.Ice_DMG_Boost += buff.value; break;
        case BUFF_LIGHTNING_DMG_UP: status.Lightning_DMG_Boost += buff.value; break;
        case BUFF_WIND_DMG_UP: status.Wind_DMG_Boost += buff.value; break;
        case BUFF_QUANTUM_DMG_UP: status.Quantum_DMG_Boost += buff.value; break;
        case BUFF_IMAGINARY_DMG_UP: status.Imaginary_DMG_Boost += buff.value; break;
        case BUFF_ELEMENT_DMG_ALL_UP:
            status.Physical_DMG_Boost += buff.value;
            status.Fire_DMG_Boost += buff.value;
            status.Ice_DMG_Boost += buff.value;
            status.Lightning_DMG_Boost += buff.value;
            status.Wind_DMG_Boost += buff.value;
            status.Quantum_DMG_Boost += buff.value;
            status.Imaginary_DMG_Boost += buff.value;
            break;  
        case DEBUFF_PHYSICAL_DMG_DOWN: status.Physical_DMG_Boost -= buff.value; break;
        case DEBUFF_FIRE_DMG_DOWN: status.Fire_DMG_Boost -= buff.value; break;
        case DEBUFF_ICE_DMG_DOWN: status.Ice_DMG_Boost -= buff.value; break;
        case DEBUFF_LIGHTNING_DMG_DOWN: status.Lightning_DMG_Boost -= buff.value; break;
        case DEBUFF_WIND_DMG_DOWN: status.Wind_DMG_Boost -= buff.value; break;
        case DEBUFF_QUANTUM_DMG_DOWN: status.Quantum_DMG_Boost -= buff.value; break;
        case DEBUFF_IMAGINARY_DMG_DOWN: status.Imaginary_DMG_Boost -= buff.value; break;
        case DEBUFF_ELEMENT_DMG_ALL_DOWN:
            status.Physical_DMG_Boost -= buff.value;
            status.Fire_DMG_Boost -= buff.value;
            status.Ice_DMG_Boost -= buff.value;
            status.Lightning_DMG_Boost -= buff.value;
            status.Wind_DMG_Boost -= buff.value;
            status.Quantum_DMG_Boost -= buff.value;
            status.Imaginary_DMG_Boost -= buff.value;
            break;
        //=====その他の与ダメージ=====
        case BUFF_BASIC_DMG_UP: status.Basic_DMG_Boost += buff.value; break;
        case BUFF_SKILL_DMG_UP: status.Skill_DMG_Boost += buff.value; break;
        case BUFF_ULT_DMG_UP: status.Ult_DMG_Boost += buff.value; break;
        case BUFF_DMG_ALL_UP:
            status.Basic_DMG_Boost += buff.value;
            status.Skill_DMG_Boost += buff.value;
            status.Ult_DMG_Boost += buff.value; break;
        case DEBUFF_BASIC_DMG_DOWN: status.Basic_DMG_Boost -= buff.value; break;
        case DEBUFF_SKILL_DMG_DOWN: status.Skill_DMG_Boost -= buff.value; break;
        case DEBUFF_ULT_DMG_DOWN: status.Ult_DMG_Boost -= buff.value; break;
        case DEBUFF_DMG_ALL_DOWN:
            status.Basic_DMG_Boost -= buff.value;
            status.Skill_DMG_Boost -= buff.value;
            status.Ult_DMG_Boost -= buff.value; break;

        //=====防御関連=====
        case BUFF_DEF_IGNORE_UP: status.def_Ignore += buff.value; break;

        //=====属性耐性貫通=====
        case BUFF_PHYSICAL_RES: status.Physical_RES += buff.value; break;
        case BUFF_FIRE_RES: status.Fire_RES += buff.value; break;
        case BUFF_ICE_RES: status.Ice_RES += buff.value; break;
        case BUFF_LIGHTNING_RES: status.Lightning_RES += buff.value; break;
        case BUFF_WIND_RES: status.Wind_RES += buff.value; break;
        case BUFF_QUANTUM_RES: status.Quantum_RES += buff.value; break;
        case BUFF_IMAGINARY_RES: status.Imaginary_RES += buff.value; break;
        case DEBUFF_PHYSICAL_RES_DOWN: status.Physical_RES -= buff.value; break;
        case DEBUFF_FIRE_RES_DOWN: status.Fire_RES -= buff.value; break;
        case DEBUFF_ICE_RES_DOWN: status.Ice_RES -= buff.value; break;
        case DEBUFF_LIGHTNING_RES_DOWN: status.Lightning_RES -= buff.value; break;
        case DEBUFF_WIND_RES_DOWN: status.Wind_RES -= buff.value; break;
        case DEBUFF_QUANTUM_RES_DOWN: status.Quantum_RES -= buff.value; break;
        case DEBUFF_IMAGINARY_RES_DOWN: status.Imaginary_RES -= buff.value; break;

        //=====属性耐性=====
        case BUFF_PHYSICAL_RES_PEN_UP: status.Physical_RES_PEN += buff.value; break;
        case BUFF_FIRE_RES_PEN_UP: status.Fire_RES_PEN += buff.value; break;
        case BUFF_ICE_RES_PEN_UP: status.Ice_RES_PEN += buff.value; break;
        case BUFF_LIGHTNING_RES_PEN_UP: status.Lightning_RES_PEN += buff.value; break;
        case BUFF_WIND_RES_PEN_UP: status.Wind_RES_PEN += buff.value; break;
        case BUFF_QUANTUM_RES_PEN_UP: status.Quantum_RES_PEN += buff.value; break;
        case BUFF_IMAGINARY_RES_PEN_UP: status.Imaginary_RES_PEN += buff.value; break;
        case DEBUFF_PHYSICAL_RES_PEN_DOWN: status.Physical_RES_PEN -= buff.value; break;
        case DEBUFF_FIRE_RES_PEN_DOWN: status.Fire_RES_PEN -= buff.value; break;
        case DEBUFF_ICE_RES_PEN_DOWN: status.Ice_RES_PEN -= buff.value; break;
        case DEBUFF_LIGHTNING_RES_PEN_DOWN: status.Lightning_RES_PEN -= buff.value; break;
        case DEBUFF_WIND_RES_PEN_DOWN: status.Wind_RES_PEN -= buff.value; break;
        case DEBUFF_QUANTUM_RES_PEN_DOWN: status.Quantum_RES_PEN -= buff.value; break;
        case DEBUFF_IMAGINARY_RES_PEN_DOWN: status.Imaginary_RES_PEN -= buff.value; break;

        //=====属性被ダメージ=====
        case BUFF_PHYSICAL_DMG_TAKEN_UP: status.Physical_DMG_Taken += buff.value; break;
        case BUFF_FIRE_DMG_TAKEN_UP: status.Fire_DMG_Taken += buff.value; break;
        case BUFF_ICE_DMG_TAKEN_UP: status.Ice_DMG_Taken += buff.value; break;
        case BUFF_LIGHTNING_DMG_TAKEN_UP: status.Lightning_DMG_Taken += buff.value; break;
        case BUFF_WIND_DMG_TAKEN_UP: status.Wind_DMG_Taken += buff.value; break;
        case BUFF_QUANTUM_DMG_TAKEN_UP: status.Quantum_DMG_Taken += buff.value; break;
        case BUFF_IMAGINARY_DMG_TAKEN_UP: status.Imaginary_DMG_Taken += buff.value; break;
        case DEBUFF_PHYSICAL_DMG_TAKEN_DOWN: status.Physical_DMG_Taken -= buff.value; break;
        case DEBUFF_FIRE_DMG_TAKEN_DOWN: status.Fire_DMG_Taken -= buff.value; break;
        case DEBUFF_ICE_DMG_TAKEN_DOWN: status.Ice_DMG_Taken -= buff.value; break;
        case DEBUFF_LIGHTNING_DMG_TAKEN_DOWN: status.Lightning_DMG_Taken -= buff.value; break;
        case DEBUFF_WIND_DMG_TAKEN_DOWN: status.Wind_DMG_Taken -= buff.value; break;
        case DEBUFF_QUANTUM_DMG_TAKEN_DOWN: status.Quantum_DMG_Taken -= buff.value; break;
        case DEBUFF_IMAGINARY_DMG_TAKEN_DOWN: status.Imaginary_DMG_Taken -= buff.value; break;

        //=====その他の被ダメージ=====
        case BUFF_BASIC_DMG_TAKEN_UP: status.Basic_DMG_Taken += buff.value; break;
        case BUFF_SKILL_DMG_TAKEN_UP: status.Skill_DMG_Taken += buff.value; break;
        case BUFF_ULT_DMG_TAKEN_UP: status.Ult_DMG_Taken += buff.value; break;
        case BUFF_FOLLOW_DMG_TAKEN_UP: status.Follow_DMG_Taken += buff.value; break;
        case BUFF_DOT_DMG_TAKEN_UP: status.Dot_DMG_Taken += buff.value; break;
        case BUFF_ADDITIONAL_DMG_TAKEN_UP: status.Additional_DMG_Taken += buff.value; break;
        case DEBUFF_BASIC_DMG_TAKEN_DOWN: status.Basic_DMG_Taken -= buff.value; break;
        case DEBUFF_SKILL_DMG_TAKEN_DOWN: status.Skill_DMG_Taken -= buff.value; break;
        case DEBUFF_ULT_DMG_TAKEN_DOWN: status.Ult_DMG_Taken -= buff.value; break;
        case DEBUFF_FOLLOW_DMG_TAKEN_DOWN: status.Follow_DMG_Taken -= buff.value; break;
        case DEBUFF_DOT_DMG_TAKEN_DOWN: status.Dot_DMG_Taken -= buff.value; break;
        case DEBUFF_ADDITIONAL_DMG_TAKEN_DOWN: status.Additional_DMG_Taken -= buff.value; break;
        default: break;
    }
}

// バフ効果をstatusから取り除く
void Character::removeBuffEffect(const BuffEntry& buff){
    switch(buff.type){
       //======基礎ステータス======
        case BUFF_HP_UP: status.HpBoost -= buff.value; break;
        case BUFF_ATK_UP: status.AtkBoost -= buff.value; break;
        case BUFF_DEF_UP: status.DefBoost -= buff.value; break;
        case BUFF_SPD_UP: status.SpdBoost -= buff.value; break;
        case DEBUFF_HP_DOWN: status.HpBoost += buff.value; break;
        case DEBUFF_ATK_DOWN: status.AtkBoost += buff.value; break;
        case DEBUFF_DEF_DOWN: status.DefBoost += buff.value; break;
        case DEBUFF_SPD_DOWN: status.SpdBoost += buff.value; break;

        //=======会心============
        case BUFF_CRIT_RATE_UP: status.CritRate -= buff.value; break;
        case BUFF_CRIT_DMG_UP: status.CritDmg -= buff.value; break;
        case DEBUFF_CRIT_RATE_DOWN: status.CritRate += buff.value; break;
        case DEBUFF_CRIT_DMG_DOWN: status.CritDmg += buff.value; break;

        //=====属性与ダメージ=====
        case BUFF_PHYSICAL_DMG_UP: status.Physical_DMG_Boost -= buff.value; break;
        case BUFF_FIRE_DMG_UP: status.Fire_DMG_Boost -= buff.value; break;
        case BUFF_ICE_DMG_UP: status.Ice_DMG_Boost -= buff.value; break;
        case BUFF_LIGHTNING_DMG_UP: status.Lightning_DMG_Boost -= buff.value; break;
        case BUFF_WIND_DMG_UP: status.Wind_DMG_Boost -= buff.value; break;
        case BUFF_QUANTUM_DMG_UP: status.Quantum_DMG_Boost -= buff.value; break;
        case BUFF_IMAGINARY_DMG_UP: status.Imaginary_DMG_Boost -= buff.value; break;
        case BUFF_ELEMENT_DMG_ALL_UP:
            status.Physical_DMG_Boost -= buff.value;
            status.Fire_DMG_Boost -= buff.value;
            status.Ice_DMG_Boost -= buff.value;
            status.Lightning_DMG_Boost -= buff.value;
            status.Wind_DMG_Boost -= buff.value;
            status.Quantum_DMG_Boost -= buff.value;
            status.Imaginary_DMG_Boost -= buff.value;
            break;
        case DEBUFF_PHYSICAL_DMG_DOWN: status.Physical_DMG_Boost += buff.value; break;
        case DEBUFF_FIRE_DMG_DOWN: status.Fire_DMG_Boost += buff.value; break;
        case DEBUFF_ICE_DMG_DOWN: status.Ice_DMG_Boost += buff.value; break;
        case DEBUFF_LIGHTNING_DMG_DOWN: status.Lightning_DMG_Boost += buff.value; break;
        case DEBUFF_WIND_DMG_DOWN: status.Wind_DMG_Boost += buff.value; break;
        case DEBUFF_QUANTUM_DMG_DOWN: status.Quantum_DMG_Boost += buff.value; break;
        case DEBUFF_IMAGINARY_DMG_DOWN: status.Imaginary_DMG_Boost += buff.value; break;
        case DEBUFF_ELEMENT_DMG_ALL_DOWN:
            status.Physical_DMG_Boost += buff.value;
            status.Fire_DMG_Boost += buff.value;
            status.Ice_DMG_Boost += buff.value;
            status.Lightning_DMG_Boost += buff.value;
            status.Wind_DMG_Boost += buff.value;
            status.Quantum_DMG_Boost += buff.value;
            status.Imaginary_DMG_Boost += buff.value;
            break;
        //=====その他の与ダメージ=====
        case BUFF_BASIC_DMG_UP: status.Basic_DMG_Boost -= buff.value; break;
        case BUFF_SKILL_DMG_UP: status.Skill_DMG_Boost -= buff.value; break;
        case BUFF_ULT_DMG_UP: status.Ult_DMG_Boost -= buff.value; break;
        case BUFF_DMG_ALL_UP:
            status.Basic_DMG_Boost -= buff.value;
            status.Skill_DMG_Boost -= buff.value;
            status.Ult_DMG_Boost -= buff.value; break;
        case DEBUFF_BASIC_DMG_DOWN: status.Basic_DMG_Boost += buff.value; break;
        case DEBUFF_SKILL_DMG_DOWN: status.Skill_DMG_Boost += buff.value; break;
        case DEBUFF_ULT_DMG_DOWN: status.Ult_DMG_Boost += buff.value; break;
        case DEBUFF_DMG_ALL_DOWN:
            status.Basic_DMG_Boost += buff.value;
            status.Skill_DMG_Boost += buff.value;
            status.Ult_DMG_Boost += buff.value; break;

        //=====防御関連=====
        case BUFF_DEF_IGNORE_UP: status.def_Ignore -= buff.value; break;

        //=====属性耐性貫通=====
        case BUFF_PHYSICAL_RES: status.Physical_RES -= buff.value; break;
        case BUFF_FIRE_RES: status.Fire_RES -= buff.value; break;
        case BUFF_ICE_RES: status.Ice_RES -= buff.value; break;
        case BUFF_LIGHTNING_RES: status.Lightning_RES -= buff.value; break;
        case BUFF_WIND_RES: status.Wind_RES -= buff.value; break;
        case BUFF_QUANTUM_RES: status.Quantum_RES -= buff.value; break;
        case BUFF_IMAGINARY_RES: status.Imaginary_RES -= buff.value; break;
        case DEBUFF_PHYSICAL_RES_DOWN: status.Physical_RES += buff.value; break;
        case DEBUFF_FIRE_RES_DOWN: status.Fire_RES += buff.value; break;
        case DEBUFF_ICE_RES_DOWN: status.Ice_RES += buff.value; break;
        case DEBUFF_LIGHTNING_RES_DOWN: status.Lightning_RES += buff.value; break;
        case DEBUFF_WIND_RES_DOWN: status.Wind_RES += buff.value; break;
        case DEBUFF_QUANTUM_RES_DOWN: status.Quantum_RES += buff.value; break;
        case DEBUFF_IMAGINARY_RES_DOWN: status.Imaginary_RES += buff.value; break;

        //=====属性耐性=====
        case BUFF_PHYSICAL_RES_PEN_UP: status.Physical_RES_PEN -= buff.value; break;
        case BUFF_FIRE_RES_PEN_UP: status.Fire_RES_PEN -= buff.value; break;
        case BUFF_ICE_RES_PEN_UP: status.Ice_RES_PEN -= buff.value; break;
        case BUFF_LIGHTNING_RES_PEN_UP: status.Lightning_RES_PEN -= buff.value; break;
        case BUFF_WIND_RES_PEN_UP: status.Wind_RES_PEN -= buff.value; break;
        case BUFF_QUANTUM_RES_PEN_UP: status.Quantum_RES_PEN -= buff.value; break;
        case BUFF_IMAGINARY_RES_PEN_UP: status.Imaginary_RES_PEN -= buff.value; break;
        case DEBUFF_PHYSICAL_RES_PEN_DOWN: status.Physical_RES_PEN += buff.value; break;
        case DEBUFF_FIRE_RES_PEN_DOWN: status.Fire_RES_PEN += buff.value; break;
        case DEBUFF_ICE_RES_PEN_DOWN: status.Ice_RES_PEN += buff.value; break;
        case DEBUFF_LIGHTNING_RES_PEN_DOWN: status.Lightning_RES_PEN += buff.value; break;
        case DEBUFF_WIND_RES_PEN_DOWN: status.Wind_RES_PEN += buff.value; break;
        case DEBUFF_QUANTUM_RES_PEN_DOWN: status.Quantum_RES_PEN += buff.value; break;
        case DEBUFF_IMAGINARY_RES_PEN_DOWN: status.Imaginary_RES_PEN += buff.value; break;

        //=====属性被ダメージ=====
        case BUFF_PHYSICAL_DMG_TAKEN_UP: status.Physical_DMG_Taken -= buff.value; break;
        case BUFF_FIRE_DMG_TAKEN_UP: status.Fire_DMG_Taken -= buff.value; break;
        case BUFF_ICE_DMG_TAKEN_UP: status.Ice_DMG_Taken -= buff.value; break;
        case BUFF_LIGHTNING_DMG_TAKEN_UP: status.Lightning_DMG_Taken -= buff.value; break;
        case BUFF_WIND_DMG_TAKEN_UP: status.Wind_DMG_Taken -= buff.value; break;
        case BUFF_QUANTUM_DMG_TAKEN_UP: status.Quantum_DMG_Taken -= buff.value; break;
        case BUFF_IMAGINARY_DMG_TAKEN_UP: status.Imaginary_DMG_Taken -= buff.value; break;
        case DEBUFF_PHYSICAL_DMG_TAKEN_DOWN: status.Physical_DMG_Taken += buff.value; break;
        case DEBUFF_FIRE_DMG_TAKEN_DOWN: status.Fire_DMG_Taken += buff.value; break;
        case DEBUFF_ICE_DMG_TAKEN_DOWN: status.Ice_DMG_Taken += buff.value; break;
        case DEBUFF_LIGHTNING_DMG_TAKEN_DOWN: status.Lightning_DMG_Taken += buff.value; break;
        case DEBUFF_WIND_DMG_TAKEN_DOWN: status.Wind_DMG_Taken += buff.value; break;
        case DEBUFF_QUANTUM_DMG_TAKEN_DOWN: status.Quantum_DMG_Taken += buff.value; break;
        case DEBUFF_IMAGINARY_DMG_TAKEN_DOWN: status.Imaginary_DMG_Taken += buff.value; break;

        //=====その他の被ダメージ=====
        case BUFF_BASIC_DMG_TAKEN_UP: status.Basic_DMG_Taken -= buff.value; break;
        case BUFF_SKILL_DMG_TAKEN_UP: status.Skill_DMG_Taken -= buff.value; break;
        case BUFF_ULT_DMG_TAKEN_UP: status.Ult_DMG_Taken -= buff.value; break;
        case BUFF_FOLLOW_DMG_TAKEN_UP: status.Follow_DMG_Taken -= buff.value; break;
        case BUFF_DOT_DMG_TAKEN_UP: status.Dot_DMG_Taken -= buff.value; break;
        case BUFF_ADDITIONAL_DMG_TAKEN_UP: status.Additional_DMG_Taken -= buff.value; break;
        case DEBUFF_BASIC_DMG_TAKEN_DOWN: status.Basic_DMG_Taken += buff.value; break;
        case DEBUFF_SKILL_DMG_TAKEN_DOWN: status.Skill_DMG_Taken += buff.value; break;
        case DEBUFF_ULT_DMG_TAKEN_DOWN: status.Ult_DMG_Taken += buff.value; break;
        case DEBUFF_FOLLOW_DMG_TAKEN_DOWN: status.Follow_DMG_Taken += buff.value; break;
        case DEBUFF_DOT_DMG_TAKEN_DOWN: status.Dot_DMG_Taken += buff.value; break;
        case DEBUFF_ADDITIONAL_DMG_TAKEN_DOWN: status.Additional_DMG_Taken += buff.value; break;
        default: break;
    }
}



//バフ・デバフのidだけで識別する
void Character::removeBuffByBuffId(BuffId buffid){
    printf("[Character::removeBuffByBuffId] target=%d startSize=%zu\n", (int)buffid, buffs.size());

    // 同じbuffIdのバフだけ効果を除去
    for(auto& buff : buffs){
        if(buff.buffId == buffid){
            printf("  removing effect: buffId=%d type=%d sourceId=%d\n", (int)buff.buffId, (int)buff.type, (int)buff.sourceId);
            removeBuffEffect(buff);
        }
    }

    // 同じbuffIdのバフだけ削除
    auto removed = std::remove_if(buffs.begin(), buffs.end(),
        [buffid](const BuffEntry& b){
            return b.buffId == buffid;
        });

    buffs.erase(removed, buffs.end());
    printf("[Character::removeBuffByBuffId] endSize=%zu\n", buffs.size());
}


//--------------------------
//DoT処理 味方がうける処理
//-------------------------
void Character::tickDebuffs(const BattleContext& ctx) {
    for(auto & buff : buffs){
        if(buff.IsSkill){
            tickSkillDebuffs(ctx, buff);
            continue;
        }
    }

    for(auto& buff : buffs){
        switch(buff.type){

            case DEBUFF_BURN:
            {
                // sourceId からアタッカーのステータスを取得
                Status* attackerStatus = ctx.getStatusById(buff.sourceId);
                int dmg = CalcBurnDmg(attackerStatus, &status);
                takeDamage(dmg, ELEMENT_FIRE);
                BattleLog::addDamage(EnemyLoader::idToNameJp(buff.sourceId) ,JsonLoader::idToNameJp(id), 
                dmg, false, "dot_burn");
                printf("[火傷] %s に %d ダメージ (残り%dターン)\n",//デバック用
                    name.c_str(), dmg, buff.duration);
                break;
            }

            case DEBUFF_SHOCK:
            {
                // sourceId からアタッカーのステータスを取得
                Status* attackerStatus = ctx.getStatusById(buff.sourceId);
                int dmg = CalcShockDmg(attackerStatus, &status);
                takeDamage(dmg, ELEMENT_LIGHTNING);
                BattleLog::addDamage(EnemyLoader::idToNameJp(buff.sourceId) ,JsonLoader::idToNameJp(id), 
                dmg, false, "dot_shock");
                printf("[感電] %s に %d ダメージ (残り%dターン)\n",//デバック用
                    name.c_str(), dmg, buff.duration);
                break;
            }

            case DEBUFF_WINDSHEAR:
            {
                // sourceId からアタッカーのステータスを取得
                Status* attackerStatus = ctx.getStatusById(buff.sourceId);
                int dmg = CalcWindshearDmg(attackerStatus, &status, buff.stack);
                takeDamage(dmg, ELEMENT_WIND);
                BattleLog::addDamage(EnemyLoader::idToNameJp(buff.sourceId) ,JsonLoader::idToNameJp(id), 
                dmg, false, "dot_shock");
                printf("[風化] %s に %d ダメージ (残り%dターン)\n",
                    name.c_str(), dmg, buff.duration);
                break;
            }

            default: break;
        }
    }
}

bool Character::isFrozen() const {
    for(const auto& buff : buffs){
        if(buff.type == DEBUFF_FREEZE) return true;
    }
    return false;
}

bool Character::isImprisoned() const {
    for(const auto& buff : buffs){
        if(buff.type == DEBUFF_IMPRISMONMENT) return true;
    }
    return false;
}

void Character::tickSkillDebuffs(const BattleContext& ctx, const BuffEntry& buff){

    switch(buff.buffId){
        case DEBUFFID_SILVERMANEGUNNER_BLEED:
        {
            Status* attackerstatus = ctx.getStatusById(buff.sourceId);
            int dmg = SilvermaneGunnerSkillBleedDmg(attackerstatus, &status, buff.value);
            takeDamage(dmg, ELEMENT_PHYSICAL);  
            BattleLog::addDamage(JsonLoader::idToNameJp(buff.sourceId),EnemyLoader::idToNameJp(id), 
            dmg, false, "dot_bleed");
            printf("[スキル持続] %s に %d ダメージ (残り%dターン)\n",//デバック用
            name.c_str(), dmg, buff.duration);
            break;
        }
        default : break;
    }
    
}

void Character::equipLightCone(LightCone* lc){
    if(lightCone != nullptr){
        printf("[%s]%sを外す", name.c_str(), lightCone->name.c_str());
        lightCone = nullptr;
    }
  
    if(lc == nullptr){
        printf("[%s] 光円錐を外した\n", name.c_str());
        return;
    }

    lightCone = lc;

    // 基礎ステータスは常に加算
    status = Status_add(status, lc->baseStatus);
    printf("[%s] 光円錐 %s を装備しました\n",
        name.c_str(), lc->name.c_str());
        
    if(lc->path == path){
        lc->onEquip(this);
    } else {
        printf("[警告] %s の運命と光円錐の運命が一致しないため"
               "追加効果は発動しません\n", name.c_str());
    }

    
}




void Character::printStatus(){
    printf("=== %s ===\n", name.c_str());
    Status_print(&status);
    printf("SP      : %d / %d\n", 0, MAX_SKILL_POINTS);
    printf("Buff    : %zu個\n", buffs.size());
}

void Character::printfBuffs(){
    for(auto& b : buffs){
    printf("=== %s ===", name.c_str());
    printf("buff    :%s\n", JsonLoader::BuffDebuffTypeToString(b.type).c_str());
    printf("value   :%.1f\n", b.value);
    }
}