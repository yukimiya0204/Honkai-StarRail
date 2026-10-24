#pragma once

#include "../../../CharacterTable.h"

class TingyunTables : public CharacterTable {
public:
	TingyunTables();
	~TingyunTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Tingyun_BasicTrajectoryTable;
	TrajectoryTable Tingyun_SkillAttackTrajectoryTable;
	TrajectoryTable Tingyun_SkillAttackLimitTrajectoryTable;
	TrajectoryTable Tingyun_SkillAdditionalTrajectoryTable;
	TrajectoryTable Tingyun_UltTrajectoryTable;
	TrajectoryTable Tingyun_GiftTrajectoryTable;

private:
//Basic attack parameters
	// buff parameters

	// gained EP parameters
	const float basicAttackEP = 20.0f;

	// hit count parameters
	const int BasicAttackHitCount = 2;

	// reduced toughness parameters
	const float basicAttackReduction = 10.0f;

	// others parameters

//Skill parameters
	// buff parameters
	const int skillAttackBuffDuration = 3;
	//character charge stack

	// gained EP parameters
	const float skillEP = 30.0f;

	// hit count parameters

	// reduced toughness parameters

	// others parameters

//Ult parameters
	// buff parameters
	const int ultDmgBoostBuffDuration = 2;
	// character charge stack

	// gained EP parameters
	const float ultEP = 5.0f;
	const float ultTargetEP = 50.0f;

	// hit count parameters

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
	const int additional1BuffDuration = 1;
	const float additional1BuffValue = 20.0f;
	// additional2
	const float additional2BuffValue = 0.40f;
	// additional3
	const float additional3EP = 5.0f;

	// others parameters
};

/*
TingyunTables contains all the trajectory tables related to the character Tingyun's parameter.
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
