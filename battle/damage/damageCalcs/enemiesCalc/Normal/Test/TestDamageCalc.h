#pragma once

#include "../../../../DamageCalc.h"
#include "../../../../../../common/parameters/enemyParameters/Normal/test/TestTables.h"

class TestDamageCalc : public DamageCalc {
public:
	TestDamageCalc();
	~TestDamageCalc();

	TestTables mTable;

};
