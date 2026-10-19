#pragma once

#include "../../../CharacterTable.h"

class HimekoTables : public CharacterTable {
public:
	HimekoTables();
	~HimekoTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Himeko_BasicTrajectoryTable;
	TrajectoryTable Himeko_SkillSingleTrajectoryTable;
	TrajectoryTable Himeko_SkillAdjacentTrajectoryTable;
	TrajectoryTable Himeko_UltTrajectoryTable;
	TrajectoryTable Himeko_GiftTrajectoryTable;


private: 
//Basic attack parameters
	//gained EP parameters
	float basicAttackEP = 20.0f;
	//reduced toughness parameters
	float basicAttackReduction = 10.0f;
	//hit count parameters
	int basicAttackHitCount = 2;
	//others parameters

//Skill parameters
	//gained EP parameters
	float skillEP = 30.0f;
	//reduced toughness parameters
	float skillReduction_Main = 20.0f;
	float skillReduction_Adj = 10.0f;
	//hit count parameters
	int skillHitCount_Main = 7;
	int skillHitCount_Adj = 3;

//Ult parameters
	//gained EP parameters
	float ultEP = 5.0f;
	//reduced toughness parameters
	float ultReduction = 20.0f;

//Gift parameters

//Additional ability parameters

//Additional1 parameters
	float additionalBaseRate = 0.50f;s
//Additional2 parameters


//Additional3 parameters

};
