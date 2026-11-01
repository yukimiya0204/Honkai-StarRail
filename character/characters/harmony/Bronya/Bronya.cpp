#include <cstdio>
#include <ctime>
#include <random>

#include "Bronya.h"
#include "..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\calcs\damageCalcs\DotCalc\DoTCalc.h"
#include "..\..\..\..\battle\calcs\Calc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\battle\ActionPoints.h"
#include "..\..\..\..\loader\JsonLoader.h"
#include "..\..\..\..\battle\BattleContext.h"

Bronya::Bronya()
{
    //Character基底クラスのメンバを設定
    status.name = "Bronya";
    id   = JsonLoader::nameToId(status.name);
    element = ELEMENT_WIND;
    path = PATH_HARMONY;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化
    mTable.Inititalize(&status);
    mDamageCalc.SetTable(&mTable);

}


void Bronya::applyAdditional1(BattleContext& ctx)
{
    if(!status.AdditionalAbility1_isOn) return;

    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_BRONYA_ADDITIONAL1;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = false;
    buff.isDoT = false;
    buff.value = mTable.getAdditional1Value();
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER;

    printf("[%s] 通常攻撃のみ会心率が適用されました。\n", status.name.c_str());

    addBuff(buff);   
}

void Bronya::applyAdditional2(Character& target, BattleContext& ctx) 
{
    if(!status.AdditionalAbility2_isOn) return;

    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_BRONYA_ADDITIONAL2;
    buff.type = BUFF_DEF_UP;
    buff.isOwnBuff = (target.status.name == this->status.name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getAdditional2BuffValue();
    buff.duration = mTable.getAdditional2BuffDuration(); 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN;

    printf("[%s] 防御バフが適用されました。\n", status.name.c_str());

    target.addBuff(buff);   
   
}

void Bronya::applyAdditional3(Character& target, BattleContext& ctx)
{
    if(!status.AdditionalAbility3_isOn) return;
    if(hasBuffToCharacter(BUFFID_BRONYA_ADDITIONAL1, target)) return;

    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_BRONYA_ADDITIONAL3;
    buff.type = BUFF_ALL_ELEMENT_DMG_UP;
    buff.isOwnBuff = (target.status.name == this->status.name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getAdditional3Value();
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER;

    printf("[%s] ダメージバフが適用されました。\n", status.name.c_str());
    
    target.addBuff(buff);   
    
}

// 選択したキャラのランダムなデバフを解除する
void Bronya::applySkillDefuseDebuff(Character& target, BattleContext& ctx)
{
   //ランダムなデバフ
    std::vector<int> debuffIndexes;
    for(int i = 0; i < static_cast<int>(target.buffs.size()); i++)
    {
        if(target.buffs[i].either == DEBUFF)
        {
            debuffIndexes.push_back(i);
        }
    }
    if(!debuffIndexes.empty())
    {
        int randomIndex = RandomGen::getRandomInt(0, debuffIndexes.size() - 1);
        int index = debuffIndexes[randomIndex];
        BuffEntry& debuff = target.buffs[index];

        //デバフの効果を解除する
        target.removeBuffEffect(debuff);

        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, 0, "CtoC", "defuse_debuff" );
    }
    else
    {
        return; //デバフがない場合は何もしない
    }
}
// 選択したキャラを即行動させる
void Bronya::applySkillActImmediatelyBuff(Character& target, BattleContext& ctx)
{
    if(target.id == this->id) return;
    ActionPoints& ap = ctx.getActionPoints();
    ap.ActionPoints_again(&target);
}

// 選択したキャラにスキルダメージバフを付与する
void Bronya::applySkillBuff(Character& target, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_BRONYA_SKILL_DMG_ALL_UP; 
    buff.type = BUFF_ALL_ELEMENT_DMG_UP;
    buff.isOwnBuff = (target.status.name == this->status.name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getSkillTrajectoryMultiplier();
    buff.duration = mTable.getSkillBuffDuration(); 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN;

    printf("[%s] バフが適用されました。\n", status.name.c_str());

    target.removeBuffByBuffId(BUFFID_BRONYA_SKILL_DMG_ALL_UP); //既存のバフを削除
    target.addBuff(buff);
}

// キャラに必殺技の攻撃力バフを付与する
void Bronya::applyUltAttackBoostBuff(Character& target, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_BRONYA_ULT_ATTACK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isOwnBuff = (target.status.name == this->status.name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getUltAtttackBoostTrajectoryMultiplier();
    buff.duration = mTable.getUltAttackBoostBuffDuration(); 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN;

    printf("[%s] 攻撃力バフが適用されました。\n", status.name.c_str());

    target.removeBuffByBuffId(BUFFID_BRONYA_ULT_ATTACK_UP); //既存のバフを削除
    target.addBuff(buff);
}

// キャラに必殺技の会心ダメージバフを付与する
void Bronya::applyUltCritDamageBuff(Character& target, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_BRONYA_ULT_CRIT_DMG_UP;
    buff.type = BUFF_CRIT_DMG_UP;
    buff.isOwnBuff = (target.status.name == this->status.name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getUltCritDmgTrajectoryMultiplier() * status.CritDmg + mTable.getUltConstantCritDmgTrajectoryMultiplier();
    buff.duration = mTable.getUltCritDamageBuffDuration(); 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN;

    printf("[%s] 会心ダメージバフが適用されました。\n", status.name.c_str());

    target.removeBuffByBuffId(BUFFID_BRONYA_ULT_CRIT_DMG_UP); //既存のバフを削除
    target.addBuff(buff);
}

void Bronya::applyGiftActionPointsAdd(BattleContext& ctx)
{
    ActionPoints& ap = ctx.getActionPoints();
    ap.ActionPoints_plus_percent(ap.getSearchUnit(this), mTable.getFollowUpTrajectoryMultiplier());
}

Bronya::~Bronya()
{
    //何もしない
}


void Bronya::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s]通常攻撃\n", status.name.c_str());
    std::vector<Character*>& party = ctx.getParty();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstBasiclightcone(ctx, targetEnemies, select, id);
    lightcone->onFirstInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onFirstBasicCharacter(targetEnemies, ctx, select);
    //EPの追加
    gainEP(mTable.getBasicAttackEP());
    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    //敵が攻撃可能なとき
    else
    {
        //乱数の初期化と会心判定
        isCrit = isCritical();

        //ダメージ計算
        dmg = mDamageCalc.Damage(this, &target, Basic, -1, isCrit, 0.0f, 0.0f, ctx);
        dmg_total += dmg;

        reductionToughness(target, mTable.getBasicAttackReduction(), ELEMENT_WIND, ctx);

        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "basic_total" );
        lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
        
    }
    //遺物の処理
    //光円錐の処理
    lightcone->onLastBasiclightcone(ctx, targetEnemies, select, id);
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onLastBasicCharacter(targetEnemies, ctx, select);
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
}

void Bronya::useSkill(Enemy& target, BattleContext& ctx, int select)
{

}

void Bronya::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Character*> targetCharacters;
    targetCharacters.push_back(&target);

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstSkillBufflightcone(ctx, targetCharacters, select, id);
    //キャラの処理
    onFirstSkillBuffCharacter(targetCharacters, ctx, select);

    applySkillDefuseDebuff(target, ctx);
    applySkillActImmediatelyBuff(target, ctx);
    applySkillBuff(target, ctx);

    //EPの追加
    gainEP(mTable.getSkillEP());

    BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, 0, "CtoC", "skill_buff" );

    //遺物の処理
    //光円錐の処理
    lightcone->onLastSkillBufflightcone(ctx, targetCharacters, select, id);
    //キャラの処理
    onLastSkillBuffCharacter(targetCharacters, ctx, select);

}

void Bronya::useUltimate(Enemy& target, BattleContext& ctx, int select)
{

}

void Bronya::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Character*> targetCharacters;
    targetCharacters.insert(targetCharacters.end(), party.begin(), party.end());

    //遺物の処理
    //光円錐の処理
    lightcone->onFirstUltimateBufflightcone(ctx, targetCharacters, select, id);
    //キャラの処理
    onFirstUltimateBuffCharacter(targetCharacters, ctx, select);

    //EPの追加
    gainEP(mTable.getUltEP());

    for(int i = 0; i < party.size(); ++i)
    {
        applyUltAttackBoostBuff(*party[i], ctx);
        applyUltCritDamageBuff(*party[i], ctx);
        
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(party[i]), false, 0, "CtoC", "ult_buff" );
    }
    

    //遺物の処理
    //光円錐の処理
    lightcone->onLastUltimateBufflightcone(ctx, targetCharacters, select, id);
    //キャラの処理
    onLastUltimateBuffCharacter(targetCharacters, ctx, select);

}

void Bronya::onBattleStart(BattleContext& ctx)
{
    std::vector<Character*>& party = ctx.getParty();
    applyAdditional1(ctx);
    for(auto& c : party)
    {
        applyAdditional2(*c, ctx);
        applyAdditional3(*c, ctx);
    }
      
}

void Bronya::onAlive(BattleContext& ctx)
{
}

void Bronya::onDead(BattleContext& ctx)
{
    std::vector<Character*>& party = ctx.getParty();

    for(auto& c : party)
    {
        c->removeBuffByBuffId(BUFFID_BRONYA_ADDITIONAL3);
    }
}

void Bronya::onTurnStart(BattleContext& ctx)
{

}

void Bronya::onMyTurnStart(BattleContext& ctx)
{
}

void Bronya::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onInspectEnemy(Enemy& target, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void Bronya::onInspectEnemyEnd(Enemy& target, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
{
}

void Bronya::onAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onBasicAttackStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{

}

void Bronya::onBasicAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
    applyGiftActionPointsAdd(ctx);
}

void Bronya::onSkillStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onSkillEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onSkillToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onSkillToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onUltimateStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onUltimateEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onUltimateToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onUltimateToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onFollowUpAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onFollowUpAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onCriticalHit(Enemy& target, Character& source, BattleContext& ctx)
{
}

void Bronya::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Bronya::onHealStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onHealEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Bronya::onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{

}

void Bronya::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}

