#pragma once

#include <string>
#include <vector>


#include "../lightcone/LightCone.h"

class BattleContext;
class Enemy;

class Character{
public:
    Unit_ID id;
    std::string name;
    Element     element;
    Path        path;
    bool        isCharacter;
    Status      status;
    
    LightCone* lightCone;
    std::vector<BuffEntry> buffs;
    //コンストラクタ・デストラクタ
    Character();
    virtual ~Character();
    //ダメージ・回復
    void heal(int amount);
    /*
    //行動値計算・EP管理
    int   addActionPoint();
    float getAV()       const;
*/
    void gainEP(float amount);
    bool canUseUltimate()   const;
    void consumeEP();
    bool oneMore;
    bool isAdditionalTurn;
    int  remainingExtraTurn;  //追加ターンのストック数

    void takeDebuff(int dmg, Element element);
    //生死判定
    bool isAlive();
    //バフ後のステータス再計算
    void Status_Atk_calc(bool isGame); // ステータス管理：攻撃力（バフ）計算
    void Status_Def_calc(bool isGame); // ステータス管理：防御力（バフ）計算
    void Status_Hp_calc(bool isGame);  // ステータス管理：HP（バフ/増加）計算
    void Status_Spd_calc(bool isGame); // ステータス管理：速度（バフ）計算
    //バフ管理
    void addBuff(BuffEntry buff);
    void tickBuffs(const BattleContext& ctx);          //ターン開始バフ
    void tickBuffsOwnTurn();   //ターン終了バフ
    void applyBuffEffect(const BuffEntry& buff);
    void removeBuffEffect(const BuffEntry& buff);
    //デバフ管理
    void tickDebuffs(const BattleContext& ctx) ;   // DoT処理
    void tickSkillDebuffs(const BattleContext& ctx, const BuffEntry& buff) ;
    bool isFrozen()      const;
    bool isImprisoned()  const;
    
    // Character.h
    //void removeBuffByTypeAndSource(BuffType type, Unit_ID sourceId);
    void removeBuffByBuffId(BuffId buffid);
    //デバック
    void printStatus();
    void printfBuffs();
    //光円錐装備 
    void equipLightCone(LightCone* lc);
    //純粋仮想関数
    virtual void useBasicAttack(Enemy& target, std::vector<Enemy*>& enemies,  std::vector<Character*>& party, int select) = 0;
    virtual void useSkill(Enemy& target, std::vector<Enemy*>& enemies, std::vector<Character*>& party, int select) = 0;
    virtual void useUltimate(Enemy& target, std::vector<Enemy*>& enemies,  std::vector<Character*>& party, int select) = 0;
    virtual void onTurnStart(Enemy& target, std::vector<Enemy*>& enemies,  std::vector<Character*>& party, int select) = 0;
    virtual void onTurnEnd(std::vector<Enemy*>& targets, std::vector<Enemy*>& enemies, std::vector<Character*>& party, int select) = 0;

    virtual void takeDamage(int dmg, Element element) = 0;

};