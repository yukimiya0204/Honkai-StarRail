#pragma once

#include <vector>

#include "../../../CharacterTable.h"
//@class : SilverWolfTables :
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
// @func : getSkillBaseRateTrajectoryMultiplier
// @func : getSkillAllElementResDownTrajectoryMultiplier
// @func : getSkillElementResDebuffValue
// @func : getSkillElementResDebuffDuration
// @func : getSkillAllElementResDebuffDuration
// @func : getSkillEP
// @func : getSkillReduction
// @func : getSkillAllElementResDebuffBaseRate
// @func : getUltTrajectoryMultiplier
// @func : getUltBaseRateTrajectoryMultiplier
// @func : getUltDefDownTrajectoryMultiplier
// @func : getUltDefDownDebuffDuration
// @func : getUltEP
// @func : getUltReduction
// @func : getGiftAtkDownTrajectoryMultiplier
// @func : getGiftDefDownTrajectoryMultiplier
// @func : getGiftSpdDownTrajectoryMultiplier
// @func : getGiftBaseRateTrajectoryMultiplier
// @func : getGiftAtkDownDebuffDuration_Off
// @func : getGiftDefDownDebuffDuration_Off
// @func : getGiftSpdDownDebuffDuration_Off
// @func : getGiftAtkDownDebuffDuration_On
// @func : getGiftDefDownDebuffDuration_On
// @func : getGiftSpdDownDebuffDuration_On
// @func : getAdditional1BaseRate
// @func : getAdditional2BattleStartEP
// @func : getAdditional2TurnStartEP
// @func : getAdditional3Threshold
// @func : getAdditional3BaseValue
// @func : getAdditional3MaxStack

class SilverWolfTables : public CharacterTable {
public:
	SilverWolfTables();
	~SilverWolfTables();
	void Inititalize(Status* status) override;


	// Basic attack parameters
	inline float getBasicTrajectoryMultiplier() const { return silverWolf_BasicTrajectoryTable.Get(); }
	inline float getBasicAttackEP() { return basicAttackEP; }
	inline int getBasicAttackHitCount() { return basicAttackHitCount; }
	inline float getBasicAttackMultiplier(int index) { return basicMultiplier[index]; }
	inline float getBasicAttackReduction() { return basicAttackReduction; }

	// Skill parameters
	inline float getSkillTrajectoryMultiplier() const { return silverWolf_SkillTrajectoryTable.Get(); }
	inline float getSkillBaseRateTrajectoryMultiplier() const { return silverWolf_SkillBaseRateTrajectoryTable.Get(); }
	inline float getSkillAllElementResDownTrajectoryMultiplier() const { return silverWolf_SkillAllElementResDownTrajectoryTable.Get(); }
	inline float getSkillElementResDebuffValue() { return skillElementResDebuffValue; }
	inline int getSkillElementResDebuffDuration() { return skillElementResDebuffDuration; }
	inline int getSkillAllElementResDebuffDuration() { return skillAllElementResDebuffDuration; }
	inline float getSkillEP() { return skillEP; }
	inline float getSkillReduction() { return skillReduction; }
	inline float getSkillAllElementResDebuffBaseRate() { return skillAllElementResDebuffBaseRate; }

	// Ult parameters
	inline float getUltTrajectoryMultiplier() const { return silverWolf_UltTrajectoryTable.Get(); }
	inline float getUltBaseRateTrajectoryMultiplier() const { return silverWolf_UltBaseRateTrajectoryTable.Get(); }
	inline float getUltDefDownTrajectoryMultiplier() const { return silverWolf_UltDefDownTrajectoryTable.Get(); }
	inline int getUltDefDownDebuffDuration() { return ultDefDownDebuffDuration; }
	inline float getUltEP() { return ultEP; }
	inline float getUltReduction() { return ultReduction; }

	// Gift parameters
	inline float getGiftAtkDownTrajectoryMultiplier() const { return silverWolf_GiftAtkDownTrajectoryTable.Get(); }
	inline float getGiftDefDownTrajectoryMultiplier() const { return silverWolf_GiftDefDownTrajectoryTable.Get(); }
	inline float getGiftSpdDownTrajectoryMultiplier() const { return silverWolf_GiftSpdDownTrajectoryTable.Get(); }
	inline float getGiftBaseRateTrajectoryMultiplier() const { return silverWolf_GiftBaseRateTrajectoryTable.Get(); }
	inline int getGiftAtkDownDebuffDuration_Off() { return giftAtkDownDebuffDuration_Off; }
	inline int getGiftDefDownDebuffDuration_Off() { return giftDefDownDebuffDuration_Off; }
	inline int getGiftSpdDownDebuffDuration_Off() { return giftSpdDownDebuffDuration_Off; }

	// Additional ability parameters
	// Additional ability 1
	inline int getGiftAtkDownDebuffDuration_On() { return giftAtkDownDebuffDuration_On; }
	inline int getGiftDefDownDebuffDuration_On() { return giftDefDownDebuffDuration_On; }
	inline int getGiftSpdDownDebuffDuration_On() { return giftSpdDownDebuffDuration_On; }
	inline float getAdditional1BaseRate() { return additional1BaseRate; }
	// Additional ability 2
	inline float getAdditional2BattleStartEP() { return additional2BattleStartEP; }
	inline float getAdditional2TurnStartEP() { return additional2TurnStartEP; }
	// Additional ability 3
	inline float getAdditional3Threshold() { return additional3Threshold; }
	inline float getAdditional3BaseValue() { return additional3BaseValue; }
	inline int getAdditional3MaxStack() { return additional3MaxStack; }

private:
//Basic attack parameters
	// trajectory multiplier parameters
	TrajectoryTable silverWolf_BasicTrajectoryTable;
	// buff parameters

	// gained EP parameters
	const float basicAttackEP = 20.0f;

	// hit count parameters
	const int basicAttackHitCount = 3;
	std::vector<float> basicMultiplier = { 0.25f, 0.25f, 0.50f };

	// reduced toughness parameters
	const float basicAttackReduction = 10.0f;

	// others parameters

//Skill parameters
	// trajectory multiplier parameters
	TrajectoryTable silverWolf_SkillTrajectoryTable;
	TrajectoryTable silverWolf_SkillBaseRateTrajectoryTable;
	TrajectoryTable silverWolf_SkillAllElementResDownTrajectoryTable;
	// buff parameters
	const float skillElementResDebuffValue = 0.20f;
	const int skillElementResDebuffDuration = 3;
	const int skillAllElementResDebuffDuration = 2;
	//character charge stack

	// gained EP parameters
	const float skillEP = 30.0f;

	// hit count parameters

	// reduced toughness parameters
	const float skillReduction = 20.0f;

	// others parameters
	const float skillAllElementResDebuffBaseRate = 1.0f;

//Ult parameters
	// trajectory multiplier parameters
	TrajectoryTable silverWolf_UltTrajectoryTable;
	TrajectoryTable silverWolf_UltBaseRateTrajectoryTable;
	TrajectoryTable silverWolf_UltDefDownTrajectoryTable;
	// buff parameters
	const int ultDefDownDebuffDuration = 3;
	// character charge stack

	// gained EP parameters
	const float ultEP = 5.0f;

	// hit count parameters

	// reduced toughness parameters
	const float ultReduction = 20.0f;

	// others parameters

//Gift parameters
	// trajectory multiplier parameters
	TrajectoryTable silverWolf_GiftAtkDownTrajectoryTable;
	TrajectoryTable silverWolf_GiftDefDownTrajectoryTable;
	TrajectoryTable silverWolf_GiftSpdDownTrajectoryTable;
	TrajectoryTable silverWolf_GiftBaseRateTrajectoryTable;
	// buff parameters
	const int giftAtkDownDebuffDuration_Off = 3;
	const int giftDefDownDebuffDuration_Off = 3;
	const int giftSpdDownDebuffDuration_Off = 3;
	// character charge stack

	// gained EP parameters

	// hit count parameters

	// reduced toughness parameters

	// others parameters

// additional ability parameters
	// additional1
	const int giftAtkDownDebuffDuration_On = 4;
	const int giftDefDownDebuffDuration_On = 4;
	const int giftSpdDownDebuffDuration_On = 4;
	const float additional1BaseRate = 1.0f;

	// additional2
	const float additional2BattleStartEP = 20.0f;
	const float additional2TurnStartEP = 5.0f;

	// additional3
	const float additional3Threshold = 0.10f;
	const float additional3BaseValue = 0.10f;
	const int additional3MaxStack = 5;

	// others parameters
};

/*
SilverWolfTables contains all the trajectory tables related to the character SilverWolf's parameter.
Tables: 
	SilverWolf_BasicTrajectoryTable              軌跡: 通常攻撃 攻撃力参照％
	SilverWolf_SkillTrajectoryTable              軌跡: 戦闘スキル 攻撃力参照％
	SilverWolf_SkillBaseRateTrajectoryTable      軌跡: 戦闘スキル 弱点埋め込み基礎確率
	SilverWolf_SkillAllElementResDownTrajectoryTable 軌跡: 戦闘スキル 全属性耐性ダウン率
	SilverWolf_UltTrajectoryTable                軌跡: 必殺技 攻撃力参照％
	SilverWolf_UltBaseRateTrajectoryTable        軌跡: 必殺技 防御力ダウン基礎確率
	SilverWolf_UltDefDownTrajectoryTable         軌跡: 必殺技 防御力ダウン率
	SilverWolf_GiftAtkDownTrajectoryTable        軌跡: 天賦 攻撃力ダウン率
	SilverWolf_GiftDefDownTrajectoryTable        軌跡: 天賦 防御力ダウン率
	SilverWolf_GiftSpdDownTrajectoryTable        軌跡: 天賦 速度ダウン率
	SilverWolf_GiftBaseRateTrajectoryTable       軌跡: 天賦 デバフ付与基礎確率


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
	float skillElementResDebuffValue            スキル 弱点属性耐性ダウン率
	int skillElementResDebuffDuration           スキル 弱点属性耐性ダウン継続ターン
	int skillAllElementResDebuffDuration        スキル 全属性耐性ダウン継続ターン

	-----チャージスタック-----
    
	-----EP獲得量-----
	float skillEP                               スキル 獲得EP

	-----命中回数-----
    
	-----靭性削り量-----
	float skillReduction                        スキル 靭性削り
    
	-----その他-----
	float skillAllElementResDebuffBaseRate      スキル 全属性耐性ダウン基礎確率

必殺技パラメータ:
	-----バフパラメータ-----
	int ultDefDownDebuffDuration                必殺技 防御力ダウン継続ターン

	-----チャージスタック-----
    
	-----EP獲得量-----
	float ultEP                                 必殺技 獲得EP

	-----命中回数-----
    
	-----靭性削り量-----
	float ultReduction                          必殺技 靭性削り
    
	-----その他-----

天賦パラメータ:
	-----バフパラメータ-----
	int giftAtkDownDebuffDuration_Off           天賦 攻撃力ダウン継続ターン（追加能力1オフ）
	int giftDefDownDebuffDuration_Off           天賦 防御力ダウン継続ターン（追加能力1オフ）
	int giftSpdDownDebuffDuration_Off           天賦 速度ダウン継続ターン（追加能力1オフ）

	-----チャージスタック-----
    
	-----EP獲得量-----

	-----命中回数-----
    
	-----靭性削り量-----
    
	-----その他-----
  

追加能力1:
	int giftAtkDownDebuffDuration_On            追加能力1 攻撃力ダウン継続ターン
	int giftDefDownDebuffDuration_On            追加能力1 防御力ダウン継続ターン
	int giftSpdDownDebuffDuration_On            追加能力1 速度ダウン継続ターン
	float additional1BaseRate                   追加能力1 デバフ付与基礎確率
    
追加能力2:
	float additional2BattleStartEP             追加能力2 戦闘開始時獲得EP
	float additional2TurnStartEP               追加能力2 ターン開始時獲得EP
    
追加能力3:
	float additional3Threshold                 	追加能力3 効果発動HP割合の閾値
	float additional3BaseValue                  追加能力3 防御力ダウン基本値
	int additional3MaxStack                     追加能力3 防御力ダウン最大スタック数
    
*/
