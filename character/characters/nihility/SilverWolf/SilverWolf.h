#pragma once 

#include <vector>
#include <string>

#include "..\..\..\Character.h"
#include "..\..\..\..\battle\calcs\damageCalcs\charactersCalc\nihility\SilverWolf\SilverWolfDamageCalc.h"

class Enemy;
class BattleContext;

//@class : SilverWolf :
//
//@class : detail
// @@
//
//@class public
// @func : applySkill
// @func : selectCharactersElement
// @func : getElementFromBuffId
// @func : getElementToBuffId
// @func : isElementDebuffApplied
// @func : removeAppliedElementDebuff
// @func : applyElementDebuff
// @func : applySkillElementResDebuff
// @func : applySkillAllElementResDebuff
// @func : applyUltDefDownDebuff
// @func : applyGift
// @func : applyGiftAtkDownDebuff
// @func : applyGiftDefDownDebuff
// @func : applyGiftSpdDownDebuff
// @func : applyAdditional1
// @func : applyAdditional3

class SilverWolf : public Character
{
public: 

    SilverWolf();
    ~SilverWolf() override;
    SilverWolfDamageCalc mDamageCalc;
        
    //純粋仮想関数
    void useBasicAttack(Enemy& target, BattleContext& ctx, int select) override;
    void useSkill(Enemy& target, BattleContext& ctx, int select) override;
    void useSkillToCharacter(Character& target, BattleContext& ctx, int select) override;
    void useUltimate(Enemy& target, BattleContext& ctx, int select) override;
    void useUltimateToCharacter(Character& target, BattleContext& ctx, int select) override;
    
    //web.cppで記述
    void onBattleStart(BattleContext& ctx) override;
    void onAlive(BattleContext& ctx) override;
    void onDead(BattleContext& ctx) override;    
    void onTurnStart(BattleContext& ctx) override;
    void onMyTurnStart(BattleContext& ctx) override;
    void onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //characters　cppに記述する処理  
    //whatever this character attack to enemies
	void onInspectEnemy(Enemy& target, Character& source, BattleContext& ctx, int select) override;
	void onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select) override;
	void onInspectEnemyEnd(Enemy& target, Character& source, BattleContext& ctx, int select) override;
	void onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select) override;

    void onAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //basic attack to enemies
    void onBasicAttackStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onBasicAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //skill attack to enemies  
    void onSkillStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onSkillEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //skill to character
    void onSkillToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onSkillToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    //ultimate attack to enemies
    void onUltimateStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onUltimateEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //ultimate to character
    void onUltimateToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onUltimateToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    //follow up to enemies
    void onFollowUpAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    void onFollowUpAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) override;
    //crit hit
    void onCriticalHit(Enemy& target, Character& source, BattleContext& ctx) override;
    void onOwnCriticalHit(Enemy& target, BattleContext& ctx) override;
    //heal to character 
    void onHealStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) override;
    void onHealEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select) override;
    //healed by character
    void onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    //stare from outsider
    void onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select) override;
    void onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select) override;

    void onTakeDamaged(Enemy& target, BattleContext& ctx, int select) override;
    //敵のtakeDamageの中に記述する処理
    void onEnemyKilled(Enemy& target, BattleContext& ctx, int select) override;
    void takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, BattleContext& ctx, Element element) override;


private:
    SilverWolfTables mTable;

    void applySkill(Enemy& target, BattleContext& ctx);
    Element selectCharactersElement(std::vector<Character*>& party);
    Element getElementFromBuffId(BuffId buffId);
    BuffId getElementToBuffId(Element element);
    bool isElementDebuffApplied(Enemy* target);
    void removeAppliedElementDebuff(Enemy& target, BuffId element);
    void applyElementDebuff(Enemy& target, BattleContext& ctx, Element element);
    void applySkillElementResDebuff(Enemy& target, BattleContext& ctx, Element element);
    void applySkillAllElementResDebuff(Enemy& target, BattleContext& ctx);

    void applyUltDefDownDebuff(Enemy& target, BattleContext& ctx);


    void applyGift(Enemy& target, BattleContext& ctx);
    void applyGiftAtkDownDebuff(Enemy& target, BattleContext& ctx);
    void applyGiftDefDownDebuff(Enemy& target, BattleContext& ctx);
    void applyGiftSpdDownDebuff(Enemy& target, BattleContext& ctx);
    void applyAdditional1(Enemy& target, BattleContext& ctx);
    void applyAdditional3();
    
    BuffId appliedElement;

    typedef enum
    {
        DEBUFF_GIFT_ATK_DOWN,
        DEBUFF_GIFT_DEF_DOWN,
        DEBUFF_GIFT_SPD_DOWN
    }DEBUFF_GIFT_TYPE;
       
};

//メモ
/*
天賦の追加攻撃の判定が味方全員か本人だけか
天賦の能力がすべてスキルのバフ依存なるか確認する
*/



/*
ファイル内のYanqingをSilverWolfに変更
useBasicAttack関数
    敵単体にBasicAttackTrajctoryTable()のダメージを与える。
useSkill関数
    敵単体に攻撃する。弱点埋め込みを発動する。パーティの1枠目のキャラの属性を優先的に埋め込む。
    その弱点を敵が有するときは何も発動しない
    弱点を有しないときは弱点を埋め込み、デバフを発動させる。

    1体の敵に対して、銀郎が埋め込める弱点は１つまでである。100％の基礎確率で全属性耐性ダウンデバフ。
必要な関数:
    useSkill関数
    味方の属性を読み、その中から一つ選択する関数。
    選択した弱点を敵に対して適応させる関数（このとき敵がその弱点を持つか持たないかで分岐）
    ・もし銀郎が弱点埋め込みをしていた時
        その弱点を取り除き、新しい弱点を埋め込む。
            その弱点を有しないとき
                弱点属性の属性耐性デバフを付与する関数
    弱点埋め込みをしていないとき
        その弱点を埋め込む。
            その弱点を有しないとき
                弱点属性のデバフ
useUltimate関数
    基礎確率で指定した敵単体にデバフを適用する関数
天賦関数一覧
・（攻撃した後に）基礎確率で対象にランダムなデバフを埋め込む関数。３通り。３ターン継続
    ・攻撃力デバフ関数
    ・防御力デバフ関数
    ・速度デバフ関数
追加能力１　天賦の継続ターンが４ターンになる    
        　　敵が弱点撃破されたときも天賦発動
追加能力２　戦闘スキルの敵に埋め込む弱点の継続時間が+1ターン
追加能力３　（戦闘スキル時）デバフの個数を数えて、デバフの％を挙げる
            
*/