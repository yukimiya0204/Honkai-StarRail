#pragma once

#include "../../LightCone.h"

class SomethingIrreplaceable : public LightCone {
public:
    SomethingIrreplaceable(int rank);
   

    // スキル・奥義使用時にATKブーストを付与
    void onEquip(Character* character)    override;
    //void onBasicAttack(Character* character, std::vector<Enemy*>& enemies) override;
    //void onBasicAttackEnd(Character* character, std::vector<Enemy*>& enemies) override;
    //void onSkill(Character* character, std::vector<Enemy*>& enemies)    override;
    //void onSkillEnd(Character* character, std::vector<Enemy*>& enemies)    override;
    //void onUltimate(Character* character, std::vector<Enemy*>& enemies)    override;
    //void onUltimateEnd(Character* character, std::vector<Enemy*>& enemies)    override;
    void onTurnStart(Character* character, std::vector<Enemy*>& enemies)    override;
    //void onTurnEnd(Character* character, std::vector<Enemy*>& enemies)    override;
    void onKill(Character* character, std::vector<Enemy*>& enemies) override;
    void onHit(Character* character, std::vector<Enemy*>& enemies) override;

private:
    float getAttackBoost() const; //重層数に応じた攻撃力ブースト値
    float getHpBoost() const;   // 重層数に応じたHP回復量
    float getDmgBoost() const; //重層数に応じた与ダメブースト値

    float AttackBoost;
    float DmgBoost;
    float HpHeal;

    bool buffOn;

    int New_CurrentHp;
};
