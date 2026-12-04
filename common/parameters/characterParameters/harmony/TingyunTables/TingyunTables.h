#pragma once

#include <vector>

#include "../../../CharacterTable.h"
//@class : TingyunTables :
//
//@class : detail
// @@
//
//@class public
// @func : getBasicTrajectoryMultiplier
// @func : Get
// @func : getBasicAttackEP
// @func : getBasicAttackHitCount
// @func : getBasicAttackMultiplier
// @func : getBasicAttackReduction
// @func : getSkillAttackTrajectoryMultiplier
// @func : getSkillAttackLimitTrajectoryMultiplier
// @func : getSkillAdditionalTrajectoryMultiplier
// @func : getSkillAttackBuffDuration
// @func : getSkillEP
// @func : getUltTrajectoryMultiplier
// @func : getUltDmgBoostBuffDuration
// @func : getUltEP
// @func : getUltTargetEP
// @func : getFollowUpTrajectoryMultiplier
// @func : getAdditional1BuffDuration
// @func : getAdditional1BuffValue
// @func : getAdditional2BuffValue
// @func : getAdditional3EP

class TingyunTables : public CharacterTable {
public:
	TingyunTables();
	~TingyunTables();
	void Inititalize(Status* status) override;


	// Basic attack parameters
	inline float getBasicTrajectoryMultiplier() const { return tingyun_BasicTrajectoryTable.Get(); }
	inline float getBasicAttackEP() { return basicAttackEP; }
	inline int getBasicAttackHitCount() { return basicAttackHitCount; }
	inline float getBasicAttackMultiplier(int index) { return basicMultiplier[index]; }
	inline float getBasicAttackReduction() { return basicAttackReduction; }

	// Skill parameters
	inline float getSkillAttackTrajectoryMultiplier() const { return tingyun_SkillAttackTrajectoryTable.Get(); }
	inline float getSkillAttackLimitTrajectoryMultiplier() const { return tingyun_SkillAttackLimitTrajectoryTable.Get(); }
	inline float getSkillAdditionalTrajectoryMultiplier() const { return tingyun_SkillAdditionalTrajectoryTable.Get(); }
	inline int getSkillAttackBuffDuration() { return skillAttackBuffDuration; }
	inline float getSkillEP() { return skillEP; }

	// Ult parameters
	inline float getUltTrajectoryMultiplier() const { return tingyun_UltTrajectoryTable.Get(); }
	inline int getUltDmgBoostBuffDuration() { return ultDmgBoostBuffDuration; }
	inline float getUltEP() { return ultEP; }
	inline float getUltTargetEP() { return ultTargetEP; }

	// Gift parameters
	inline float getFollowUpTrajectoryMultiplier() const { return tingyun_GiftTrajectoryTable.Get(); }

	// Additional ability parameters
	// Additional ability 1
	inline int getAdditional1BuffDuration() { return additional1BuffDuration; }
	inline float getAdditional1BuffValue() { return additional1BuffValue; }
	// Additional ability 2
	inline float getAdditional2BuffValue() { return additional2BuffValue; }
	// Additional ability 3
	inline float getAdditional3EP() { return additional3EP; }

private:
//Basic attack parameters
	// trajectory multiplier parameters
	TrajectoryTable tingyun_BasicTrajectoryTable;
	// buff parameters

	// gained EP parameters
	const float basicAttackEP = 20.0f;

	// hit count parameters
	const int basicAttackHitCount = 2;
	std::vector<float> basicMultiplier = { 0.30f, 0.70f };

	// reduced toughness parameters
	const float basicAttackReduction = 10.0f;

	// others parameters

//Skill parameters
	// trajectory multiplier parameters
	TrajectoryTable tingyun_SkillAttackTrajectoryTable;
	TrajectoryTable tingyun_SkillAttackLimitTrajectoryTable;
	TrajectoryTable tingyun_SkillAdditionalTrajectoryTable;
	// buff parameters
	const int skillAttackBuffDuration = 3;
	//character charge stack

	// gained EP parameters
	const float skillEP = 30.0f;

	// hit count parameters

	// reduced toughness parameters

	// others parameters

//Ult parameters
	// trajectory multiplier parameters
	TrajectoryTable tingyun_UltTrajectoryTable;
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
	// trajectory multiplier parameters
	TrajectoryTable tingyun_GiftTrajectoryTable;
	// buff parameters

	// character charge stack

	// gained EP parameters

	// hit count parameters

	// reduced toughness parameters

	// others parameters

// additional ability parameters
	// additional1
	const int additional1BuffDuration = 1;
	const float additional1BuffValue = 0.20f;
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
	float basicAttackEP                         通常攻撃 獲得EP

	-----命中回数-----
	int basicAttackHitCount                     通常攻撃 命中回数
    
	-----靭性削り量-----
	float basicAttackReduction                  通常攻撃 靭性削り
    
	-----その他-----

スキルパラメータ:
	-----バフパラメータ-----
	int skillAttackBuffDuration                 スキル バフ 攻撃力上昇継続ターン

	-----チャージスタック-----
    
	-----EP獲得量-----
	float skillEP                               スキル 獲得EP

	-----命中回数-----
    
	-----靭性削り量-----
    
	-----その他-----

必殺技パラメータ:
	-----バフパラメータ-----
	int ultDmgBoostBuffDuration                 必殺技 バフ 与ダメージ上昇継続ターン

	-----チャージスタック-----
    
	-----EP獲得量-----
	float ultEP                                 必殺技 自身の獲得EP
	float ultTargetEP                           必殺技 対象の回復EP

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
	int additional1BuffDuration                 追加能力1 バフ 速度上昇継続ターン
	float additional1BuffValue                  追加能力1 バフ 速度上昇率
    
追加能力2:
	float additional2BuffValue                  追加能力2 バフ 通常攻撃与ダメージ上昇率
    
追加能力3:
	float additional3EP                         追加能力3 獲得EP
    
*/
