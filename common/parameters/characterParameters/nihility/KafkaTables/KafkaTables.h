#pragma once

#include "../../../CharacterTable.h"

class KafkaTables : public CharacterTable {
public:
	KafkaTables();
	~KafkaTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Kafka_BasicTrajectoryTable;
	TrajectoryTable Kafka_SkillTrajectoryTable;
	TrajectoryTable Kafka_SkillAdjacentTrajectoryTable;
	TrajectoryTable Kafka_SkillDoTTrajectoryTable;
	TrajectoryTable Kafka_SkillDoTAdjacentTrajectoryTable;
	TrajectoryTable Kafka_UltTrajectoryTable;
	TrajectoryTable Kafka_UltDoTQuickDebuffTrajectoryTable;
	TrajectoryTable Kafka_UltDoTDebuffTrajectoryTable;
	TrajectoryTable Kafka_GiftTrajectoryTable;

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

	//character charge stack

	// gained EP parameters
	const float skillEP = 30.0f;

	// hit count parameters
	const int SkillHitCount = 3;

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
	const int GiftMaxHitCount = 2;

	// gained EP parameters
	const float followUpEP = 10.0f;

	// hit count parameters
	const int FollowUpHitCount = 6;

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
KafkaTables contains all the trajectory tables related to the character Kafka's parameter.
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
