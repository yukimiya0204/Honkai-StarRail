#include <algorithm>

#include "ActionPoints.h"



ActionPoints::ActionPoints()

//:isTurn(false)
{
    
}

    
void ActionPoints::Add_Character(Character* c){
    TurnUnit u;
    u.ActionPoints = 0;
    u.ActionValue = 0;
    u.isCharacter = true;
    printf("Add_Character id : %d\n", c->id);
    u.unit = (void*)c;
    units.push_back(u);
}

void ActionPoints::Add_Enemy(Enemy* e){
    TurnUnit u;
    u.ActionPoints = 0;
    u.ActionValue = 0;
    u.isCharacter = false;
    u.unit = (void*)e;
    units.push_back(u);
}



//アクションポイントに速度を足し続ける
void ActionPoints::ActionPoints_plus(){
    for(auto& u : units){
        if(u.isCharacter){
            Character* c = (Character*)u.unit;
            u.ActionPoints += c->status.Spd;
            //printf("[Character]%f\n", u.ActionPoints);
        }else{
            Enemy* e = (Enemy*)u.unit;
            u.ActionPoints += e->status.Spd;
            //printf("[Enemy]%f\n", u.ActionPoints);
        }
    }
}

void ActionPoints::ActionPoints_plus_percent(TurnUnit* target, float percent)
{
    target->ActionPoints += BASE_AV * percent;
}

void ActionPoints::ActionPoints_minus_percent(TurnUnit* target, float percent)
{
    target->ActionPoints -= BASE_AV * percent;
}

//unitそれぞれの行動地ActionValueは求める。
//このあとはunitの順番を整列する。行動値が小さい順に配列の前に持っていく。
void ActionPoints::ActionValue_calc(){
    for(auto& u : units){
        if(u.isCharacter){
            Character* c = (Character*)u.unit;
            u.ActionValue = (BASE_AV - u.ActionPoints) / (float)c->status.Spd;
            ActionValue_Clamp(&u.ActionValue);
        }else{
            Enemy* e = (Enemy*)u.unit;
            u.ActionValue = (BASE_AV - u.ActionPoints) / (float)e->status.Spd;
            ActionValue_Clamp(&u.ActionValue);
        }
    }
}

void ActionPoints::ActionPoints_again(Character* c){
    for(auto& u : units){
        if(u.isCharacter && u.unit == (void*)c){
            u.ActionPoints = BASE_AV;
            return;
        }
    }
}

int ActionPoints::ActionPoints_additionalTurn(Character* c, const std::vector<Character*>& party){
    int targetIndex = -1;

    // 1. 渡された Character* がパーティの何番目かを探す
    for (int i = 0; i < (int)party.size(); i++) {
        if (party[i] == c) {
            targetIndex = i;
            break;
        }
    }

    if (targetIndex == -1) {
        return -1; // 見つからなかった場合のエラーハンドリング
    }

    // 2. APの回復（リセット）処理は一切行わない
    // （現在の ap.current や共有スキルポイントの状態をそのまま維持する）

    // 3. 必要に応じた追加ターンのフラグ更新など
    c->isAdditionalTurn = true;

    // 4. 次にアクティブにすべきキャラクターのインデックスを返す
    return targetIndex;
}

void ActionPoints::ActionValue_Clamp(float* ActionValue){
    //*ActionValue = std::ceil(*ActionValue)  ceil関数 <cmath>をインクルードする必要があるよ
    float a = *ActionValue;
    if(a-(int)a != 0){
        *ActionValue = (int)a + 1.0f;        
    }
}   

//行動値が小さい順にソートする


void ActionPoints::ActionPoints_sort(){
    std::sort(units.begin(), units.end(), 
        [](const TurnUnit& a, const TurnUnit& b){
            return a.ActionValue < b.ActionValue;
        }
    );
   
}

//行動値が０以下のやつがいたら行動フラグを立てる関数　
//＊使わなくなったのでコメントアウト
/*
void ActionPoints::ActionValue_check(){
    if(units[0].ActionValue <= 0 && isTurn == false)
        isTurn = true;
}
        */

TurnUnit* ActionPoints::getNext(){
    if(units.empty()) return nullptr;
    ActionPoints_sort();//ソートする
    for(int i = 0; i < (int)units.size(); i++){
        if(units[i].ActionPoints < 0){
            units[i].ActionPoints = 0;//クランプ
        }
    }
    if(units[0].ActionValue <= 0){
         return &units[0];
    }
    return nullptr;
}

template<typename T>
TurnUnit* ActionPoints::getSearchUnit(T* target){
    for(auto& u : units)
    {
        if(u.unit == (void*)target)
        {
            return &u;
        }
    }
    return nullptr;
}

std::vector<TurnUnit>& ActionPoints::getUnit(){
    return units;
}

void ActionPoints::ActionPoint_reset(TurnUnit* unit){
    if(unit == nullptr) return;
    unit->ActionPoints = 0;
}

void ActionPoints::removeUnit(void* targetUnit){
    for(auto it = units.begin(); it != units.end(); ++it){
        if(it->unit == targetUnit){
            units.erase(it);
            return;
        }
    }
}

// ActionPoints.cpp
void ActionPoints::ActionPoint_reset_byCharacter(Character* c){
    for(auto& u : units){
        if(u.isCharacter && u.unit == (void*)c){
            u.ActionPoints = 0;
            return;
        }
    }
}




/*Add
Add
plus
calc
getnext
reset

*/


