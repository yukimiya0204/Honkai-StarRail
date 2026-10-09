#pragma once

#include "../../../CharacterTable.h"

class TestTables : public CharacterTable {
public:
	TestTables() = default;
	~TestTables() = default;
    void Inititalize(Status*) override {}
};
