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
	// buff parameters

	// gained EP parameters
	float basicAttackEP = 20.0f;

	// hit count parameters
	int basicAttackHitCount = 2;

	// reduced toughness parameters
	float basicAttackReduction = 10.0f;

	// others parameters

//Skill parameters
	// buff parameters

	//character charge stack

	// gained EP parameters
	float skillEP = 30.0f;

	// hit count parameters
	int SkillHitCount_Main = 7;
	int SkillHitCount_Sub = 3;

	// reduced toughness parameters
	float skillReduction_Main = 20.0f;
	float skillReduction_Adj = 10.0f;

//Ult parameters
	// buff parameters

	// character charge stack

	// gained EP parameters
	float ultEP = 5.0f;

	// hit count parameters
	int UltHitCount = 1;

	// reduced toughness parameters
	float ultReduction = 20.0f;

//Gift parameters
	// buff parameters

	// character charge stack

	// gained EP parameters
	float followUpEP = 10.0f;

	// hit count parameters
	int TriggerFollowHitCount = 4;

	// reduced toughness parameters
	float followUpReduction = 10.0f;

	// others parameters

// additional ability parameters
	// additional1
	float additionalBaseRate = 0.50f;

	// additional2

	// additional3

	// others parameters

};

/*
HimekoTables contains all the trajectory tables related to the character Himeko's parameter.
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
