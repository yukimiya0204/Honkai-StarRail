#pragma once

#include <vector>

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
	inline int getBasicAttackHitCount() { return basicAttackHitCount; }
	inline float getBasicAttackReduction() { return basicAttackReduction; }

	// Skill parameters
	inline float getSkillEP() { return skillEP; }
	inline int getSkillHitCount() { return skillHitCount; }
	inline float getSkillReduction() { return skillReduction; }

	// Ult parameters
	inline int getUltDoTDebuffDuration() { return ultDoTDebuffDuration; }
	inline float getUltEP() { return ultEP; }
	inline float getUltReduction() { return ultReduction; }
	inline float getUltBaseRate() { return ultBaseRate; }

	// Gift parameters
	inline int getFollowUpDoTDebuffDuration() { return followUpDoTDebuffDuration; }
	inline int getGiftMaxStack() { return giftMaxStack; }
	inline int getGiftCurrentStack() { return giftCurrentStack; }
	inline int getGiftRefreshStack() { return giftRefreshStack; }
	inline float getFollowUpEP() { return followUpEP; }
	inline int getFollowUpHitCount() { return followUpHitCount; }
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
Tables: 
	Kafka_BasicTrajectoryTable                   軌跡: |通常攻撃| 	・指定した敵単体に攻撃力参照【X%】分の雷属性ダメージを与える
	Kafka_SkillTrajectoryTable                   軌跡: |戦闘スキル| ・指定した敵単体に攻撃力参照【X%】分の雷属性ダメージを与える
	Kafka_SkillAdjacentTrajectoryTable           軌跡: |戦闘スキル| ・隣接する敵に攻撃力参照【X%】分の雷属性ダメージを与える
	Kafka_SkillDoTTrajectoryTable                軌跡: |戦闘スキル| ・指定した敵単体が持続ダメージ系デバフを持つとき、
																　 付与された全ての持続系ダメージ系デバフの本来のダメージの【X%】分を発生させる
	Kafka_SkillDoTAdjacentTrajectoryTable        軌跡: |戦闘スキル| ・隣接する敵が持続ダメージ系デバフを持つとき、
																　 付与された全ての持続系ダメージ系デバフの本来のダメージの【X%】分を発生させる
	Kafka_UltTrajectoryTable                     軌跡: |必殺技| 	・敵全体に攻撃力参照【X%】分の雷属性ダメージを与える
	Kafka_UltDoTQuickDebuffTrajectoryTable       軌跡: |必殺技| 	・攻撃を受けた敵単体が持続ダメージ系デバフを持つとき、
													               付与された全ての持続系ダメージ系デバフの本来のダメージの【X%】分を発生させる
	Kafka_UltDoTDebuffTrajectoryTable            軌跡: |必殺技|     ・基礎確率【ultBaseRate%】によって感電状態が付与された敵は、
																   ターンが回ってくるたびに攻撃力参照【X%】分の雷属性ダメージを与える。
	Kafka_GiftTrajectoryTable                    軌跡: |天賦| 		・カフカ以外の味方が敵を攻撃したときに追加攻撃を行い、
																	攻撃力参照【X%】分の雷属性ダメージを与える


通常攻撃パラメータ:
	-----バフパラメータ-----

	-----チャージスタック-----
    
	-----EP獲得量-----
	float basicAttackEP                         通常攻撃を行ったとき、【basicAttackEP】分、EP回復する

	-----命中回数-----
	int basicAttackHitCount                     通常攻撃を行ったとき、【basicAttackHitCount】回だけダメージ計算する
    
	-----靭性削り量-----
	float basicAttackReduction                  通常攻撃を行ったとき、【basicAttackReduciton】分、靭性を削る
    
	-----その他-----

スキルパラメータ:
	-----バフパラメータ-----

	-----チャージスタック-----
    
	-----EP獲得量-----
	float skillEP                               戦闘スキルを行ったとき、【skillEP】分、EP回復する

	-----命中回数-----
	int skillHitCount                           戦闘スキルを行ったとき、【skillHitCount】回だけダメージ計算する
    
	-----靭性削り量-----
	float skillReduction                        戦闘スキルを行ったとき、【skillReduciton】分、靭性を削る
    
	-----その他-----

必殺技パラメータ:
	-----バフパラメータ-----
	int ultDoTDebuffDuration                    必殺技の感電デバフを基礎確率【ultBaseRate】分、で付与し、
	float ultBaseRate                           【ultDoTDebuffDuration】ターンだけ続く。

	-----チャージスタック-----
    
	-----EP獲得量-----
	float ultEP                                 必殺技を行ったとき、【ultEP】分、EP回復する

	-----命中回数-----
    
	-----靭性削り量-----
	float ultReduction                          必殺技を行ったとき、【ultReduction】だけ靭性を削る
    
	-----その他-----
	
天賦パラメータ:
	-----バフパラメータ-----
	int followUpDoTDebuffDuration               天賦 追加攻撃を受けた敵は、基礎確率【giftBaseRate】の確率で必殺技と同等の感電デバフを付与され、
	float giftBaseRate							【followUpDoTDebuffDuration】ターンだけ続く				

	-----チャージスタック-----
	int giftMaxStack                       		天賦 味方が攻撃したときに【】
	int giftCurrentStack
    int giftRefreshStack 						天賦 カフカのターン開始時に追加攻撃スタックを【giftRefreshStack】だけ回復する

	-----EP獲得量-----
	float followUpEP                            天賦 追加攻撃を行ったとき、【followUpEP】分、EPを回復する

	-----命中回数-----
	int followUpHitCount                        天賦 追加攻撃を行ったとき、【followUpHitCount】回だけダメージを計算する
    
	-----靭性削り量-----
	float followUpReduction                     天賦 追加攻撃を行ったとき、【followUpReduction】分、靭性を削る
    
	-----その他-----
	                          
  

追加能力1:
	float additional1Thershold                  追加能力1 任意の味方の効果命中が【additional1Thershold】以上の時、
	float additional1Value                     カフカはその味方の攻撃力を【additional1Value%】だけ増加させる
追加能力2:
	float additional2EP                         追加能力2 感電状態の敵が倒されたときに【additional2EP】分、EPを回復する
追加能力3:
	int additional3RefreshValue                 追加能力3 必殺技を発動した後、【giftCurrentStack】が
												【additional3RefreshValue】だけ回復する
	float additional3QuickDebuff                追加能力3 即時持続ダメージ倍率
*/
