#pragma once

#include <vector>

#include "../../../CharacterTable.h"
//@class : HimekoTables :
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
// @func : getSkillSingleTrajectoryMultiplier
// @func : getSkillAdjacentTrajectoryMultiplier
// @func : getSkillEP
// @func : getSkillHitCount_Main
// @func : getSkillHitCount_Adj
// @func : getSkillMultiplier
// @func : getSkillAdjacentMultiplier
// @func : getSkillReduction_Main
// @func : getSkillReduction_Adj
// @func : getUltTrajectoryMultiplier
// @func : getUltEP
// @func : getUltReduction
// @func : getFollowUpTrajectoryMultiplier
// @func : getFollowUpMaxStack
// @func : getFollowUpEP
// @func : getFollowHitCount
// @func : getFollowUpMultiplier
// @func : getFollowUpReduction
// @func : getAdditional1BaseRate
// @func : getAdditional1DebuffDuration
// @func : getAdditional1DebuffValue
// @func : getAdditional2DmgBoost
// @func : getAdditional3BoostValue
// @func : getAdditional3HpAboveRate

class HimekoTables : public CharacterTable {
public:
	HimekoTables();
	~HimekoTables();
	void Inititalize(Status* status) override;


	//以下にget関数記述
	// Basic attack parameters
	inline float getBasicTrajectoryMultiplier() const { return himeko_BasicTrajectoryTable.Get(); }
	inline float getBasicAttackEP() { return basicAttackEP; }
	inline int getBasicAttackHitCount() { return basicAttackHitCount; }
	inline float getBasicAttackMultiplier(int index) { return basicMultiplier[index]; }
	inline float getBasicAttackReduction() { return basicAttackReduction; }

	// Skill parameters
	inline float getSkillSingleTrajectoryMultiplier() const { return himeko_SkillSingleTrajectoryTable.Get(); }
	inline float getSkillAdjacentTrajectoryMultiplier() const { return himeko_SkillAdjacentTrajectoryTable.Get(); }
	inline float getSkillEP() { return skillEP; }
	inline int getSkillHitCount_Main() { return skillHitCount_Main; }
	inline int getSkillHitCount_Adj() { return skillHitCount_Adj; }
	inline float getSkillMultiplier(int index) { return skillMultiplier[index]; }
	inline float getSkillAdjacentMultiplier(int index) { return skillAdjacentMultiplier[index]; }
	inline float getSkillReduction_Main() { return skillReduction_Main; }
	inline float getSkillReduction_Adj() { return skillReduction_Adj; }

	// Ult parameters
	inline float getUltTrajectoryMultiplier() const { return himeko_UltTrajectoryTable.Get(); }
	inline float getUltEP() { return ultEP; }
	inline float getUltReduction() { return ultReduction; }

	// Gift parameters
	inline float getFollowUpTrajectoryMultiplier() const { return himeko_GiftTrajectoryTable.Get(); }
	inline int getFollowUpMaxStack() { return followUpMaxStack; }
	inline float getFollowUpEP() { return followUpEP; }
	inline int getFollowHitCount() { return followHitCount; }
	inline float getFollowUpMultiplier(int index) { return followUpMultiplier[index]; }
	inline float getFollowUpReduction() { return followUpReduction; }

	// Additional ability parameters
	// Additional ability 1
	inline float getAdditional1BaseRate() { return additional1BaseRate; }
	inline int getAdditional1DebuffDuration() { return additional1DebuffDuration; }
	inline float getAdditional1DebuffValue() { return additional1DebuffValue; }
	// Additional ability 2
	inline float getAdditional2DmgBoost() { return additional2DmgBoost; }
	// Additional ability 3
	inline float getAdditional3BoostValue() { return additional3BoostValue; }
	inline float getAdditional3HpAboveRate() const { return additional3HpAboveRate; }


private: 
//Basic attack parameters
	// trajectory multiplier parameters
	TrajectoryTable himeko_BasicTrajectoryTable;
	// buff parameters

	// gained EP parameters
	const float basicAttackEP = 20.0f;

	// hit count parameters
	const int basicAttackHitCount = 2;
	std::vector<float> basicMultiplier = { 0.40f, 0.60f };

	// reduced toughness parameters
	const float basicAttackReduction = 10.0f;

	// others parameters

//Skill parameters
	// trajectory multiplier parameters
	TrajectoryTable himeko_SkillSingleTrajectoryTable;
	TrajectoryTable himeko_SkillAdjacentTrajectoryTable;
	// buff parameters

	//character charge stack

	// gained EP parameters
	const float skillEP = 30.0f;

	// hit count parameters
	const int skillHitCount_Main = 7;
	const int skillHitCount_Adj = 3;
	std::vector<float> skillMultiplier = { 0.20f, 0.20f, 0.05f, 0.05f, 0.05f, 0.05f, 0.40f };
	std::vector<float> skillAdjacentMultiplier = { 0.20f, 0.20f, 0.60f };

	// reduced toughness parameters
	const float skillReduction_Main = 20.0f;
	const float skillReduction_Adj = 10.0f;

//Ult parameters
	// trajectory multiplier parameters
	TrajectoryTable himeko_UltTrajectoryTable;
	// buff parameters

	// character charge stack

	// gained EP parameters
	const float ultEP = 5.0f;

	// hit count parameters

	// reduced toughness parameters
	const float ultReduction = 20.0f;

//Gift parameters
	// trajectory multiplier parameters
	TrajectoryTable himeko_GiftTrajectoryTable;
	// buff parameters

	// character charge stack
	const int followUpMaxStack = 3;
	// gained EP parameters
	const float followUpEP = 10.0f;

	// hit count parameters
	const int followHitCount = 4;
	std::vector<float> followUpMultiplier = { 0.20f, 0.20f, 0.20f, 0.40f };

	// reduced toughness parameters
	const float followUpReduction = 10.0f;

	// others parameters

// additional ability parameters
	// additional1
	const float additional1BaseRate = 0.50f;
	const int additional1DebuffDuration = 2;
	const float additional1DebuffValue = 0.30f;
	// additional2
	const float additional2DmgBoost = 0.20f;

	// additional3
	const float additional3BoostValue = 0.15f;
	const float additional3HpAboveRate = 0.80f;
	// others parameters

};

/*
HimekoTables contains all the trajectory tables related to the character Himeko's parameter.
Tables: 
    Himeko_BasicTrajectoryTable					軌跡: 通常攻撃 攻撃力参照％
	Himeko_SkillSingleTrajectoryTable			軌跡: 戦闘スキル 攻撃力参照％＿メイン
	Himeko_SkillAdjacentTrajectoryTable			軌跡: 戦闘スキル 攻撃力参照％＿隣接
	Himeko_UltTrajectoryTable					軌跡: 必殺技 攻撃力参照％
	Himeko_GiftTrajectoryTable                	軌跡: 天賦 追加攻撃 攻撃力参照％


通常攻撃パラメータ:
    -----バフパラメータ-----

    -----チャージスタック-----
    
    -----EP獲得量-----
	float basicAttackEP							通常攻撃 獲得EP
	
    -----命中回数-----
	int basicAttackHitCount						通常攻撃 命中回数
    
    -----靭性削り量-----
	float basicAttackReduction					通常攻撃 靭性削り
    
    -----その他-----

スキルパラメータ:
    -----バフパラメータ-----

    -----チャージスタック-----
    
    -----EP獲得量-----
	float skillEP								スキル 獲得EP

    -----命中回数-----
	int skillHitCount_Main						スキル 命中回数
	int skillHitCount_Adj						スキル 隣接命中回数
    
    -----靭性削り量-----
	float skillReduction_Main					スキル 靭性削り
	float skillReduction_Adj					スキル 隣接靭性削り
    
    -----その他-----

必殺技パラメータ:
    -----バフパラメータ-----

    -----チャージスタック-----
    
    -----EP獲得量-----
	float ultEP									必殺技 獲得EP

    -----命中回数-----
    
    -----靭性削り量-----
	float ultReduction							必殺技 靭性削り
    
    -----その他-----

天賦パラメータ:
    -----バフパラメータ-----

    -----チャージスタック-----
	int followUpMaxStack						天賦 追加攻撃 最大チャージスタック数
    
    -----EP獲得量-----
	float followUpEP							天賦 追加攻撃 獲得EP

    -----命中回数-----
	int followHitCount							天賦 追加攻撃 命中回数
    
    -----靭性削り量-----
	float followUpReduction						天賦 追加攻撃 靭性削り
    
    -----その他-----
  

追加能力1:
	float additional1BaseRate					追加能力1 デバフDOT基礎確率
	int additional1DebuffDuration				追加能力1 デバフDOT継続ターン
	float additional1DebuffValue				追加能力1 デバフDOT攻撃力参照％　
    
追加能力2:
	float additional2DmgBoost					追加能力2 バフ 戦闘スキルダメージ上昇％
    
追加能力3:
	float additional3BoostValue					追加能力3 バフ 会心率上昇%
	float additional3HpAboveRate				追加能力3 バフ発動に必要なHP割合
    
*/
