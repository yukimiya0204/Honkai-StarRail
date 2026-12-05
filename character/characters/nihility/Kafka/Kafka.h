#pragma once
#include <vector>
#include <string>
#include "..\..\..\Character.h"
#include "..\..\..\..\battle\calcs\damageCalcs\charactersCalc\nihility\Kafka\KafkaDamageCalc.h"

class Enemy;
class Lightcone;
class BattleContext;
//@class : Kafka :
//
//@class : detail
// @@
//
//@class public
// @func : applyFollowUp
// @func : applySkillDoTDebuff
// @func : applyUlt
// @func : applyUltDoTDebuff
// @func : applyUltDoT
// @func : applyFollowUpDoTDebuff
// @func : applyAdditional1
// @func : applyAdditional2
// @func : applyAdditional3GiftStackRefresh
// @func : applyAdditional3

class Kafka : public Character{
public:
    Kafka();
    ~Kafka() override;
    KafkaDamageCalc mDamageCalc;

    //純粋仮想関数
    void useBasicAttack(Enemy& target, int select) override;
    void useSkill(Enemy& target, int select) override;
    void useSkillToCharacter(Character& target, int select) override;
    void useUltimate(Enemy& target, int select) override;
    void useUltimateToCharacter(Character& target, int select) override;
    
    //web.cppで記述
    void onBattleStart() override;
    void onAlive() override;
    void onDead() override;    
    void onTurnStart() override;
    void onMyTurnStart() override;
    void onMyTurnEnd(std::vector<Enemy*>& targets, int select) override;
    void onTurnEnd(std::vector<Enemy*>& targets, int select) override;
    //characters　cppに記述する処理  
    //whatever this character attack to enemies
	void onInspectEnemy(Enemy& target, Character& source, int select) override;
	void onOwnInspectEnemy(Enemy& target, int select) override;
	void onInspectEnemyEnd(Enemy& target, Character& source, int select) override;
	void onOwnInspectEnemyEnd(Enemy& target, int select) override;

    void onAttack(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnAttack(std::vector<Enemy*>& targets, int select) override;
    void onAttackEnd(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnAttackEnd(std::vector<Enemy*>& targets, int select) override;
    //basic attack to enemies
    void onBasicAttackStart(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnBasicAttackStart(std::vector<Enemy*>& targets, int select) override;
    void onBasicAttackEnd(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnBasicAttackEnd(std::vector<Enemy*>& targets, int select) override;
    //skill attack to enemies  
    void onSkillStart(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnSkillStart(std::vector<Enemy*>& targets, int select) override;
    void onSkillEnd(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnSkillEnd(std::vector<Enemy*>& targets, int select) override;
    //skill to character
    void onSkillToCharacterStart(std::vector<Character*>& targets, Character& source, int select) override;
    void onOwnSkillToCharacterStart(std::vector<Character*>& targets, int select) override;
    void onSkillToCharacterEnd(std::vector<Character*>& targets, Character& source, int select) override;
    void onOwnSkillToCharacterEnd(std::vector<Character*>& targets, int select) override;
    //ultimate attack to enemies
    void onUltimateStart(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnUltimateStart(std::vector<Enemy*>& targets, int select) override;
    void onUltimateEnd(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnUltimateEnd(std::vector<Enemy*>& targets, int select) override;
    //ultimate to character
    void onUltimateToCharacterStart(std::vector<Character*>& targets, Character& source, int select) override;
    void onOwnUltimateToCharacterStart(std::vector<Character*>& targets, int select) override;
    void onUltimateToCharacterEnd(std::vector<Character*>& targets, Character& source, int select) override;
    void onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, int select) override;
    //follow up to enemies
    void onFollowUpAttack(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnFollowUpAttack(std::vector<Enemy*>& targets, int select) override;
    void onFollowUpAttackEnd(std::vector<Enemy*>& targets, Character& source, int select) override;
    void onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, int select) override;
    //crit hit
    void onCriticalHit(Enemy& target, Character& source) override;
    void onOwnCriticalHit(Enemy& target) override;
    //heal to character 
    void onHealStart(std::vector<Character*>& targets, Character& source, int select) override;
    void onHealEnd(std::vector<Character*>& targets, Character& source, int select) override;
    //healed by character
    void onHealedStart(Character& source, std::vector<Character*>& targets, int select) override;
    void onHealedEnd(Character& source, std::vector<Character*>& targets, int select) override;
    //stare from outsider
    void onOutSiderHealStart(Character& source, std::vector<Character*>& targets, int select) override;
    void onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, int select) override;

    void onTakeDamaged(Enemy& target, int select) override;
    //敵のtakeDamageの中に記述する処理
    void onEnemyKilled(Enemy& target, int select) override;

    void applyFollowUp(Enemy& target, int select);

private:
    KafkaTables mTable;

    float applySkillDoTDebuff(Enemy& target, const std::string& type);
    float applyUlt(Enemy& target);
    void applyUltDoTDebuff(Enemy& target);
    float applyUltDoT(Enemy& target);
    void applyFollowUpDoTDebuff(Enemy& target);

    void applyAdditional1();
    void applyAdditional2(Enemy& target);
    void applyAdditional3GiftStackRefresh();
    void applyAdditional3(Enemy& target);
    
    int giftMaxStack;
    int giftCurrentStack;

};

/*
通常攻撃　雷属性ダメージを敵単体に与える
戦闘スキル　指定した敵単体と連接する敵2体または1体に雷属性ダメージを与える
    指定した敵単体または隣接する敵が持続ダメージデバフを持っているとき、
    その全持続ダメージ系デバフを発動させる。
必殺技
    敵全体にカフカの雷属性ダメージを与える。
    基礎確率で攻撃を受けた敵を感電状態にする。２ターン持続する。
    付与された持続ダメージ系デバフを即座に発動させる。
天賦
    カフカ以外の味方が敵に攻撃をしたときに追加攻撃をする。
    メインターゲットに対して追加攻撃を行う。
    基礎確率で必殺技の感電状態にする。２ターン持続する。
    天賦の発動回数は最大２回で、カフカのターン終了時に１回回復する。

通常攻撃関数
戦闘スキル関数
    攻撃した1体に対して持続ダメージ系デバフを発動させる関数（引数にメインか隣接かを指定string）
必殺技関数
    基礎確率で感電状態にする関数（２ターン持続）
    付与された持続ダメージ系デバフを即座に発動させる関数
    （Enemy.cppのデバフのところにカフカデバフ専用のダメージ計算を置く）
天賦関数
    カフカ以外の味方が敵に攻撃をしたときにメインターゲットに対して追加攻撃をする関数
    （必殺技の感電状態の付与を考慮する）
    ターン終了時に追加攻撃の発動回数を回復する関数(onMyTurnEnd関数)
*/