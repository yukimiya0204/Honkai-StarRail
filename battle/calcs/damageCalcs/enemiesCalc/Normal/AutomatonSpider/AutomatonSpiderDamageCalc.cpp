#include "AutomatonSpiderDamageCalc.h"
#include "..\..\..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\..\..\character\Character.h"

AutomatonSpiderDamageCalc::AutomatonSpiderDamageCalc() {}

AutomatonSpiderDamageCalc::~AutomatonSpiderDamageCalc() {}

float AutomatonSpiderDamageCalc::EnemyDamage(Character* c, Enemy* e, 
    ActType type, int HitCount,
    bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {
    switch(type) {
        case ActType_1: return SelfExplodingModule(c, e, HitCount, isCrit, ctx);
        case ActType_2: return Ram(c, e, HitCount, isCrit, ctx);
        case ActType_3: return ChainsOfDestruction_Left(c, e, HitCount, isCrit, ctx);
        case ActType_4: return ChainsOfDestruction_Right(c, e, HitCount, isCrit, ctx);
        default: return 0.0f;
    }
}

float AutomatonSpiderDamageCalc::SelfExplodingModule(Character* c, Enemy* e, 
    int HitCount, 
    bool isCrit, BattleContext& ctx) {
        float dmg = Damage_calc(
        BaseDmg_calc(e->status.Atk, mTable.getExplosionRate(), 0),
        DamageCalc_critMultiplier(false, e->status.CritDmg),
        DamageCoefficient_calc(e->status.Fire_DMG_Boost, 0.0f),
        WeakMultiplier(e->status.Weaken),
        DamageCalc_defMultiplier(c->status.Level,
        e->status.Level, c->status.RealDef, 0.0f, e->status.def_Ignore),
        //次は属性耐性係数から
        AttributeRes_calc(c->status.Fire_RES, e->status.Fire_RES_PEN),
        DMGTaken_calc(e->status.Fire_DMG_Taken, 0.0f),
        DMG_Mitigation_Multiplier(c->buffs),
        1.0f,
        &c->status
        );
    return dmg;
}

float AutomatonSpiderDamageCalc::Ram(Character* c, Enemy* e, 
    int HitCount, 
    bool isCrit, BattleContext& ctx) {
         float dmg = Damage_calc(
        BaseDmg_calc(e->status.Atk, mTable.getAttackRate(), 0),
        DamageCalc_critMultiplier(false, e->status.CritDmg),
        DamageCoefficient_calc(e->status.Physical_DMG_Boost, 0.0f),
        WeakMultiplier(e->status.Weaken),
        DamageCalc_defMultiplier(c->status.Level,
        e->status.Level, c->status.RealDef, 0.0f, e->status.def_Ignore),
        //次は属性耐性係数から
        AttributeRes_calc(c->status.Physical_RES, e->status.Physical_RES_PEN),
        DMGTaken_calc(e->status.Physical_DMG_Taken, 0.0f),
        DMG_Mitigation_Multiplier(c->buffs),
        1.0f,
        &c->status
    );
    return dmg;
}

float AutomatonSpiderDamageCalc::ChainsOfDestruction_Left(Character* c, Enemy* e, 
    int HitCount, 
    bool isCrit, BattleContext& ctx) {

    Enemy* leftEnemy = ctx.getLeftEnemyByIndex(ctx.getEnemyIndex(e));
    if(leftEnemy == nullptr) return 0.0f;
    float dmg = Damage_calc(
                BaseDmg_calc(e->status.MaxHp, mTable.getExplosionRate(), 0),
                DamageCalc_critMultiplier(false, e->status.CritDmg),
                DamageCoefficient_calc(e->status.Fire_DMG_Boost, 0.0f),
                WeakMultiplier(e->status.Weaken),
                DamageCalc_defMultiplier(leftEnemy->status.Level,
                e->status.Level, leftEnemy->status.RealDef, 0.0f, e->status.def_Ignore),
                //次は属性耐性係数から
                AttributeRes_calc(leftEnemy->status.Fire_RES, e->status.Fire_RES_PEN),
                DMGTaken_calc(e->status.Fire_DMG_Taken, 0.0f),
                DMG_Mitigation_Multiplier(leftEnemy->buffs),
                BreakMulti_calc(leftEnemy->status.Toughness),
                &leftEnemy->status
                );
    return dmg;
}

float AutomatonSpiderDamageCalc::ChainsOfDestruction_Right(Character* c, Enemy* e, 
    int HitCount, 
    bool isCrit, BattleContext& ctx) {
    Enemy* rightEnemy = ctx.getRightEnemyByIndex(ctx.getEnemyIndex(e));
    if(rightEnemy == nullptr) return 0.0f;  
    float dmg = Damage_calc(
                BaseDmg_calc(e->status.MaxHp, mTable.getExplosionRate(), 0),
                DamageCalc_critMultiplier(false, e->status.CritDmg),
                DamageCoefficient_calc(e->status.Fire_DMG_Boost, 0.0f),
                WeakMultiplier(e->status.Weaken),
                DamageCalc_defMultiplier(rightEnemy->status.Level,
                e->status.Level, rightEnemy->status.RealDef, 0.0f, e->status.def_Ignore),
                //次は属性耐性係数から
                AttributeRes_calc(rightEnemy->status.Fire_RES, e->status.Fire_RES_PEN),
                DMGTaken_calc(e->status.Fire_DMG_Taken, 0.0f),
                DMG_Mitigation_Multiplier(rightEnemy->buffs),
                BreakMulti_calc(rightEnemy->status.Toughness),
                &rightEnemy->status
                );
    return dmg;
}