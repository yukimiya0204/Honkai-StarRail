#pragma once
#include "../../../../Calc.h"
#include "../../../../../../common/parameters/enemyParameters/Normal/test/TestTables.h"
//@class : TestDamageCalc :
//
//@class : detail
// @@
//
//@class public

class TestDamageCalc : public Calc {
public:
	TestDamageCalc();
	~TestDamageCalc();

	TestTables mTable;

};
