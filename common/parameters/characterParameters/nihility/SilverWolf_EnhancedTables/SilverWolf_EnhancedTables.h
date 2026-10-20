#pragma once

#include "../../../CharacterTable.h"

class SilverWolf_EnhancedTables : public CharacterTable {
public:
	SilverWolf_EnhancedTables();
	~SilverWolf_EnhancedTables();
	void Inititalize(Status* status) override;

	TrajectoryTable SilverWolf_Enhanced_BasicTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_SkillTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_SkillBaseRateTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_SkillAllElementResDownTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_UltTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_UltBaseRateTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_UltDefDownTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_GiftAtkDownTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_GiftDefDownTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_GiftSpdDownTrajectoryTable;
	TrajectoryTable SilverWolf_Enhanced_GiftBaseRateTrajectoryTable;

private:
//Basic attack parameters
	// buff parameters

	// gained EP parameters
	const float basicAttackEP = 20.0f;

	// hit count parameters
	const int BasicAttackHitCount = 3;

	// reduced toughness parameters
	const float basicAttackReduction = 10.0f;

	// others parameters

//Skill parameters
	// buff parameters

	//character charge stack

	// gained EP parameters
	const float skillEP = 30.0f;

	// hit count parameters

	// reduced toughness parameters
	const float skillReduction = 20.0f;

	// others parameters

//Ult parameters
	// buff parameters

	// character charge stack

	// gained EP parameters
	const float ultEP = 5.0f;

	// hit count parameters

	// reduced toughness parameters
	const float ultReduction = 20.0f;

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

	// additional2
	const float additional2BattleStartEP = 5.0f;
	const float additional2TurnStartEP = 20.0f;

	// additional3

	// others parameters
};

/*
SilverWolf_EnhancedTables contains all the trajectory tables related to the character SilverWolf_Enhanced's parameter.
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
