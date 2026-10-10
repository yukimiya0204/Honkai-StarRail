#include "../../../../DamageCalc.h"
#include "../../../../../../common/tables/trajectoryTables/harmony/BronyaTables/BronyaTables.h"

class BronyaDamageCalc : public DamageCalc {
public:
	BronyaDamageCalc();
	virtual ~BronyaDamageCalc();
	BronyaTables mTable;
	float Damage(Character* c, Enemy* e, AttackType type,
		int HitCount, 
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
private:
	float Basic_DamageCalc(Character* c, Enemy* e,
		int HitCount,
		bool isCrit, float parameter1, float parameter2, BattleContext& ctx) override;
};
