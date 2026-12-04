#pragma once

#include <vector>

#include "../../../CharacterTable.h"
//@class : YanqingTables :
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
// @func : getGiftBuffBySkillDuration
// @func : getSkillEP
// @func : getSkillHitCount
// @func : getSkillMultiplier
// @func : getSkillReduction
// @func : getUltTrajectoryMultiplier
// @func : getUltCritDmgTrajectoryMultiplier
// @func : getUltCritRateBuffValue
// @func : getUltCritRateBuffDuration
// @func : getUltCritDmgBuffDuration
// @func : getUltEP
// @func : getUltReduction
// @func : getGiftCritRateTrajectoryMultiplier
// @func : getGiftCritDmgTrajectoryMultiplier
// @func : getGiftFixedRateTrajectoryMultiplier
// @func : getGiftFollowUpTrajectoryMultiplier
// @func : getGiftAdditionalTrajectoryMultiplier
// @func : getGiftCritRateBuffDuration
// @func : getGiftCritDmgBuffDuration
// @func : getGiftFrozenDebuffDuration
// @func : getFollowUpEP
// @func : getFollowUpHitCount
// @func : getFollowUpReduction
// @func : getGiftBaseRate
// @func : getAddtinal1Value
// @func : getAdditional2Value
// @func : getAdditional3Value
// @func : getAdditional3Duration

class YanqingTables : public CharacterTable {
public:
	YanqingTables();
	~YanqingTables();
	void Inititalize(Status* status) override;


	// Basic attack parameters
	inline float getBasicTrajectoryMultiplier() const { return yanqing_BasicTrajectoryTable.Get(); }
	inline float getBasicAttackEP() { return basicAttackEP; }
	inline int getBasicAttackHitCount() { return basicAttackHitCount; }
	inline float getBasicAttackMultiplier(int index) { return basicMultiplier[index]; }
	inline float getBasicAttackReduction() { return basicAttackReduction; }

	// Skill parameters
	inline float getSkillTrajectoryMultiplier() const { return yanqing_SkillTrajectoryTable.Get(); }
	inline int getGiftBuffBySkillDuration() { return giftBuffBySkillDuration; }
	inline float getSkillEP() { return skillEP; }
	inline int getSkillHitCount() { return skillHitCount; }
	inline float getSkillMultiplier(int index) { return skillMultiplier[index]; }
	inline float getSkillReduction() { return skillReduction; }

	// Ult parameters
	inline float getUltTrajectoryMultiplier() const { return yanqing_UltTrajectoryTable.Get(); }
	inline float getUltCritDmgTrajectoryMultiplier() const { return yanqing_UltCritDmgTrajctoryTable.Get(); }
	inline float getUltCritRateBuffValue() { return ultCritRateBuffValue; }
	inline int getUltCritRateBuffDuration() { return ultCritRateBuffDuration; }
	inline int getUltCritDmgBuffDuration() { return ultCritDmgBuffDuration; }
	inline float getUltEP() { return ultEP; }
	inline float getUltReduction() { return ultReduction; }

	// Gift parameters
	inline float getGiftCritRateTrajectoryMultiplier() const { return yanqing_GiftCritRateTrajectoryTable.Get(); }
	inline float getGiftCritDmgTrajectoryMultiplier() const { return yanqing_GiftCritDmgTrajectoryTable.Get(); }
	inline float getGiftFixedRateTrajectoryMultiplier() const { return yanqing_GiftFixedRateTrajectoryTable.Get(); }
	inline float getGiftFollowUpTrajectoryMultiplier() const { return yanqing_GiftFollowUpTrajectoryTable.Get(); }
	inline float getGiftAdditionalTrajectoryMultiplier() const { return yanqing_GiftAdditionalTrajectoryTable.Get(); }
	inline int getGiftCritRateBuffDuration() { return giftCritRateBuffDuration; }
	inline int getGiftCritDmgBuffDuration() { return giftCritDmgBuffDuration; }
	inline int getGiftFrozenDebuffDuration() { return giftFrozenDebuffDuration; }
	inline float getFollowUpEP() { return followUpEP; }
	inline int getFollowUpHitCount() { return followUpHitCount; }
	inline float getFollowUpReduction() { return followUpReduction; }
	inline float getGiftBaseRate() { return giftBaseRate; }

	// Additional ability parameters
	// Additional ability 1
	inline float getAddtinal1Value() { return addtitional1Value; }
	// Additional ability 2
	inline float getAdditional2Value() { return additional2Value; }
	// Additional ability 3
	inline float getAdditional3Value() { return additional3Value; }
	inline int getAdditional3Duration() { return additional3Duration; }

private:
//Basic attack parameters
	// trajectory multiplier parameters
	TrajectoryTable yanqing_BasicTrajectoryTable;
	// buff parameters

	// gained EP parameters
	const float basicAttackEP = 20.0f;

	// hit count parameters
	const int basicAttackHitCount = 3;
	std::vector<float> basicMultiplier = { 0.50f, 0.25f, 0.25f };

	// reduced toughness parameters
	const float basicAttackReduction = 10.0f;

	// others parameters

//Skill parameters
	// trajectory multiplier parameters
	TrajectoryTable yanqing_SkillTrajectoryTable;
	// buff parameters
	const int giftBuffBySkillDuration = 1;
	//character charge stack

	// gained EP parameters
	const float skillEP = 30.0f;

	// hit count parameters
	const int skillHitCount = 4;
	std::vector<float> skillMultiplier = { 0.25f, 0.25f, 0.25f, 0.25f };

	// reduced toughness parameters
	const float skillReduction = 20.0f;

	// others parameters

//Ult parameters
	// trajectory multiplier parameters
	TrajectoryTable yanqing_UltTrajectoryTable;
	TrajectoryTable yanqing_UltCritDmgTrajctoryTable;
	// buff parameters
	const float ultCritRateBuffValue = 0.60f;
	const int ultCritRateBuffDuration = 1;
	const int ultCritDmgBuffDuration = 1;
	// character charge stack

	// gained EP parameters
	const float ultEP = 5.0f;

	// hit count parameters

	// reduced toughness parameters
	const float ultReduction = 30.0f;

	// others parameters

//Gift parameters
	// trajectory multiplier parameters
	TrajectoryTable yanqing_GiftCritRateTrajectoryTable;
	TrajectoryTable yanqing_GiftCritDmgTrajectoryTable;
	TrajectoryTable yanqing_GiftFixedRateTrajectoryTable;
	TrajectoryTable yanqing_GiftFollowUpTrajectoryTable;
	TrajectoryTable yanqing_GiftAdditionalTrajectoryTable;
	// buff parameters
	const int giftCritRateBuffDuration = 1;
	const int giftCritDmgBuffDuration = 1;
	const int giftFrozenDebuffDuration = 1;
	// character charge stack

	// gained EP parameters
	const float followUpEP = 10.0f;
	// hit count parameters
	const int followUpHitCount = 2;

	// reduced toughness parameters
	const float followUpReduction = 10.0f;

	// others parameters
	const float giftBaseRate = 0.65f;

// additional ability parameters
	// additional1
	const float addtitional1Value = 0.30f;
	// additional2
	const float additional2Value = 0.20f;
	// additional3
	const float additional3Value = 0.10f;
	const int additional3Duration = 2;
	// others parameters
};

/*
YanqingTables contains all the trajectory tables related to the character Yanqing's parameter.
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
	int giftBuffBySkillDuration                 スキル バフ 智剣連心継続ターン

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
	float ultCritRateBuffValue                  必殺技 バフ 会心率上昇率
	int ultCritRateBuffDuration                 必殺技 バフ 会心率上昇継続ターン
	int ultCritDmgBuffDuration                  必殺技 バフ 会心ダメージ上昇継続ターン

	-----チャージスタック-----
    
	-----EP獲得量-----
	float ultEP                                 必殺技 獲得EP

	-----命中回数-----
    
	-----靭性削り量-----
	float ultReduction                          必殺技 靭性削り
    
	-----その他-----

天賦パラメータ:
	-----バフパラメータ-----
	int giftCritRateBuffDuration                天賦 バフ 会心率上昇継続ターン
	int giftCritDmgBuffDuration                 天賦 バフ 会心ダメージ上昇継続ターン
	int giftFrozenDebuffDuration                     天賦 凍結デバフ 継続ターン
	
	-----チャージスタック-----
    
	-----EP獲得量-----
	float followUpEP                              天賦 追加攻撃 獲得EP
	
	-----命中回数-----
	int followUpHitCount                        天賦 追加攻撃 命中回数
    
	-----靭性削り量-----
	float followUpReduction                     天賦 追加攻撃 靭性削り
    
	-----その他-----
	float giftBaseRate                          天賦 凍結付与の基礎確率
  

追加能力1:
	float addtitional1Value                     追加能力1 付加ダメージ 攻撃力参照％
    
追加能力2:
	float additional2Value                      追加能力2 バフ 効果抵抗上昇率
    
追加能力3:
	float additional3Value                      追加能力3 バフ 速度上昇率
	int additional3Duration                     追加能力3 バフ 速度上昇継続ターン
    
*/