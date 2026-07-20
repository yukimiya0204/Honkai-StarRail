#pragma once


#include <vector>
#include <string>
#include "../Character.h"
#include "../../enemy/Enemy.h"


class Seele : public Character{
public:
    Seele();
    ~Seele() override;

    void useBasicAttack(Enemy& target, std::vector<Enemy*>& enemies, std::vector<Character*>& party, int select)  override;
    void useSkill(Enemy& target, std::vector<Enemy*>& enemies, std::vector<Character*>& party, int select)        override;
    void useSkillByAttack(std::vector<Enemy*>& target, std::vector<Enemy*>& enemies, std::vector<Character*>& party, int select) ; 
    void useSkillByAttackZero(Enemy& target, std::vector<Enemy*>& enemies, std::vector<Character*>& party, int select);
    void useSkillByAttackMin(Enemy& target, std::vector<Enemy*>& enemies, std::vector<Character*>& party, int select);
    void useUltimate(Enemy& target, std::vector<Enemy*>& enemies, std::vector<Character*>& party, int select)     override;
    void onTurnStart(Enemy& target, std::vector<Enemy*>& enemies,  std::vector<Character*>& party, int select) override;
    void onTurnEnd(std::vector<Enemy*>& targets, std::vector<Enemy*>& enemies, std::vector<Character*>& party, int select) override;

    void takeDamage(int dmg, Element element) override;

private:
    //ゼーレ固有のステート
  
    
    bool    canFollowUp;         //追撃可能フラグ
    bool    additionalTurnFlag;   //追加攻撃中フラグ
    bool    zouhuku;             //増幅状態フラグ
    bool    previouszouhuku;     //ひとつ前の増幅状態フラグ 増幅フラグをコピーさせ、覚えさせる

    float BasicTrajectoryTable() const;
    float SkillTrajectoryTable()const;
    float UltTrajectoryTable() const;
    float GiftTrajectoryTable() const;
    void isGiftTrajectory() ; //増幅状態かどうか

    void addSpeedBoostBySkill() ;//25%速度ブーストを発動
    void additionalTurn(); //追加ターン


    void WhenKillEnemyBuff();//昇格２
    void isZouhukuBuff();//昇格４
    void SpeedUpByBasicAttack();//昇格６
   

   

    int BasicTrajectory;
    int SkillTrajectory;
    int UltTrajectory;
    int GiftTrajectory;
    bool SecretTrajectory;

    int BasicAttackHitCount;
    int SkillkHitCount;
    int UltHitCount;


    bool AdditionalAbility1_isOn;
    bool AdditionalAbility2_isOn;
    bool AdditionalAbility3_isOn;
    void triggerFollowUp(Enemy& target, std::vector<Enemy*>& enemies, int select) ;
};