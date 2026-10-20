#pragma once

#include "../../../CharacterTable.h"

class WeltTables : public CharacterTable {
public:
	WeltTables();
	~WeltTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Welt_BasicTrajectoryTable;
	TrajectoryTable Welt_SkillTrajectoryTable;
	TrajectoryTable Welt_SkillSpdDownTrajectoryTable;
	TrajectoryTable Welt_UltTrajectoryTable;
	TrajectoryTable Welt_UltActionPointDownTrajectoryTable;
	TrajectoryTable Welt_GiftTrajectoryTable;

private:
//Basic attack parameters
	// buff parameters

	// gained EP parameters
	const float basicAttackEP = 20.0f;

	// hit count parameters
	const int BasicAttackHitCount = 1;

	// reduced toughness parameters
	const float basicAttackReduction = 10.0f;

	// others parameters

//Skill parameters
	// buff parameters

	//character charge stack

	// gained EP parameters
	const float skillEP = 30.0f;

	// hit count parameters
	const int SkillHitCount = 4;

	// reduced toughness parameters
	const float skillReduction = 10.0f;

	// others parameters

//Ult parameters
	// buff parameters

	// character charge stack

	// gained EP parameters
	const float ultEP = 5.0f;

	// hit count parameters
	const int UltHitCount = 2;

	// reduced toughness parameters

	// others parameters

//Gift parameters
	// buff parameters

	// character charge stack

	// gained EP parameters

	// hit count parameters

	// reduced toughness parameters

	// others parameters

// additional ability parameters
	// additional1
	const float additional1EP = 30.0f;

	// additional2

	// additional3
	const float additional3EP = 5.0f;

	// others parameters
};

/*
WeltTables contains all the trajectory tables related to the character Welt's parameter.
Tables: 
					軌跡: 
					軌跡: 


通常攻撃パラメータ:
	-----バフパラメータ-----

	-----チャージスタック-----
    
	-----EP獲得量-----

	-----命中回数-----
    
	-----靭性削り量-----
    
	-----その他-----

スキルパラメータ:
	-----バフパラメータ-----

	-----チャージスタック-----
    
	-----EP獲得量-----

	-----命中回数-----
    
	-----靭性削り量-----
    
	-----その他-----

必殺技パラメータ:
	-----バフパラメータ-----

	-----チャージスタック-----
    
	-----EP獲得量-----

	-----命中回数-----
    
	-----靭性削り量-----
    
	-----その他-----

天賦パラメータ:
	-----バフパラメータ-----

	-----チャージスタック-----
    
	-----EP獲得量-----

	-----命中回数-----
    
	-----靭性削り量-----
    
	-----その他-----
  

追加能力1:
    
追加能力2:
    
追加能力3:
    
*/
