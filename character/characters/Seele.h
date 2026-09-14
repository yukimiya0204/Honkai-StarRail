#pragma once


#include <vector>
#include <string>
#include "../Character.h"
#include "../../enemy/Enemy.h"


class Seele : public Character{
public:
    Seele();
    ~Seele() override;

    void useBasicAttack(Enemy& target, BattleContext& ctx, int select)                          override;
    void useSkill(Enemy& target, BattleContext& ctx, int select)                                override; 
    void useSkillToCharacter(Character& target, BattleContext& ctx, int select)                 override;
    void useSkillByAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)         ;
    void useSkillByAttackZero(Enemy& target, BattleContext& ctx, int select)                    ;
    void useSkillByAttackMin(Enemy& target, BattleContext& ctx, int select)                     ;
    void useUltimate(Enemy& target, BattleContext& ctx, int select)                             override;
    void useUltimateToCharacter(Character& target, BattleContext& ctx, int select)              override;
    void onBattleStart(BattleContext& ctx)                                                      override;
    void onAlive(BattleContext& ctx)                                                            override;
    void onDead(BattleContext& ctx)                                                             override;
    void onTurnStart(BattleContext& ctx)                                                        override;
    void onMyTurnStart(BattleContext& ctx)                                                      override;
    void onMyTurnEnd(BattleContext& ctx)                                                        override;
    void onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)                override;
    void onTakeDamaged(Enemy& target, BattleContext& ctx, int select)                           override;
    void takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element) override;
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
    void triggerFollowUp(Enemy& target, std::vector<Enemy*>& enemies, int select);
};