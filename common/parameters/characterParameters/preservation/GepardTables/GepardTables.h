//

#pragma once

#include <vector>

#include "../../../CharacterTable.h"
//@class : GepardTables :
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
// @func : getSkillAdditionalDamageTrajectoryMultiplier
// @func : getSkillEP
// @func : getSkillHitCount
// @func : getSkillMultiplier
// @func : getSkillReduction
// @func : getUltDefenseTrajectoryMultiplier
// @func : getUltDefenseValueTrajectoryMultiplier
// @func : getUltEP
// @func : getUltShieldDuration
// @func : getFollowUpTrajectoryMultiplier
// @func : getGiftForDeathIfActiveValue
// @func : getGiftForDeathIfActiveDuration
// @func : getSkillDebuffDuration
// @func : getSkillBaseHitRate
// @func : getAdditional1
// @func : getAdditional3

class GepardTables : public CharacterTable {
public:
	GepardTables();
	~GepardTables();
	void Inititalize(Status* status) override;
	

	// Basic attack parameters
	inline float getBasicTrajectoryMultiplier() const { return gepard_BasicTrajectoryTable.Get(); }
	inline float getBasicAttackEP() { return basicAttackEP; }
	inline int getBasicAttackHitCount() { return basicAttackHitCount; }
	inline float getBasicAttackMultiplier(int index) { return basicMultiplier[index]; }
	inline float getBasicAttackReduction() { return basicAttackReduction; }

	// Skill parameters
	inline float getSkillTrajectoryMultiplier() const { return gepard_SkillTrajectoryTable.Get(); }
	inline float getSkillAdditionalDamageTrajectoryMultiplier() const { return gepard_SkillAdditionalDamageTrajectoryTable.Get(); }
	inline float getSkillEP() { return skillEP; }
	inline int getSkillHitCount() { return skillHitCount; }
	inline float getSkillMultiplier(int index) { return skillMultiplier[index]; }
	inline float getSkillReduction() { return skillReduction; }

	// Ult parameters
	inline float getUltDefenseTrajectoryMultiplier() const { return gepard_UltDefenseTrajectoryTable.Get(); }
	inline float getUltDefenseValueTrajectoryMultiplier() const { return gepard_UltDefenseValueTrajectoryTable.Get(); }
	inline float getUltEP() { return ultEP; }
	inline int getUltShieldDuration() { return ultShieldDuration; }

	// Gift parameters
	inline float getFollowUpTrajectoryMultiplier() const { return gepard_GiftTrajectoryTable.Get(); }
	inline float getGiftForDeathIfActiveValue() { return giftForDeathIfActiveValue; }
	inline int getGiftForDeathIfActiveDuration() { return giftForDeathIfActiveDuration; }

	// Additional ability parameters
	inline int getSkillDebuffDuration() { return skillDebuffDuration; }
	inline float getSkillBaseHitRate() { return skillBaseHitRate; }
	inline float getAdditional1() { return additional1; }
	inline float getAdditional3() { return additional3; }

private:
//Basic attack parameters
	// trajectory multiplier parameters
	TrajectoryTable gepard_BasicTrajectoryTable;
	// buff parameters

	// gained EP parameters
	const float basicAttackEP = 20.0f;

	// hit count parameters
	const int basicAttackHitCount = 2;
	std::vector<float> basicMultiplier = { 0.50f, 0.50f };

	// reduced toughness parameters
	const float basicAttackReduction = 20.0f;

	// others parameters

//Skill parameters
	// trajectory multiplier parameters
	TrajectoryTable gepard_SkillTrajectoryTable;
	TrajectoryTable gepard_SkillAdditionalDamageTrajectoryTable;
	// buff parameters
	const int skillDebuffDuration = 1;
	//character charge stack

	// gained EP parameters
	const float skillEP = 30.0f;

	// hit count parameters
	const int skillHitCount = 3;
	std::vector<float> skillMultiplier = { 0.15f, 0.35f, 0.50f };

	// reduced toughness parameters
	const float skillReduction = 30.0f;

	// others parameters
	const float skillBaseHitRate = 0.65f;
//Ult parameters
	// trajectory multiplier parameters
	TrajectoryTable gepard_UltDefenseTrajectoryTable;
	TrajectoryTable gepard_UltDefenseValueTrajectoryTable;
	// buff parameters
	const int ultShieldDuration = 3;
	// character charge stack

	// gained EP parameters
	const float ultEP = 5.0f;

	// hit count parameters

	// reduced toughness parameters

	// others parameters

//Gift parameters
	// trajectory multiplier parameters
	TrajectoryTable gepard_GiftTrajectoryTable;
	// buff parameters
	const float giftForDeathIfActiveValue = 0.25f;
	const int giftForDeathIfActiveDuration = 1;
	// character charge stack

	// gained EP parameters

	// hit count parameters

	// reduced toughness parameters

	// others parameters

// additional ability parameters
	// additional1
	const float additional1 = 0.35f;
	// additional2
	
	// additional3
	const float additional3 = 0.35;
	// others parameters
};

/*
GepardTables contains all the trajectory tables related to the character Gepard's parameter.
Tables: 
	Gepard_BasicTrajectoryTable                  軌跡: 通常攻撃 攻撃力参照％
	Gepard_SkillTrajectoryTable                  軌跡: スキル 攻撃力参照％
	Gepard_SkillAdditionalDamageTrajectoryTable  軌跡: スキル 追加ダメージ倍率
	Gepard_UltDefenseTrajectoryTable             軌跡: 必殺技 シールド防御力参照％
	Gepard_UltDefenseValueTrajectoryTable        軌跡: 必殺技 シールド固定値
	Gepard_GiftTrajectoryTable                   軌跡: 天賦 復活時回復量 最大HP参照％


通常攻撃:
詳細: 指定した敵単体に攻撃力【Gepard_BasicTrajectoryTable】%分の
	　氷属性ダメージを与え、
	-----テーブル-----
	Gepard_BasicTrajectoryTable                  軌跡: 通常攻撃 攻撃力参照％v 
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
	int skillDebuffDuration                    スキル 凍結持続時間

	-----チャージスタック-----
    
	-----EP獲得量-----
	float skillEP                               スキル 獲得EP

	-----命中回数-----
	int skillHitCount                           スキル 命中回数
    
	-----靭性削り量-----
	float skillReduction                        スキル 靭性削り
    
	-----その他-----
	float skillBaseHitRate                     スキル 基礎効果命中率

必殺技パラメータ:
	-----バフパラメータ-----
	int ultShieldDuration                      必殺技 シールド持続時間

	-----チャージスタック-----
    
	-----EP獲得量-----
	float ultEP                                 必殺技 獲得EP

	-----命中回数-----
    
	-----靭性削り量-----
    
	-----その他-----

天賦パラメータ:
	-----バフパラメータ-----
	float giftForDeathIfActiveValue             天賦 復活時の追加回復率
	int giftForDeathIfActiveDuration            天賦 復活効果持続時間

	-----チャージスタック-----
    
	-----EP獲得量-----

	-----命中回数-----
    
	-----靭性削り量-----
    
	-----その他-----
  

追加能力1:
	float additional1                           追加能力1 ヘイト上昇率
追加能力2:
    
追加能力3:
	float additional3                           追加能力3 防御力参照の攻撃力固定値倍率
*/
