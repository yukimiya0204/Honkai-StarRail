#include "AutomatonHoundDamageCalc.h"

AutomatonHoundDamageCalc::AutomatonHoundDamageCalc() {}

AutomatonHoundDamageCalc::~AutomatonHoundDamageCalc() {}

float AutomatonHoundDamageCalc::EnemyDamage(Character* c, Enemy* e, 
    ActType type, int HitCount,
	bool isCrit, float parameter1, float parameter2, BattleContext& ctx) {
	switch(type) {
        case ActType_1: return VerticalStrike(c, e, HitCount, isCrit, ctx);
        default: return 0.0f;
	}
}

float AutomatonHoundDamageCalc::VerticalStrike(Character* c, Enemy* e, int HitCount, bool isCrit, BattleContext& ctx) {
    
    float dmg = Damage_calc(
        BaseDmg_calc(c->status.Atk, mTable.getAttackRate(), 0),
        DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
        DamageCoefficient_calc(c->status.Physical_DMG_Boost, 0.0f),
        WeakMultiplier(c->status.Weaken),
        DamageCalc_defMultiplier(c->status.Level,
        e->status.Level, c->status.RealDef, 0.0f, c->status.def_Ignore),
        //次は属性耐性係数から
        AttributeRes_calc(c->status.Physical_RES, c->status.Physical_RES_PEN),
        DMGTaken_calc(c->status.Physical_DMG_Taken, 0.0f),
        DMG_Mitigation_Multiplier(c->buffs),
        1.0f,
        &c->status
    );

    return dmg;
}
