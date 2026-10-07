#include "../../../../DamageCalc.h"
#include "../../../../../../common/tables/trajectoryTables/nihility/WeltTables/WeltTables.h"

class WeltDamageCalc : public DamageCalc {
public:
	WeltDamageCalc();
	virtual ~WeltDamageCalc();
	WeltTables mTable;
	float Damage(Character& c, Enemy& e, AttackType type, 
		int HitCount, 
		bool isCrit, BattleContext& ctx) override;
private:
	float Basic_DamageCalc(Character& c, Enemy& e, 
		int HitCount,
		bool isCrit, BattleContext& ctx) override;
	float Skill_DamageCalc(Character& c, Enemy& e, 
		int HitCount,
		bool isCrit, BattleContext& ctx) override;
	float Ult_DamageCalc(Character& c, Enemy& e, 
		int HitCount,
		bool isCrit, BattleContext& ctx) override;
	float Additional_DamageCalc(Character& c, Enemy& e, 
		int HitCount,
		bool isCrit, BattleContext& ctx) override;
};
