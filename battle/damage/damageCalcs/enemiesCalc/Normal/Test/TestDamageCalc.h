#pragma once

#include "../../../../DamageCalc.h"
#include "../../../../../../common/tables/enemyStatusTables/Normal/test/TestTables.h"

class TestDamageCalc : public DamageCalc {
public:
	TestDamageCalc();
	~TestDamageCalc();

	TestTables mTable;

};
