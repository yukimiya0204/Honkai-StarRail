#pragma once

#include <vector>

#include "../../../CharacterTable.h"
//@class : KafkaTables :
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
// @func : getSkillTrajectoryMultiplier
// @func : getSkillAdjacentTrajectoryMultiplier
// @func : getSkillDoTTrajectoryMultiplier
// @func : getSkillDoTAdjacentTrajectoryMultiplier
// @func : getSkillEP
// @func : getSkillHitCount
// @func : getSkillMultiplier
// @func : getSkillReduction
// @func : getUltTrajectoryMultiplier
// @func : getUltDoTQuickDebuffTrajectoryMultiplier
// @func : getUltDoTDebuffTrajectoryMultiplier
// @func : getUltDoTDebuffDuration
// @func : getUltEP
// @func : getUltReduction
// @func : getUltBaseRate
// @func : getFollowUpTrajectoryMultiplier
// @func : getFollowUpDoTDebuffDuration
// @func : getGiftMaxStack
// @func : getGiftCurrentStack
// @func : getGiftRefreshStack
// @func : getFollowUpEP
// @func : getFollowUpHitCount
// @func : getFollowUpMultiplier
// @func : getFollowUpReduction
// @func : getGiftBaseRate
// @func : getAdditional1Thershold
// @func : getAdditional1Value
// @func : getAdditional2EP
// @func : getAdditional3RefreshValue
// @func : getAdditional3QuickDebuff

class KafkaTables : public CharacterTable {
public:
	KafkaTables();
	~KafkaTables();
	void Inititalize(Status* status) override;


	// Basic attack parameters
	inline float getBasicTrajectoryMultiplier() const { return kafka_BasicTrajectoryTable.Get(); }
	inline float getBasicAttackEP() { return basicAttackEP; }
	inline int getBasicAttackHitCount() { return basicAttackHitCount; }
	inline float getBasicAttackMultiplier(int index) { return basicMultiplier[index]; }
	inline float getBasicAttackReduction() { return basicAttackReduction; }

	// Skill parameters
	inline float getSkillTrajectoryMultiplier() const { return kafka_SkillTrajectoryTable.Get(); }
	inline float getSkillAdjacentTrajectoryMultiplier() const { return kafka_SkillAdjacentTrajectoryTable.Get(); }
	inline float getSkillDoTTrajectoryMultiplier() const { return kafka_SkillDoTTrajectoryTable.Get(); }
	inline float getSkillDoTAdjacentTrajectoryMultiplier() const { return kafka_SkillDoTAdjacentTrajectoryTable.Get(); }
	inline float getSkillEP() { return skillEP; }
	inline int getSkillHitCount() { return skillHitCount; }
	inline float getSkillMultiplier(int index) { return skillMultiplier[index]; }
	inline float getSkillReduction() { return skillReduction; }

	// Ult parameters
	inline float getUltTrajectoryMultiplier() const { return kafka_UltTrajectoryTable.Get(); }
	inline float getUltDoTQuickDebuffTrajectoryMultiplier() const { return kafka_UltDoTQuickDebuffTrajectoryTable.Get(); }
	inline float getUltDoTDebuffTrajectoryMultiplier() const { return kafka_UltDoTDebuffTrajectoryTable.Get(); }
	inline int getUltDoTDebuffDuration() { return ultDoTDebuffDuration; }
	inline float getUltEP() { return ultEP; }
	inline float getUltReduction() { return ultReduction; }
	inline float getUltBaseRate() { return ultBaseRate; }

	// Gift parameters
	inline float getFollowUpTrajectoryMultiplier() const { return kafka_GiftTrajectoryTable.Get(); }
	inline int getFollowUpDoTDebuffDuration() { return followUpDoTDebuffDuration; }
	inline int getGiftMaxStack() { return giftMaxStack; }
	inline int getGiftCurrentStack() { return giftCurrentStack; }
	inline int getGiftRefreshStack() { return giftRefreshStack; }
	inline float getFollowUpEP() { return followUpEP; }
	inline int getFollowUpHitCount() { return followUpHitCount; }
	inline float getFollowUpMultiplier(int index) { return followUpMultiplier[index]; }
	inline float getFollowUpReduction() { return followUpReduction; }
	inline float getGiftBaseRate() { return giftBaseRate; }

	// Additional ability parameters
	// Additional ability 1
	inline float getAdditional1Thershold() { return additional1Thershold; }
	inline float getAdditional1Value() { return additional1Value; }
	// Additional ability 2
	inline float getAdditional2EP() { return additional2EP; }
	// Additional ability 3
	inline int getAdditional3RefreshValue() { return additional3RefreshValue; }
	inline float getAdditional3QuickDebuff() { return additional3QuickDebuff; }

private:
//Basic attack parameters
	// trajectory multiplier parameters
	TrajectoryTable kafka_BasicTrajectoryTable;
	// multiplier parameters

	// buff parameters

	// gained EP parameters
	const float basicAttackEP = 20.0f;

	// hit count parameters
	const int basicAttackHitCount = 2;
	std::vector<float> basicMultiplier = { 0.50f, 0.50f };

	// reduced toughness parameters
	const float basicAttackReduction = 10.0f;

	// others parameters

//Skill parameters
	// trajectory multiplier parameters
	TrajectoryTable kafka_SkillTrajectoryTable;
	TrajectoryTable kafka_SkillAdjacentTrajectoryTable;
	TrajectoryTable kafka_SkillDoTTrajectoryTable;
	TrajectoryTable kafka_SkillDoTAdjacentTrajectoryTable;
	// buff parameters

	//character charge stack

	// gained EP parameters
	const float skillEP = 30.0f;

	// hit count parameters
	const int skillHitCount = 3;
	std::vector<float> skillMultiplier = { 0.20f, 0.30f, 0.50f };

	// reduced toughness parameters
	const float skillReduction = 20.0f;

	// others parameters

//Ult parameters
	// trajectory multiplier parameters
	TrajectoryTable kafka_UltTrajectoryTable;
	TrajectoryTable kafka_UltDoTQuickDebuffTrajectoryTable;
	TrajectoryTable kafka_UltDoTDebuffTrajectoryTable;

	// buff parameters
	const int ultDoTDebuffDuration = 2;
	// character charge stack

	// gained EP parameters
	const float ultEP = 5.0f;

	// hit count parameters

	// reduced toughness parameters
	const float ultReduction = 20.0f;

	// others parameters
	const float ultBaseRate = 1.0f;

//Gift parameters
	// trajectory multiplier parameters
	TrajectoryTable kafka_GiftTrajectoryTable;

	// buff parameters
	const int followUpDoTDebuffDuration = 2;

	// character charge stack
	const int giftMaxStack = 2;
	const int giftCurrentStack = 0;
	const int giftRefreshStack = 1;

	// gained EP parameters
	const float followUpEP = 10.0f;

	// hit count parameters
	const int followUpHitCount = 6;
	std::vector<float> followUpMultiplier = { 0.15f, 0.15f, 0.15f, 0.15f, 0.15f, 0.25f };

	// reduced toughness parameters
	const float followUpReduction = 10.0f;

	// others parameters
	const float giftBaseRate = 1.0f;

// additional ability parameters
	// additional1
	const float additional1Thershold = 0.75f;
	const float additional1Value = 1.0f;
	// additional2
	const float additional2EP = 5.0f;
	// additional3
	const int additional3RefreshValue = 1;
	const float additional3QuickDebuff = 0.80f;
	// others parameters
};

/*
KafkaTables contains all the trajectory tables related to the character Kafka's parameter.

通常攻撃パラメータ:

スキルパラメータ:


必殺技パラメータ:

天賦パラメータ:
	

追加能力1:
	
追加能力2:

追加能力3:

*/
