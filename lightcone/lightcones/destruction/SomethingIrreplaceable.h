#pragma once

#include "..\..\LightCone.h"

class SomethingIrreplaceable : public LightCone {
public:
    SomethingIrreplaceable(int rank);
   

    void onEquip(BattleContext& ctx)    override;
    void onTurnStart(BattleContext& ctx) override;
    void onKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onHit(BattleContext& ctx, Enemy* enemy) override;

private:
    float getAttackBoost() const; //重層数に応じた攻撃力ブースト値
    float getHpBoost() const;   // 重層数に応じたHP回復量
    float getDmgBoost() const; //重層数に応じた与ダメブースト値

    void applyAttackBoostBuff(BattleContext& ctx);

    float AttackBoost;
    float DmgBoost;
    float HpHeal;

    bool buffOn;

    int New_CurrentHp;
};
