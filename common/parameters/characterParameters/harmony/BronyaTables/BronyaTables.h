#pragma once

#include "../../../CharacterTable.h"

class BronyaTables : public CharacterTable {
public:
	BronyaTables();
	~BronyaTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Bronya_BasicTrajectoryTable;
	TrajectoryTable Bronya_SkillTrajectoryTable;
	TrajectoryTable Bronya_UltAtttackBoostTrajectoryTable;
	TrajectoryTable Bronya_UltCritDmgTrajectoryTable;
	TrajectoryTable Bronya_UltConstantCritDmgTrajectoryTable;
	TrajectoryTable Bronya_GiftTrajectoryTable;

	// Basic attack parameters
	inline float getBasicAttackEP() { return basicAttackEP; }
	inline int getBasicAttackHitCount() { return BasicAttackHitCount; }
	inline float getBasicAttackReduction() { return basicAttackReduction; }

	// Skill parameters
	inline float getSkillEP() { return skillEP; }

	// Ult parameters
	inline float getUltEP() { return ultEP; }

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
	const int skillBuffDuration = 1;
	//character charge stack

	// gained EP parameters
	const float skillEP = 30.0f;

	// hit count parameters

	// reduced toughness parameters

	// others parameters

//Ult parameters
	// buff parameters
	const int ultAttackBoostBuffDuration = 2;
	const int ultCritDamageBuffDuration = 2;
	// character charge stack

	// gained EP parameters
	const float ultEP = 5.0f;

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

	// additional2

	// additional3

	// others parameters
};

/*
BronyaTables contains all the trajectory tables related to the character Bronya's parameter.
Tables: 
	Bronya_BasicTrajectoryTable						軌跡:
	Bronya_SkillTrajectoryTable
	Bronya_UltAtttackBoostTrajectoryTable
	Bronya_UltCritDmgTrajectoryTable
	Bronya_UltConstantCritDmgTrajectoryTable
	Bronya_GiftTrajectoryTable


通常攻撃パラメータ:
	-----バフパラメータ-----

	-----チャージスタック-----
    
	-----EP獲得量-----
	float basicAttackEP                         通常攻撃 獲得EP

	-----命中回数-----
	int BasicAttackHitCount                     通常攻撃 命中回数
    
	-----靭性削り量-----
	float basicAttackReduction                  通常攻撃 靭性削り
    
	-----その他-----

スキルパラメータ:
	-----バフパラメータ-----

	-----チャージスタック-----
    
	-----EP獲得量-----
	float skillEP                               スキル 獲得EP

	-----命中回数-----
    
	-----靭性削り量-----
    
	-----その他-----

必殺技パラメータ:
	-----バフパラメータ-----

	-----チャージスタック-----
    
	-----EP獲得量-----
	float ultEP                                 必殺技 獲得EP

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
