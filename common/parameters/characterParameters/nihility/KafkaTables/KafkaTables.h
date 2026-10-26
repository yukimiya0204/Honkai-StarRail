#pragma once

#include "../../../CharacterTable.h"

class KafkaTables : public CharacterTable {
public:
	KafkaTables();
	~KafkaTables();
	void Inititalize(Status* status) override;

	TrajectoryTable Kafka_BasicTrajectoryTable;
	TrajectoryTable Kafka_SkillTrajectoryTable;
	TrajectoryTable Kafka_SkillAdjacentTrajectoryTable;
	TrajectoryTable Kafka_SkillDoTTrajectoryTable;
	TrajectoryTable Kafka_SkillDoTAdjacentTrajectoryTable;
	TrajectoryTable Kafka_UltTrajectoryTable;
	TrajectoryTable Kafka_UltDoTQuickDebuffTrajectoryTable;
	TrajectoryTable Kafka_UltDoTDebuffTrajectoryTable;
	TrajectoryTable Kafka_GiftTrajectoryTable;

	// Basic attack parameters
	inline float getBasicAttackEP() { return basicAttackEP; }
	inline int getBasicAttackHitCount() { return BasicAttackHitCount; }
	inline float getBasicAttackReduction() { return basicAttackReduction; }

	// Skill parameters
	inline float getSkillEP() { return skillEP; }
	inline int getSkillHitCount() { return SkillHitCount; }
	inline float getSkillReduction() { return skillReduction; }

	// Ult parameters
	inline int getUltDoTDebuffDuration() { return ultDoTDebuffDuration; }
	inline float getUltEP() { return ultEP; }
	inline float getUltReduction() { return ultReduction; }
	inline float getUltBaseRate() { return ultBaseRate; }

	// Gift parameters
	inline int getFollowUpDoTDebuffDuration() { return followUpDoTDebuffDuration; }
	inline int getGiftMaxHitCount() { return GiftMaxHitCount; }
	inline float getFollowUpEP() { return followUpEP; }
	inline int getFollowUpHitCount() { return FollowUpHitCount; }
	inline float getFollowUpReduction() { return followUpReduction; }
	inline float getGiftBaseRate() { return giftBaseRate; }

	// Additional ability parameters
	// Additional ability 1
	inline float getAdditional1Thershold() { return additional1Thershold; }
	inline float getAdditional1BValue() { return additional1BValue; }
	// Additional ability 2
	inline float getAdditional2EP() { return additional2EP; }
	// Additional ability 3
	inline int getAdditional3RefreshValue() { return additional3RefreshValue; }
	inline float getAdditional3QuickDebuff() { return additional3QuickDebuff; }

private:
//Basic attack parameters
	// buff parameters

	// gained EP parameters
	const float basicAttackEP = 20.0f;

	// hit count parameters
	const int BasicAttackHitCount = 2;

	// reduced toughness parameters
	const float basicAttackReduction = 10.0f;

	// others parameters

//Skill parameters
	// buff parameters

	//character charge stack

	// gained EP parameters
	const float skillEP = 30.0f;

	// hit count parameters
	const int SkillHitCount = 3;

	// reduced toughness parameters
	const float skillReduction = 20.0f;

	// others parameters

//Ult parameters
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
	// buff parameters
	const int followUpDoTDebuffDuration = 2;

	// character charge stack
	const int GiftMaxHitCount = 2;

	// gained EP parameters
	const float followUpEP = 10.0f;

	// hit count parameters
	const int FollowUpHitCount = 6;

	// reduced toughness parameters
	const float followUpReduction = 10.0f;

	// others parameters
	const float giftBaseRate = 1.0f;

// additional ability parameters
	// additional1
	const float additional1Thershold = 0.75f;
	const float additional1BValue = 1.0f;
	// additional2
	const float additional2EP = 5.0f;
	// additional3
	const int additional3RefreshValue = 1;
	const float additional3QuickDebuff = 0.80f;
	// others parameters
};

/*
KafkaTables contains all the trajectory tables related to the character Kafka's parameter.
Tables: 
	Kafka_BasicTrajectoryTable                   軌跡: 通常攻撃 攻撃力参照％
	Kafka_SkillTrajectoryTable                   軌跡: 戦闘スキル メインターゲット攻撃力参照％
	Kafka_SkillAdjacentTrajectoryTable           軌跡: 戦闘スキル 隣接ターゲット攻撃力参照％
	Kafka_SkillDoTTrajectoryTable                軌跡: 戦闘スキル メインターゲット即時持続ダメージ倍率
	Kafka_SkillDoTAdjacentTrajectoryTable        軌跡: 戦闘スキル 隣接ターゲット即時持続ダメージ倍率
	Kafka_UltTrajectoryTable                     軌跡: 必殺技 攻撃力参照％
	Kafka_UltDoTQuickDebuffTrajectoryTable       軌跡: 必殺技 感電付与時の即時持続ダメージ倍率
	Kafka_UltDoTDebuffTrajectoryTable            軌跡: 必殺技 感電持続ダメージ倍率
	Kafka_GiftTrajectoryTable                    軌跡: 天賦 追加攻撃 攻撃力参照％


通常攻撃パラメータ:
	-----バフパラメータ-----

	-----チャージスタック-----
    
	-----EP獲得量-----
	float basicAttackEP                         通常攻撃 獲得EP

	-----命中回数-----
	int BasicAttackHitCount                     通常攻撃 命中回数
    
	-----靭性削り量-----
	float basicAttackReduction                  通常攻撃 靭性削り
    
	-----その他-----

スキルパラメータ:
	-----バフパラメータ-----

	-----チャージスタック-----
    
	-----EP獲得量-----
	float skillEP                               スキル 獲得EP

	-----命中回数-----
	int SkillHitCount                           スキル 命中回数
    
	-----靭性削り量-----
	float skillReduction                        スキル 靭性削り
    
	-----その他-----

必殺技パラメータ:
	-----バフパラメータ-----
	int ultDoTDebuffDuration                    必殺技 感電デバフ継続ターン

	-----チャージスタック-----
    
	-----EP獲得量-----
	float ultEP                                 必殺技 獲得EP

	-----命中回数-----
    
	-----靭性削り量-----
	float ultReduction                          必殺技 靭性削り
    
	-----その他-----
	float ultBaseRate                           必殺技 感電付与基礎確率

天賦パラメータ:
	-----バフパラメータ-----
	int followUpDoTDebuffDuration               天賦 追加攻撃で付与する感電デバフ継続ターン

	-----チャージスタック-----
	int GiftMaxHitCount                         天賦 追加攻撃 発動に必要なチャージ数
    
	-----EP獲得量-----
	float followUpEP                            天賦 追加攻撃 獲得EP

	-----命中回数-----
	int FollowUpHitCount                        天賦 追加攻撃 命中回数
    
	-----靭性削り量-----
	float followUpReduction                     天賦 追加攻撃 靭性削り
    
	-----その他-----
	float giftBaseRate                          天賦 追加攻撃の基礎確率
  

追加能力1:
	float additional1Thershold                  追加能力1 バフ発動に必要な効果命中の閾値
	float additional1BValue                     追加能力1 バフ 攻撃力上昇率
追加能力2:
	float additional2EP                         追加能力2 感電状態の敵に対する発動時の獲得EP
追加能力3:
	int additional3RefreshValue                 追加能力3 天賦チャージ回復量
	float additional3QuickDebuff                追加能力3 即時持続ダメージ倍率
*/
