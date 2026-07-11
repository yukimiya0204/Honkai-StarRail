#pragma once

#include "../../enemy/Enemy.h"
#include "../Character.h"

class Seele : public Character{
public:
    Seele();
    ~Seele() override;

  //基底クラスの純粋仮想関数を実装
    void useBasicAttack(Enemy& target, std::vector<Enemy*>& enemies, int select)  override;
    void useSkill(Enemy& target, std::vector<Enemy*>& enemies, int select)        override;
    void useUltimate(std::vector<Enemy*>& enemies)     override;

private:
    //ゼーレ固有のステート
    int     trailblazingCharges; 
    bool    canFollowUp;         //追撃可能フラグ
    
    void triggerFollowUp(Enemy& target, std::vector<Enemy*>& enemies, int select) ;
};