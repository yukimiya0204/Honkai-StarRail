#pragma once

#include <vector>
#include "..\character\Character.h"
#include "..\enemy\Enemy.h"



// @class : ActionPoints : 行動値計算クラス

// @detail 
// @@ 速度を足し続ける関数　現在のアクションポイントを求める。
// @@ アクションポイントが10000を超えたときにフラグを立てる。
// @@


// ===== 行動ユニット（キャラか敵かを統一して扱う）=====
typedef struct {
    float     ActionPoints;
    float     actionValue;
    bool    isCharacter; // true=キャラ / false=敵
    void*   unit;        // Character* or Enemy* を void* で持つ
} TurnUnit;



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
    
    void ActionValue_check(); 

};
