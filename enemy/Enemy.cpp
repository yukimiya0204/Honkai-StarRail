#include <cstdio>
#include <vector>


#include "Enemy.h"

#include "../loader/JsonLoader.h"
#include "../battle/DamageCalc.h"


Enemy::Enemy()
    :id(0)
    ,name("")
    ,weakCount(0)
    ,toughnessBreak(false)
    ,firstToughnessBreak(false)
    {
        status = Status_init();

        for(int i = 0;i < ELEMENT_MAX; i++){
            weakList[i]  = ELEMENT_PHYSICAL;
        }
    }

    Enemy::~Enemy(){
        //何もしない
    }

    //靭性が破壊されているか
    bool Enemy::isToughnessBreak() const{
        return toughnessBreak;
    }

    bool Enemy::isFirstToughnessBreak() const{
        return firstToughnessBreak;
    }

    //靭性を削る
    void Enemy::reduceToughness(int amount, Element attackeElem, int id){
        //弱点属性かチェック
        bool isWeak = false;
        for(int i = 0; i < weakCount; i++){
            if(weakList[i] == attackeElem){
                isWeak = true;
                break;
            }
        }

        if(isWeak){
            status.Toughness -= amount;
            if(status.Toughness < 0) status.Toughness = 0;

            printf("[%s] 靭性 %d 減少 -> %d / %d\n",
                name.c_str(), amount,
                status.Toughness, status.MaxToughness);

            //靭性が0になったら靭性破壊
            if(status.Toughness == 0 && !toughnessBreak){
                toughnessBreak = true;
                firstToughnessBreak = true;
                printf("[%s] 靭性破壊!\n", name.c_str());
                int duration;
                switch(attackeElem){
                case ELEMENT_FIRE: duration = 2; addSustainDebuff(DEBUFF_BURN, id , duration); break;
                case ELEMENT_ICE: duration = 1; addSustainDebuff(DEBUFF_FREEZE, id, duration); break;
                case ELEMENT_LIGHTNING: duration = 2; addSustainDebuff(DEBUFF_SHOCK, id, duration); break;
                case ELEMENT_WIND: duration = 2; addSustainDebuff(DEBUFF_WINDSHEAR, id, duration); break;
                case ELEMENT_QUANTUM: duration = 2; addSustainDebuff(DEBUFF_ENTANGLE, id, duration); break;
                case ELEMENT_IMAGINARY: duration = 2; addSustainDebuff(DEBUFF_IMPRISMONMENT, id, duration); break;
                default: break;    
                }   
            }
        }
    }

    void Enemy::resetFirstToughness(){
        firstToughnessBreak = false;
        printf("[resetFirstToughness] 初めての弱点撃破をリセット");
    }
 

    void Enemy::resetToughness(){
        status.Toughness = status.MaxToughness;
        toughnessBreak = false;
        printf("[%s] 靭性回復\n", name.c_str());
    }

    //=======ダメージ・回復=======
    void Enemy::takeDamage(int dmg, Element attackElem, int id){
        printf("[finalDmg]受け取り : %d\n", dmg);
        if(dmg < 0) dmg = 0;

        status.CurrentHp -= dmg;
        Status_ClampHp(&status);
        //printf("[DEBUG] From takeDamage1\n");
        //靭性削りは靭性があるだけ
        //printf("[toughness]%d / %d\n",status.Toughness, status.MaxToughness);
        //printf("istouheness : %d", isToughnessBreak());
        if(!isToughnessBreak()){
             //靭性削り
              //printf("[DEBUG] From takeDamage2\n");
        reduceToughness(10, attackElem, id);
        }
       


        printf("[%s] %dダメージ -> HP %d / %d\n", 
            name.c_str(), dmg,
            status.CurrentHp, status.MaxHp);

    }

    void Enemy::takeDebuff(int dmg){
        printf("[finalDmg]受け取り : %d\n", dmg);
        if(dmg < 0) dmg = 0;

        status.CurrentHp -= dmg;
        Status_ClampHp(&status);
        
        printf("[%s] %dダメージ -> HP %d / %d\n", 
            name.c_str(), dmg,
            status.CurrentHp, status.MaxHp);

    } 

    //==========デバフ・バフ処理===========
    
    void Enemy::addBuff(BuffEntry buff){
    buffs.push_back(buff);
    }

    void Enemy::addSustainDebuff(BuffType debuff, int id, int duration){

        BuffEntry buff;
        buff.sourceId = id;   //自分自身の
        buff.type     = debuff;
        buff.either   = DEBUFF;
        buff.IsSkill   = false;
        buff.value    = 0.0f;
        buff.duration = duration;
        buff.stack   = 0;
        buff.durationType = DURATION_TYPE_TURN;        

        addBuff(buff);
    }


void Enemy::tickBuffs(const BattleContext& ctx){

    // まず全バフの効果を status から取り除く
    for(auto& buff : buffs){
        removeBuffEffect(buff);
    }

    tickDebuffs(ctx);//持続ダメージ

    // durationを減らして期限切れを削除
    for(auto& buff : buffs){
        buff.duration--;
    }

    buffs.erase(
        std::remove_if(buffs.begin(), buffs.end(),
            [](const BuffEntry& b){ return b.duration <= 0; }),
        buffs.end()
    );

    // 残ったバフの効果を再適用
    for(auto& buff : buffs){
        applyBuffEffect(buff);
    }
}

void Enemy::tickBuffsOwnTurn(){
     for(auto& buff : buffs){
        removeBuffEffect(buff);
    }

    // OWN_TURN タイプを全部削除
    buffs.erase(
        std::remove_if(buffs.begin(), buffs.end(),
            [](const BuffEntry& b){
                return b.durationType == DURATION_TYPE_OWN_TURN;
            }),
        buffs.end()
    );

    for(auto& buff : buffs){
        applyBuffEffect(buff);
    }
}

// バフ効果をstatusに適用
void Enemy::applyBuffEffect(const BuffEntry& buff){
    switch(buff.type){
        case BUFF_ATK_UP:
            status.AtkBoost += buff.value; break;
        case BUFF_BASIC_DMG_UP:
            status.Basic_DMG_Boost += buff.value; break;
        case BUFF_SKILL_DMG_UP:
            status.Skill_DMG_Boost += buff.value; break;
        case BUFF_ULT_DMG_UP:
            status.Ult_DMG_Boost += buff.value; break;
        case BUFF_DMG_ALL_UP:
            status.Basic_DMG_Boost += buff.value;
            status.Skill_DMG_Boost += buff.value;
            status.Ult_DMG_Boost += buff.value;
            break;
        // デバフ
        case DEBUFF_ATK_DOWN:
            status.AtkBoost -= buff.value; break;
        case DEBUFF_DEF_DOWN:
            status.DefBoost -= buff.value; break;
        case DEBUFF_SPD_DOWN:
            status.SpdBoost -= buff.value; break;
        case DEBUFF_CRIT_DONW:
            status.CritRate -= buff.value; break;
        case DEBUFF_CRITDMG_DONW:
            status.CritDmg -= buff.value; break;
        default: break;
    }
}

// バフ効果をstatusから取り除く
void Enemy::removeBuffEffect(const BuffEntry& buff){
    switch(buff.type){
        case BUFF_ATK_UP:
            status.AtkBoost -= buff.value; break;
        case BUFF_BASIC_DMG_UP:
            status.Basic_DMG_Boost -= buff.value; break;
        case BUFF_SKILL_DMG_UP:
            status.Skill_DMG_Boost -= buff.value; break;
        case BUFF_ULT_DMG_UP:
            status.Ult_DMG_Boost -= buff.value; break;
        case BUFF_DMG_ALL_UP:
            status.Basic_DMG_Boost -= buff.value;
            status.Skill_DMG_Boost -= buff.value;
            status.Ult_DMG_Boost -= buff.value;
            break;
        //デバフ
        case DEBUFF_ATK_DOWN:
            status.AtkBoost += buff.value; break;
        case DEBUFF_DEF_DOWN:
            status.DefBoost += buff.value; break;
        case DEBUFF_SPD_DOWN:
            status.SpdBoost += buff.value; break;
        case DEBUFF_CRIT_DONW:
            status.CritRate += buff.value; break;
        case DEBUFF_CRITDMG_DONW:
            status.CritDmg += buff.value; break;
        default: break;
    }
}
//同じバフを上書きする
void Enemy::removeBuffByBuffId(BuffId buffid, Unit_ID sourceId){

    // 同じtypeかつ同じsourceIdのバフだけ効果を除去
    for(auto& buff : buffs){
        if(buff.buffId == buffid && buff.sourceId == sourceId){
            removeBuffEffect(buff);
        }
    }

    // 同じtypeかつ同じsourceIdのバフだけ削除
    buffs.erase(
        std::remove_if(buffs.begin(), buffs.end(),
            [buffid, sourceId](const BuffEntry& b){
                return b.buffId == buffid && b.sourceId == sourceId;
            }),
        buffs.end()
    );
}
//--------------------------
//DoT処理 敵がうける処理
//-------------------------
void Enemy::tickDebuffs(const BattleContext& ctx){

    for(auto& buff : buffs){
        if(!buff.IsSkill){
            switch(buff.type){

                case DEBUFF_BURN:
                {
                    // sourceId からアタッカーのステータスを取得
                    Status* attackerStatus = ctx.getStatusById(buff.sourceId);
                    int dmg = CalcBurnDmg(attackerStatus, &status);
                    takeDebuff(dmg);
                    printf("[火傷] %s に %d ダメージ (残り%dターン)\n",//デバック用
                        name.c_str(), dmg, buff.duration);
                    break;
                }

                case DEBUFF_SHOCK:
                {     
                    // sourceId からアタッカーのステータスを取得
                    Status* attackerStatus = ctx.getStatusById(buff.sourceId);
                    int dmg = CalcShockDmg(attackerStatus, &status);
                    takeDebuff(dmg);
                    printf("[感電] %s に %d ダメージ (残り%dターン)\n",//デバック用
                        name.c_str(), dmg, buff.duration);
                    break;
                }

                case DEBUFF_WINDSHEAR:
                {
                    // sourceId からアタッカーのステータスを取得
                    Status* attackerStatus = ctx.getStatusById(buff.sourceId);
                    int dmg = CalcWindshearDmg(attackerStatus, &status, buff.stack);
                    takeDebuff(dmg);
                    printf("[風化] %s に %d ダメージ (残り%dターン)\n",
                        name.c_str(), dmg, buff.duration);
                    break;
                }

                default: break;
            }
        }else{
            tickSkillDebuffs(ctx);
        }
    }
}

bool Enemy::isFrozen() const {
    for(const auto& buff : buffs){
        if(buff.type == DEBUFF_FREEZE) return true;
    }
    return false;
}

bool Enemy::isImprisoned() const {
    for(const auto& buff : buffs){
        if(buff.type == DEBUFF_IMPRISMONMENT) return true;
    }
    return false;
}

void Enemy::tickSkillDebuffs(const BattleContext& ctx){
    for(auto& buff : buffs){
        switch(buff.buffId){

            case DEBUFFID_HIMEKO_ADDITIONAL1:
            {
                 Status* attackerStatus = ctx.getStatusById(buff.sourceId);
                int dmg = HimekoSkillBurnDmg(attackerStatus, &status, buff.value);
                takeDebuff(dmg);
                printf("[スキル持続] %s に %d ダメージ (残り%dターン)\n",//デバック用
                   name.c_str(), dmg, buff.duration);
                break;
                }

            default: break;
        }
    }
}


    //===========ステータス取得============
    bool Enemy::isAlive() const{
        return Status_isAlive(&status);
    }

    const Status& Enemy::getStatus() const{
        return status;
    }


    //=============デバック==================
    void Enemy::printStatus() const{
        printf("===敵=== %s\n", name.c_str());
        Status_print(&status);
        printf("靭性    : %d / %d\n", status.Toughness, status.MaxToughness);
    
        printf("弱点    ：");
        for(int i = 0; i < weakCount; i++){
            printf("%s ", JsonLoader::elementToString(weakList[i]).c_str());
        }
        printf("\n");
    } ;

