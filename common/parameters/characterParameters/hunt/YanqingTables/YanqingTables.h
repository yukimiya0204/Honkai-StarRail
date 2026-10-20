#pragma once

#include "../../../CharacterTable.h"

class YanqingTables : public CharacterTable {
public:
	YanqingTables();
	~YanqingTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Yanqing_BasicTrajectoryTable;
	TrajectoryTable Yanqing_SkillTrajectoryTable;
	TrajectoryTable Yanqing_UltTrajectoryTable;
	TrajectoryTable Yanqing_UltCritDmgTrajctoryTable;
	TrajectoryTable Yanqing_GiftCritRateTrajectoryTable;
	TrajectoryTable Yanqing_GiftCritDmgTrajectoryTable;
	TrajectoryTable Yanqing_GiftFixedRateTrajectoryTable;
	TrajectoryTable Yanqing_GiftFollowUpTrajectoryTable;
	TrajectoryTable Yanqing_GiftAdditionalTrajectoryTable;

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
	const int SkillHitCount = 4;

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
	const float ultReduction = 30.0f;

	// others parameters

//Gift parameters
	// buff parameters

	// character charge stack

	// gained EP parameters

	// hit count parameters
	const int FollowUpHitCount = 2;

	// reduced toughness parameters
	const float followUpReduction = 10.0f;

	// others parameters

// additional ability parameters
	// additional1

	// additional2

	// additional3

	// others parameters
};

/*
YanqingTables contains all the trajectory tables related to the character Yanqing's parameter.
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
