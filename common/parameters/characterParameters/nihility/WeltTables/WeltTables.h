#pragma once

#include <vector>

#include "../../../CharacterTable.h"
//@class : WeltTables :
//
//@class : detail
// @@
//
//@class public
// @func : getBasicTrajectoryMultiplier
// @func : Get
// @func : getBasicAttackEP
// @func : getBasicAttackHitCount
// @func : getBasicAttackReduction
// @func : getSkillTrajectoryMultiplier
// @func : getSkillSpdDownTrajectoryMultiplier
// @func : getSkillSpdDownValue
// @func : getSkillSpdDownDuration
// @func : getSkillEP
// @func : getSkillHitCount
// @func : getSkillReduction
// @func : getUltTrajectoryMultiplier
// @func : getUltActionPointDownTrajectoryMultiplier
// @func : getUltImprisonedDuration
// @func : getUltSpdDownValue
// @func : getUltSpdDownDuration
// @func : getUltActionPointDownRate
// @func : getUltWeightlessValue
// @func : getUltWeightlessDuration
// @func : getUltWeightlessAbleCount
// @func : getUltEP
// @func : getUltHitCount
// @func : getUltMultiplier
// @func : getUltBaseRate
// @func : getFollowUpTrajectoryMultiplier
// @func : getGiftWeightlessSpdDownValue
// @func : getGiftWeightlessDefDownValue
// @func : getAdditional1EP
// @func : getAdditional1Value
// @func : getAdditional1Duration
// @func : getAdditional1MaxStack
// @func : getAdditional2BasicMultiplier
// @func : getAdditional2SkillMultiplier
// @func : getAdditional3EP
// @func : getAdditional3EffectHitLimit
// @func : getAdditional3AtkBoost
// @func : getAdditional3OverFlowStep
// @func : getAdditional3MaxStack

class WeltTables : public CharacterTable {
public:
	WeltTables();
	~WeltTables();
	void Inititalize(Status* status) override;


	// Basic attack parameters
	inline float getBasicTrajectoryMultiplier() const { return welt_BasicTrajectoryTable.Get(); }
	inline float getBasicAttackEP() { return basicAttackEP; }
	inline int getBasicAttackHitCount() { return basicAttackHitCount; }
	inline float getBasicAttackReduction() { return basicAttackReduction; }

	// Skill parameters
	inline float getSkillTrajectoryMultiplier() const { return welt_SkillTrajectoryTable.Get(); }
	inline float getSkillSpdDownTrajectoryMultiplier() const { return welt_SkillSpdDownTrajectoryTable.Get(); }
	inline float getSkillSpdDownValue() { return skillSpdDownValue; }
	inline float getSkillSpdDownDuration() { return skillSpdDownDuration; }
	inline float getSkillEP() { return skillEP; }
	inline int getSkillHitCount() { return skillHitCount; }
	inline float getSkillReduction() { return skillReduction; }

	// Ult parameters
	inline float getUltTrajectoryMultiplier() const { return welt_UltTrajectoryTable.Get(); }
	inline float getUltActionPointDownTrajectoryMultiplier() const { return welt_UltActionPointDownTrajectoryTable.Get(); }
	inline int getUltImprisonedDuration() { return ultImprisonedDuration; }
	inline float getUltSpdDownValue() { return ultSpdDownValue; }
	inline float getUltSpdDownDuration() { return ultSpdDownDuration; }
	inline float getUltActionPointDownRate() { return ultActionPointDownRate; }
	inline float getUltWeightlessValue() { return ultWeightlessValue; }
	inline int getUltWeightlessDuration() { return ultWeightlessDuration; }
	inline int getUltWeightlessAbleCount() { return ultWeightlessAbleCount; }
	inline float getUltEP() { return ultEP; }
	inline int getUltHitCount() { return ultHitCount; }
	inline float getUltMultiplier(int index) { return ultMultiplier[index]; }
	inline float getUltBaseRate() { return ultBaseRate; }

	// Gift parameters
	inline float getFollowUpTrajectoryMultiplier() const { return welt_GiftTrajectoryTable.Get(); }
	inline float getGiftWeightlessSpdDownValue() { return giftWeightlessSpdDownValue; }
	inline float getGiftWeightlessDefDownValue() { return giftWeightlessDefDownValue; }

	// Additional ability parameters
	// Additional ability 1
	inline float getAdditional1EP() { return additional1EP; }
	inline float getAdditional1Value() { return additional1Value; }
	inline int getAdditional1Duration() { return additional1Duration; }
	inline int getAdditional1MaxStack() { return additional1MaxStack; }
	// Additional ability 2
	inline float getAdditional2BasicMultiplier() { return additional2BasicMultiplier; }
	inline float getAdditional2SkillMultiplier() { return additional2SkillMultiplier; }
	// Additional ability 3
	inline float getAdditional3EP() { return additional3EP; }
	inline float getAdditional3EffectHitLimit() { return additional3EffectHitLimit; }
	inline float getAdditional3AtkBoost() { return additional3AtkBoost; }
	inline float getAdditional3OverFlowStep() { return additional3OverFlowStep; }
	inline int getAdditional3MaxStack() { return additional3MaxStack; }

private:
//Basic attack parameters
	// trajectory multiplier parameters
	TrajectoryTable welt_BasicTrajectoryTable;
	// buff parameters

	// gained EP parameters
	const float basicAttackEP = 20.0f;

	// hit count parameters
	const int basicAttackHitCount = 1;

	// reduced toughness parameters
	const float basicAttackReduction = 10.0f;

	// others parameters

//Skill parameters
	// trajectory multiplier parameters
	TrajectoryTable welt_SkillTrajectoryTable;
	TrajectoryTable welt_SkillSpdDownTrajectoryTable;
	// buff parameters
	const float skillSpdDownValue = 0.10f;
	const float skillSpdDownDuration = 2;
	//character charge stack

	// gained EP parameters
	const float skillEP = 30.0f;

	// hit count parameters
	const int skillHitCount = 4;

	// reduced toughness parameters
	const float skillReduction = 10.0f;

	// others parameters

//Ult parameters
	// trajectory multiplier parameters
	TrajectoryTable welt_UltTrajectoryTable;
	TrajectoryTable welt_UltActionPointDownTrajectoryTable;
	// buff parameters
	const int ultImprisonedDuration = 1;
	const float ultSpdDownValue = 0.10f;
	const float ultSpdDownDuration = 1;
	const float ultActionPointDownRate = 0.06f;
	const float ultWeightlessValue = 0.04f;
	const int ultWeightlessDuration = 2;
	const int ultWeightlessAbleCount =-1;
	// character charge stack

	// gained EP parameters
	const float ultEP = 5.0f;

	// hit count parameters
	const int ultHitCount = 2;
	std::vector<float> ultMultiplier = { 0.10f, 0.90f };

	// reduced toughness parameters

	// others parameters
	const float ultBaseRate = 1.0f;

//Gift parameters
	// trajectory multiplier parameters
	TrajectoryTable welt_GiftTrajectoryTable;
	// buff parameters
	const float giftWeightlessSpdDownValue = 0.05f;
	const float giftWeightlessDefDownValue = 0.40f;
	// character charge stack

	// gained EP parameters

	// hit count parameters

	// reduced toughness parameters

	// others parameters

// additional ability parameters
	// additional1
	const float additional1EP = 30.0f;
	const float additional1Value = 0.10f;
	const int additional1Duration = 2;
	const int additional1MaxStack = 10;

	// additional2
	const float additional2BasicMultiplier = 0.80f;
	const float additional2SkillMultiplier = 1.20f;

	// additional3
	const float additional3EP = 5.0f;
	const float additional3EffectHitLimit = 40.0f;
	const float additional3AtkBoost = 0.20f;
	const float additional3OverFlowStep = 10.0f;
	const int additional3MaxStack = 4;

	// others parameters
};

/*
WeltTables contains all the trajectory tables related to the character Welt's parameter.
Tables: 
	Welt_BasicTrajectoryTable                 軌跡: 通常攻撃 攻撃力参照％
	Welt_SkillTrajectoryTable                 軌跡: 戦闘スキル 攻撃力参照％
	Welt_SkillSpdDownTrajectoryTable          軌跡: 戦闘スキル 速度ダウン基礎確率
	Welt_UltTrajectoryTable                   軌跡: 必殺技 攻撃力参照％
	Welt_UltActionPointDownTrajectoryTable    軌跡: 必殺技 行動遅延率
	Welt_GiftTrajectoryTable                  軌跡: 天賦 追加ダメージ攻撃力参照％

通常攻撃パラメータ:
	-----バフパラメータ-----

	-----EP獲得量-----
	float basicAttackEP                          通常攻撃 獲得EP

	-----命中回数-----
	int basicAttackHitCount                      通常攻撃 命中回数

	-----靭性削り量-----
	float basicAttackReduction                   通常攻撃 靭性削り

	-----その他-----

スキルパラメータ:
	-----バフパラメータ-----
	float skillSpdDownValue                      戦闘スキル 速度ダウン率
	float skillSpdDownDuration                   戦闘スキル 速度ダウン継続時間

	-----EP獲得量-----
	float skillEP                                戦闘スキル 獲得EP

	-----命中回数-----
	int skillHitCount                            戦闘スキル 命中回数

	-----靭性削り量-----
	float skillReduction                         戦闘スキル 靭性削り

	-----その他-----

必殺技パラメータ:
	-----バフパラメータ-----
	int ultImprisonedDuration                    必殺技 禁錮継続時間
	float ultSpdDownValue                        必殺技 速度ダウン率
	float ultSpdDownDuration                     必殺技 速度ダウン継続時間
	float ultActionPointDownRate                 必殺技 行動遅延率
	float ultWeightlessValue                     必殺技 無重力による行動遅延率
	int ultWeightlessDuration                    必殺技 無重力継続時間
	int ultWeightlessAbleCount                   必殺技 無重力の攻撃時処理回数

	-----EP獲得量-----
	float ultEP                                  必殺技 獲得EP

	-----命中回数-----
	int ultHitCount                              必殺技 命中回数

	-----靭性削り量-----

	-----その他-----
	float ultBaseRate                            必殺技 デバフ付与基礎確率

天賦パラメータ:
	-----バフパラメータ-----
	float giftWeightlessSpdDownValue             天賦 無重力時の速度ダウン率
	float giftWeightlessDefDownValue             天賦 無重力時の防御力ダウン率

	-----EP獲得量-----

	-----命中回数-----

	-----靭性削り量-----

	-----その他-----

追加能力1:
	float additional1EP                          追加能力1 発動時の獲得EP
	float additional1Value                       追加能力1 バフ 与ダメージ増加率
	int additional1Duration                      追加能力1 バフ 与ダメージ増加継続ターン
	int additional1MaxStack                      追加能力1 バフ 与ダメージ増加スタック上限

追加能力2:
	float additional2BasicMultiplier             追加能力2 通常攻撃ダメージ倍率
	float additional2SkillMultiplier             追加能力2 戦闘スキルダメージ倍率

追加能力3:
	float additional3EP                          追加能力3 必殺技発動時 追加獲得EP
	float additional3EffectHitLimit              追加能力3 効果命中の上限
	float additional3AtkBoost                    追加能力3 攻撃力上昇率
	float additional3OverFlowStep                追加能力3 効果命中上限超過時の段階
	int additional3MaxStack                      追加能力3 攻撃力上昇スタック上限
*/
