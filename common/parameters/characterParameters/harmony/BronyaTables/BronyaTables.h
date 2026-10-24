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
	inline float getBasicAttackReduction() { return basicAttackReduction; }

	// Skill parameters
	inline int getSkillBuffDuration() { return skillBuffDuration; }
	inline float getSkillEP() { return skillEP; }

	// Ult parameters
	inline int getUltAttackBoostBuffDuration() { return ultAttackBoostBuffDuration; }
	inline int getUltCritDamageBuffDuration() { return ultCritDamageBuffDuration; }
	inline float getUltEP() { return ultEP; }

	// Additional ability parameters
	// Additional ability 1
	inline float getAdditional1Value() { return additional1Value; }
	// Additional ability 2
	inline float getAdditional2BuffValue() { return additional2BuffValue; }
	inline int getAdditional2BuffDuration() { return additional2BuffDuration; }
	// Additional ability 3
	inline float getAdditional3Value() { return additional3Value; }

private:
//Basic attack parameters
	// buff parameters

	// gained EP parameters
	const float basicAttackEP = 20.0f;

	// hit count parameters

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
	const float additional1Value = 1.0f;
	// additional2
	const float additional2BuffValue = 0.20f;
	const int additional2BuffDuration = 2;
	// additional3
	const float additional3Value = 0.10f;
	// others parameters
};

/*
BronyaTables contains all the trajectory tables related to the character Bronya's parameter.
Tables: 
	Bronya_BasicTrajectoryTable						軌跡: 通常攻撃 攻撃力参照％
	Bronya_SkillTrajectoryTable						軌跡: スキルバフ 与ダメージ増加率
	Bronya_UltAtttackBoostTrajectoryTable			軌跡: 必殺技バフ 攻撃力増加率
	Bronya_UltCritDmgTrajectoryTable				軌跡: 必殺技バフ 会心ダメージ増加率
	Bronya_UltConstantCritDmgTrajectoryTable		軌跡: 必殺技バフ 固定会心ダメージ増加率
	Bronya_GiftTrajectoryTable						軌跡: 天賦バフ 自身の行動準増加率


通常攻撃パラメータ:
	-----バフパラメータ-----

	-----チャージスタック-----
    
	-----EP獲得量-----
	float basicAttackEP                         通常攻撃 獲得EP

	-----命中回数-----
    
	-----靭性削り量-----
	float basicAttackReduction                  通常攻撃 靭性削り
    
	-----その他-----

スキルパラメータ:
	-----バフパラメータ-----
	int skillBuffDuration                       スキル バフ 与ダメージ上昇継続ターン

	-----チャージスタック-----
    
	-----EP獲得量-----
	float skillEP                               スキル 獲得EP

	-----命中回数-----
    
	-----靭性削り量-----
    
	-----その他-----

必殺技パラメータ:
	-----バフパラメータ-----
	int ultAttackBoostBuffDuration              必殺技 バフ 攻撃力上昇継続ターン
	int ultCritDamageBuffDuration               必殺技 バフ 会心ダメージ上昇継続ターン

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
    float additional1Value      				追加能力1 バフ 通常攻撃会心率100%              
追加能力2:
	float additional2BuffValue                  追加能力2 バフ 防御力上昇率
	int additional2BuffDuration                 追加能力2 バフ 防御力上昇継続ターン
    
追加能力3:
	float additional3Value                      追加能力3 バフ 与ダメージ上昇率
    
*/
