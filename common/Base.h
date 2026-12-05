#pragma once

#include "type/Types.h"
#include "../character/Status.h"

class BattleContext;
class Enemy;
class Character;

// @class Base : 敵・キャラクター必要最低限処理
//@class : Base :
//
//@class : detail
// @@
//
//@class public
// @func : init
// @func : initDmg
// @func : initBool
// @func : heal
// @func : isAlive
// @func : Status_Atk_calc : ステータス管理：攻撃力 再計算
// @func : Status_Def_calc : ステータス管理：防御力 再計算
// @func : Status_Hp_calc : ステータス管理：HP 再計算
// @func : Status_Spd_calc : ステータス管理：速度 再計算
// @func : addBuff : バフ追加
// @func : tickBuffs : ターン開始時、バフ\デバフ ターン処理
// @func : tickBuffsOwnTurn : 自身のターン終了時、バフ\デバフ ターン処理
// @func : tickDot : Dotよる ターン処理
// @func : applyBuffEffect : バフ\デバフ効果適用
// @func : removeBuffEffect : バフ\デバフ効果解除
// @func : extendBuffDuration : バフ\デバフの効果時間延長
// @func : isBuffIdActive : BuffIdが有効か
// @func : isBuffTypeActive : バフ\デバフタイプが有効か
// @func : isBuffActive : バフを持つか
// @func : isDebuffActive : デバフを持つか
// @func : hasBuffStack : バフ\デバフのスタックがあるか
// @func : getCharacterBuff : バフ\デバフ取得
// @func : getEnemyBuff : 敵のバフ\デバフを取得
// @func : isFrozen : 凍結状態か
// @func : isImprisoned : 監禁状態か
// @func : removeBuffByBuffId : IDでバフ\デバフを削除
// @func : removeBuffByEnemySourceId : 敵由来のバフ削除
// @func : countBuffs : バフの数を数える
// @func : countDebuffs : デバフの数を数える


class Base{
public:

    Base();
    ~Base();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    
    Status status;
    std::vector<BuffEntry> buffs;

    //初期化
    void init();
    void initDmg();
    void initBool();
    //ダメージ・回復
    void heal(int amount);
    //生死判定
    bool isAlive() const;

    //バフ後のステータス再計算
    void Status_Atk_calc(bool isGame); 
    void Status_Def_calc(bool isGame); 
    void Status_Hp_calc(bool isGame);  
    void Status_Spd_calc(bool isGame);  

    //バフ・デバフ管理
    void addBuff(BuffEntry buff);                               
    void tickBuffs();                         
    void tickBuffsOwnTurn();                          
    void applyBuffEffect(const BuffEntry& buff);       
    void removeBuffEffect(const BuffEntry& buff);      

    //バフ・デバフの中身書き換え
    void extendBuffDuration(BuffId buffid, int duration);  
    
    //探す
    bool isBuffIdActive(BuffId buffid) const;              
    bool isBuffTypeActive(BuffType type) const;                
    bool isBuffActive() const;                                  
    bool isDebuffActive() const;                                
    bool hasBuffStack(BuffId buffid) const;                     
    BuffEntry* getCharacterBuff(BuffId buffid);                           
    BuffEntry* getEnemyBuff(BuffId buffid, Enemy* target);        
    bool isFrozen() const;                                      
    bool isImprisoned() const;                                  
    //削除
    void removeBuffByBuffId(BuffId buffid);                       
    void removeBuffByEnemySourceId(CharacterID id, Unit_ID enemy_id);  
    //数える
    int countBuffs() const;                       
    int countDebuffs() const;                     

};

