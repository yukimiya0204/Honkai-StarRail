#pragma once

#include "type/Types.h"
#include "type/Element.h"
#include "../character/Status.h"
#include "../battle/BattleContext.h"


class Base{
public:

    Base();
    ~Base();

    Status status;
    std::vector<BuffEntry> buffs;

    //ダメージ・回復
    void heal(int amount);
    //生死判定
    bool isAlive();

    //バフ後のステータス再計算
    void Status_Atk_calc(bool isGame); // ステータス管理：攻撃力（バフ）計算
    void Status_Def_calc(bool isGame); // ステータス管理：防御力（バフ）計算
    void Status_Hp_calc(bool isGame);  // ステータス管理：HP（バフ/増加）計算

    //バフ・デバフ管理
    void addBuff(BuffEntry buff);
    void tickBuffs(BattleContext& ctx);          //ターン開始バフ
    void tickBuffsOwnTurn();                    //ターン終了バフ
    void applyBuffEffect(const BuffEntry& buff);
    void removeBuffEffect(const BuffEntry& buff);
    
    //探す
     bool isBuffActive(BuffId buffid) const;
    bool hasBuffStack(BuffId buffid) const;
    bool searchBuffToCharacter(BuffId buffid, const Character& character) const;
    BuffEntry& getBuff(BuffId buffid);
    BuffEntry* searchBuff(BuffId buffid, Enemy* target);
    //削除
    void removeBuffByBuffId(BuffId buffid);
    void removeBuffByEnemySourceId(CharacterId id, Unit_ID enemy_id)
    //

};

