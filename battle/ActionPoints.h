#pragma once

#include <vector>
#include "..\character\Character.h"
#include "..\enemy\Enemy.h"



// ===== 行動ユニット（キャラか敵かを統一して扱う）=====
typedef struct {
    float     ActionPoints;
    float     actionValue;
    bool    isCharacter; // true=キャラ / false=敵
    void*   unit;        // Character* or Enemy* を void* で持つ
} TurnUnit;

//@class : ActionPoints : 行動ポイントの管理を行うクラス
//
//@class : detail
// @@ ActionPoints : 下限0から上限10000の値, 自身の速度が足される, 10000になったら行動可能・ActionPointsリセットする
// @@ ActionValue : ActionPointsに基づいて計算される。ユーザーが分かるように表示される値, 0は行動可能, 大きいほど行動までの残り時間が長い
//
//@class public
// @func : Add_Character : キャラクターを行動ユニットに追加
// @func : Add_Enemy : 敵を行動ユニットに追加
// @func : ActionPoints_plus : 全ユニットの行動ポイントを加算
// @func : ActionPoints_plus_percent : 指定ユニットの行動ポイントを指定割合で加算
// @func : ActionPoints_minus_percent : 指定ユニットの行動ポイントを指定割合で減算
// @func : ActionPoints_sort : 行動ポイントに基づいてユニットをソート
// @func : ActionValue_calc : 行動値を計算
// @func : ActionPoints_again : キャラクターの行動ポイントを再計算
// @func : ActionPoints_additionalTurn : キャラクターの追加ターンを計算
// @func : getSearchUnit : 指定ユニットを検索して取得
// @func : static_cast
// @func : getNext : 次の行動ユニットを取得
// @func : getUnit : 全ユニットを取得
// @func : ActionPoint_reset : 指定したユニットの行動ポイントをリセット
// @func : removeUnit : 指定したユニットを行動ユニットから削除
// @func : ActionPoint_reset_byCharacter : 指定したキャラクターの行動ポイントをリセット
// @func : ActionValue_Clamp : 行動値を上限下限で制限


class ActionPoints{
public:
    ActionPoints();

    void Add_Character(Character* c);
    void Add_Enemy(Enemy* e);

    void ActionPoints_plus();

    void ActionPoints_plus_percent(TurnUnit* target, float percent);
    void ActionPoints_minus_percent(TurnUnit* target, float percent);

    void ActionPoints_sort();

    void ActionValue_calc();

    void ActionPoints_again(Character* c);
    int ActionPoints_additionalTurn(Character* c, const std::vector<Character*>& party);

    template<typename T>
    TurnUnit* getSearchUnit(T* target){
        for(auto& unit : units)
        {
            if(unit.unit == static_cast<void*>(target))
            {
                return &unit;
            }
        }
        return nullptr;
    }
    TurnUnit* getNext();
    std::vector<TurnUnit>& getUnit();

    void ActionPoint_reset(TurnUnit* unit);   

    void removeUnit(void* targetUnit);
    
    void ActionPoint_reset_byCharacter(Character* c);
    std::vector<TurnUnit>units;

   
private:
    bool isTurn;
    void ActionValue_Clamp(float* u);


};
