#pragma once

#include <vector>

#include "../../../CharacterTable.h"
//@class : SeeleTables :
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
// @func : getSkillSpdBoostValue
// @func : getSkillSpdBoostDuration
// @func : getSkillEP
// @func : getSkillHitCount
// @func : getSkillMultiplier
// @func : getSkillReduction
// @func : getUltTrajectoryMultiplier
// @func : getUltEP
// @func : getUltHitCount
// @func : getUltReduction
// @func : getFollowUpTrajectoryMultiplier
// @func : getZouhukuBuffDuration
// @func : getAdditional1BuffValue
// @func : getAdditional1BuffDuration
// @func : getAdditional1BuffStack
// @func : getAdditional2BuffValue
// @func : getAdditional3ApPlusValue

class SeeleTables : public CharacterTable {
public:
	SeeleTables();
	~SeeleTables();
	void Inititalize(Status* status) override;


	// Basic attack parameters
	inline float getBasicTrajectoryMultiplier() const { return seele_BasicTrajectoryTable.Get(); }
	inline float getBasicAttackEP() { return basicAttackEP; }
	inline int getBasicAttackHitCount() { return basicAttackHitCount; }
	inline float getBasicAttackMultiplier(int index) { return basicMultiplier[index]; }
	inline float getBasicAttackReduction() { return basicAttackReduction; }

	// Skill parameters
	inline float getSkillTrajectoryMultiplier() const { return seele_SkillTrajectoryTable.Get(); }
	inline float getSkillSpdBoostValue() { return spdBoostBuffValue; }
	inline int getSkillSpdBoostDuration() { return spdBoostBuffDuration; }
	inline float getSkillEP() { return skillEP; }
	inline int getSkillHitCount() { return skillHitCount; }
	inline float getSkillMultiplier(int index) { return skillMultiplier[index]; }
	inline float getSkillReduction() { return skillReduction; }

	// Ult parameters
	inline float getUltTrajectoryMultiplier() const { return seele_UltTrajectoryTable.Get(); }
	inline float getUltEP() { return ultEP; }
	inline int getUltHitCount() { return ultHitCount; }
	inline float getUltReduction() { return ultReduction; }

	// Gift parameters
	inline float getFollowUpTrajectoryMultiplier() const { return seele_GiftTrajectoryTable.Get(); }
	inline float getZouhukuBuffDuration() { return zouhukuBuffDuration; }

	// Additional ability parameters
	// Additional ability 1
	inline float getAdditional1BuffValue() { return additional1BuffValue; }
	inline int getAdditional1BuffDuration() { return additional1BuffDuration; }
	inline int getAdditional1BuffStack() { return additional1BuffStack; }
	// Additional ability 2
	inline float getAdditional2BuffValue() { return additional2BuffValue; }
	// Additional ability 3
	inline float getAdditional3ApPlusValue() { return additional3ApPlusValue; }

private:
//Basic attack parameters
	// trajectory multiplier parameters
	TrajectoryTable seele_BasicTrajectoryTable;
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
	TrajectoryTable seele_SkillTrajectoryTable;
	// buff parameters
	const float spdBoostBuffValue = 0.25f;
	const int spdBoostBuffDuration = 3;
	//character charge stack

	// gained EP parameters
	const float skillEP = 30.0f;

	// hit count parameters
	const int skillHitCount = 4;
	std::vector<float> skillMultiplier = { 0.20f, 0.10f, 0.10f, 0.60f };

	// reduced toughness parameters
	const float skillReduction = 20.0f;

	// others parameters

//Ult parameters
	// trajectory multiplier parameters
	TrajectoryTable seele_UltTrajectoryTable;
	// buff parameters

	// character charge stack

	// gained EP parameters
	const float ultEP = 5.0f;

	// hit count parameters
	const int ultHitCount = 1;

	// reduced toughness parameters
	const float ultReduction = 30.0f;

	// others parameters

//Gift parameters
	// trajectory multiplier parameters
	TrajectoryTable seele_GiftTrajectoryTable;
	// buff parameters
	const float zouhukuBuffDuration = 3;
	// character charge stack

	// gained EP parameters

	// hit count parameters

	// reduced toughness parameters

	// others parameters

// additional ability parameters
	// additional1
	const float additional1BuffValue = 0.50f;
	const int additional1BuffDuration = 3;
	const int additional1BuffStack = 3;
	// additional2
	const float additional2BuffValue = 0.25f;
	// additional3
	const float additional3ApPlusValue = 0.20f;
	// others parameters
};

/*
SeeleTables contains all the trajectory tables related to the character Seele's parameter.
Tables:
	TrajectoryTable Seele_BasicTrajectoryTable			軌跡: 通常攻撃 攻撃力参照％
	TrajectoryTable Seele_SkillTrajectoryTable　		軌跡: スキル 攻撃力参照％
	TrajectoryTable Seele_UltTrajectoryTable　			軌跡: 必殺技 攻撃力参照％
	TrajectoryTable Seele_GiftTrajectoryTable　			軌跡: 天賦 増幅状態バフ 与ダメージ％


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
	float spdBoostBuffValue                    スキル バフ 速度上昇率
	int spdBoostBuffDuration                   スキル バフ 速度上昇継続ターン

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
	int ultHitCount                             必殺技 命中回数
    
	-----靭性削り量-----
	float ultReduction                          必殺技 靭性削り
    
	-----その他-----

天賦パラメータ:
	-----バフパラメータ-----
	float zouhukuBuffDuration                    天賦 バフ 増幅状態継続ターン

	-----チャージスタック-----
    
	-----EP獲得量-----

	-----命中回数-----
    
	-----靭性削り量-----
    
	-----その他-----
  

追加能力1:
	float additional1BuffValue                  追加能力1 バフ 与ダメージ上昇率
	int additional1BuffDuration                 追加能力1 バフ 継続ターン
	int additional1BuffStack                    追加能力1 バフ 最大スタック数
    
追加能力2:
	float additional2BuffValue                  追加能力2 バフ 量子属性耐性貫通率
    
追加能力3:
	float additional3ApPlusValue                追加能力3 行動順短縮率
    
*/
