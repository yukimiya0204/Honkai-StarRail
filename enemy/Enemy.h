#pragma once

#include <string>
#include <vector>


#include "../common/Element.h"
#include "../common/DoTCalc.h"
#include "../battle/BattleContext.h"


class Character;


class Enemy{
public:
    Enemy();
    virtual ~Enemy();
    Unit_ID id;
    Unit_ID enemy_id;

    std::string name;

    Status      status;
    std::vector<BuffEntry> buffs;

    //==== 弱点 ====
    Element     weakList[ELEMENT_MAX];
    int         weakCount;

    //======靭性======
    bool        isToughnessBreak() const;
    bool        isFirstToughnessBreak() const;
    void        reduceToughness(float amount, Element attackElem, int id);
    void        resetToughness();
    void        resetFirstToughness();

    //=======ダメージ・回復=======
    virtual void    takeDamage(int dmg, Element attackElem, int id, float reduce,
                     std::string type,
                     std::vector<Character*>& party, std::vector<Enemy*>& enemies);
    void        takeDebuff(int dmg, Element element);
    bool        isAlive()  const;

    //===========ステータス取得============
    const Status& getStatus() const;
    void Status_Atk_calc(bool isGame); // ステータス管理：攻撃力（バフ）計算
    void Status_Def_calc(bool isGame); // ステータス管理：防御力（バフ）計算
    void Status_Hp_calc(bool isGame);  // ステータス管理：HP（バフ/増加）計算
    void Status_Spd_calc(bool isGame); // ステータス管理：速度（バフ）計算

    //==============行動==============
    virtual void act(std::vector<Character*>& party, std::vector<Enemy*>& enemies) {};
    void onAttack(Character& target, std::vector<Enemy*>& enemies, std::vector<Character*>& party, int select) {};
    virtual void followUp(Character& target, std::vector<Character*>& party, std::vector<Enemy*>& enemies, int select) {};
    virtual void IfKilledEnemy(std::vector<Character*>& party, std::vector<Enemy*>& enemies) {};
    //=============バフ・デバフ処理==========
    void addBuff(BuffEntry buff);
    void addSustainDebuff(BuffType debuff, int id, int duration);
    void tickBuffs(const BattleContext& ctx);
    void tickBuffsOwnTurn();
    void applyBuffEffect(const BuffEntry& buff);
    void removeBuffEffect(const BuffEntry& buff);
    void removeBuffByBuffId(BuffId buffid);
    void tickDebuffs(const BattleContext& ctx);
    bool isFrozen() const;
    bool isImprisoned() const;
    void tickSkillDebuffs(const BattleContext& ctx, const BuffEntry& buff);
    //=============デバック==================
    void        printStatus() const;

protected:
        //靭性破壊フラグ
    bool        toughnessBreak;
    bool        firstToughnessBreak;
    int         countId;
};
