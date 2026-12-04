#pragma once
#include "Math.h"
#include "type/Types.h"
#include "type/Element.h"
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
// @func : Status_Atk_calc
// @func : Status_Def_calc
// @func : Status_Hp_calc
// @func : Status_Spd_calc
// @func : addBuff
// @func : tickBuffs
// @func : tickBuffsOwnTurn
// @func : applyBuffEffect
// @func : removeBuffEffect
// @func : extendBuffDuration
// @func : isBuffIdActive
// @func : isBuffTypeActive
// @func : isBuffActive
// @func : isDebuffActive
// @func : hasBuffStack
// @func : hasBuffToCharacter
// @func : hasBuffToEnemy
// @func : getCharacterBuff
// @func : getEnemyBuff
// @func : isFrozen
// @func : isImprisoned
// @func : removeBuffByBuffId
// @func : removeBuffByEnemySourceId
// @func : countBuffs
// @func : countDebuffs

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
    void Status_Atk_calc(bool isGame); // ステータス管理：攻撃力（バフ）計算
    void Status_Def_calc(bool isGame); // ステータス管理：防御力（バフ）計算
    void Status_Hp_calc(bool isGame);  // ステータス管理：HP（バフ/増加）計算
    void Status_Spd_calc(bool isGame);  // ステータス管理：速度（バフ）計算

    //バフ・デバフ管理
    void addBuff(BuffEntry buff);                               //バフ追加
    void tickBuffs(BattleContext& ctx);                         //ターン開始バフ
    void tickBuffsOwnTurn();                                    //ターン終了バフ
    void applyBuffEffect(const BuffEntry& buff);                //バフ効果適用
    void removeBuffEffect(const BuffEntry& buff);               //バフ効果解除

    //バフ・デバフの中身書き換え
    void extendBuffDuration(BuffId buffid, int duration);       //バフの持続時間延長
    
    //探す
    bool isBuffIdActive(BuffId buffid) const;                   //バフIDが有効か
    bool isBuffTypeActive(BuffType type) const;                 //バフ / デバフタイプが有効か
    bool isBuffActive() const;                                  //バフが有効か
    bool isDebuffActive() const;                                //デバフが有効か
    bool hasBuffStack(BuffId buffid) const;                     //バフのスタックがあるか
    bool hasBuffToCharacter(BuffId buffid, const Character& character) const;  //キャラにバフがあるか
    bool hasBuffToEnemy(BuffId buffid, const Enemy& enemy) const;              //敵にバフがあるか
    BuffEntry* getCharacterBuff(BuffId buffid);                           //バフ取得
    BuffEntry* getEnemyBuff(BuffId buffid, Enemy* target);        //敵のバフ検索
    bool isFrozen() const;                                      //凍結状態か
    bool isImprisoned() const;                                  //監禁状態か
    //削除
    void removeBuffByBuffId(BuffId buffid);                        //バフ削除
    void removeBuffByEnemySourceId(CharacterID id, Unit_ID enemy_id);  //敵由来のバフ削除
    //数える
    int countBuffs() const;                       //バフの数を数える
    int countDebuffs() const;                     //デバフの数を数える


};

