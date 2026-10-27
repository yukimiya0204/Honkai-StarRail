#pragma once

#include "../../../CharacterTable.h"

class GepardTables : public CharacterTable {
public:
	GepardTables();
	~GepardTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Gepard_BasicTrajectoryTable;
	TrajectoryTable Gepard_SkillTrajectoryTable;
	TrajectoryTable Gepard_SkillAdditionalDamageTrajectoryTable;
	TrajectoryTable Gepard_UltDefenseTrajectoryTable;
	TrajectoryTable Gepard_UltDefenseValueTrajectoryTable;
	TrajectoryTable Gepard_GiftTrajectoryTable;

	// Basic attack parameters
	inline float getBasicAttackEP() { return basicAttackEP; }
	inline int getBasicAttackHitCount() { return basicAttackHitCount; }
	inline float getBasicAttackReduction() { return basicAttackReduction; }

	// Skill parameters
	inline float getSkillEP() { return skillEP; }
	inline int getSkillHitCount() { return skillHitCount; }
	inline float getSkillReduction() { return skillReduction; }

	// Ult parameters
	inline float getUltEP() { return ultEP; }

private:
//Basic attack parameters
	// buff parameters

	// gained EP parameters
	const float basicAttackEP = 20.0f;

	// hit count parameters
	const int basicAttackHitCount = 2;

	// reduced toughness parameters
	const float basicAttackReduction = 20.0f;

	// others parameters

//Skill parameters
	// buff parameters
	const int skillDebuffDuration = 1;
	//character charge stack

	// gained EP parameters
	const float skillEP = 30.0f;

	// hit count parameters
	const int skillHitCount = 3;

	// reduced toughness parameters
	const float skillReduction = 30.0f;

	// others parameters
	const float skillBaseHitRate = 0.65f;
//Ult parameters
	// buff parameters
	const int ultShieldDuration = 3;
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
GepardTables contains all the trajectory tables related to the character Gepard's parameter.
Tables: 
					軌跡: 
					軌跡: 


通常攻撃パラメータ:
	-----バフパラメータ-----

	-----チャージスタック-----
    
	-----EP獲得量-----
	float basicAttackEP                         通常攻撃 獲得EP

	-----命中回数-----
	int basicAttackHitCount                     通常攻撃 命中回数
    
	-----靭性削り量-----
	float basicAttackReduction                  通常攻撃 靭性削り
    
	-----その他-----

スキルパラメータ:
	-----バフパラメータ-----

	-----チャージスタック-----
    
	-----EP獲得量-----
	float skillEP                               スキル 獲得EP

	-----命中回数-----
	int skillHitCount                           スキル 命中回数
    
	-----靭性削り量-----
	float skillReduction                        スキル 靭性削り
    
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
