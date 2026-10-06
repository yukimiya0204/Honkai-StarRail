#include <cstdio>
#include <ctime>
#include <random>

#include "Bronya.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\common\DoTCalc.h"
#include "..\..\..\..\battle\damage\DamageCalc.h"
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

    //個別で設定する
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技

    BasicAttackHitCount = 1;

    AdditionalAbility1_isOn = true;
    AdditionalAbility2_isOn = true;
    AdditionalAbility3_isOn = true;

}

void Bronya::applyBronyaAdditional1(Character& target, BattleContext& ctx)
{
    if(!AdditionalAbility1_isOn) return;
    if(searchBuffToCharacter(BUFFID_BRONYA_ADDITIONAL1, target)) return;

    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_BRONYA_ADDITIONAL1;
    buff.type = BUFF_ALL_ELEMENT_DMG_UP;
    buff.isOwnBuff = (target.status.name == this->status.name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.10f;
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER;

    printf("[%s] ダメージバフが適用されました。\n", status.name.c_str());
    
    target.addBuff(buff);   
    
}

//追加能力2 通常攻撃のときは強制的に会心率100%
float Bronya::applyBronyaAdditional2() const
{
    if(AdditionalAbility2_isOn)    return 1.0f;                //必ず1.0f(会心率100%)
    else                    return status.CritRate;     //現在の会心率を返す
}


void Bronya::applyBronyaAdditional3(Character& target, BattleContext& ctx) 
{
    if(!AdditionalAbility3_isOn) return;

    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_BRONYA_ADDITIONAL3;
    buff.type = BUFF_DEF_UP;
    buff.isOwnBuff = (target.status.name == this->status.name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.20f;
    buff.duration = 2; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN;

    printf("[%s] 防御バフが適用されました。\n", status.name.c_str());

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
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, debuffIndexes.size() - 1);
       
        int randomIndex = dis(gen);
        int buffIndex = debuffIndexes[randomIndex];
        BuffEntry& debuff = target.buffs[buffIndex];

        //デバフの効果を解除する
        target.removeBuffEffect(debuff);
        target.buffs.erase(target.buffs.begin() + buffIndex);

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
    buff.value = mTable.Bronya_SkillTrajectoryTable.Get();
    buff.duration = 1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_OWN_TURN;

    printf("[%s] 反撃バフが適用されました。\n", status.name.c_str());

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
    buff.value = mTable.Bronya_UltAtttackBoostTrajectoryTable.Get();
    buff.duration = 2; 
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
    buff.value = mTable.Bronya_UltCritDmgTrajectoryTable.Get() * status.CritDmg + mTable.Bronya_UltConstantCritDmgTrajectoryTable.Get();
    buff.duration = 2; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN;

    printf("[%s] 会心ダメージバフが適用されました。\n", status.name.c_str());

    target.removeBuffByBuffId(BUFFID_BRONYA_ULT_CRIT_DMG_UP); //既存のバフを削除
    target.addBuff(buff);
}

Bronya::~Bronya()
{
    //何もしない
}


void Bronya::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    printf("[%s]通常攻撃\n", status.name.c_str());
    Damage d;
    std::vector<Character*>& party = ctx.getParty();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    lightCone->onFirstBasicLightCone(ctx, targetEnemies, select);
    lightCone->onFirstInspectEnemyLightCone(ctx, &target);
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i] != this)
        {
            party[i]->onAttack(targetEnemies, ctx, select);
            party[i]->onBasicAttackStart(targetEnemies, ctx, select);
        }
    }
    //EPの追加
    gainEP(20.0f);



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
        float roll = RandomGen::getRandomFloat();
        isCrit = false;

        if(roll < status.CritRate)
        {
            isCrit = true;    
            if(isCritOnAttack == false) isCritOnAttack = true;
        }

        //ダメージ計算
        dmg = d.Damage_calc
        (
            d.BaseDmg_calc(status.RealAtk, mTable.Bronya_BasicTrajectoryTable.Get(), 0.0f),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
            d.DamageCoefficient_calc(status.Wind_DMG_Boost, status.Basic_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,
            status.Level, target.status.RealDef, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Wind_RES, status.Wind_RES_PEN),
            d.DMGTaken_calc(target.status.Wind_DMG_Taken, status.Basic_DMG_Taken),
            d.DMG_Mitigation_Multiplier(target.buffs),
            d.BreakMulti_calc(target.status.Toughness),
            &target.status
        );
        dmg_total += dmg;

        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_WIND, id);
        }

        //ログに記録
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), isCrit, static_cast<int>(dmg_total), "CtoE", "basic_total" );

        lightCone->onCriticalHitLightCone(ctx, &target, isCrit);

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
        
    }
    //遺物の処理
    //光円錐の処理
    lightCone->onLastBasicLightCone(ctx, targetEnemies, select);
    lightCone->onLastInspectEnemyLightCone(ctx, &target);
    //キャラの処理
    for(int i = 0; i < party.size(); i++)
    {
        if(party[i] != this)
        {
            party[i]->onAttackEnd(targetEnemies, ctx, select);
            party[i]->onBasicAttackEnd(targetEnemies, ctx, select);
        }
    }
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);
    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }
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
    lightCone->onFirstSkillBuffLightCone(ctx, targetCharacters, select);
    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onSkillToCharacterStart(targetCharacters, ctx, select);
        }
    }
    applySkillDefuseDebuff(target, ctx);
    applySkillActImmediatelyBuff(target, ctx);
    applySkillBuff(target, ctx);

    //EPの追加
    gainEP(30.0f);

    BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(&(target)), false, 0, "CtoC", "skill_buff" );

    //遺物の処理
    //光円錐の処理
    lightCone->onLastSkillBuffLightCone(ctx, targetCharacters, select);
    //キャラの処理
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onSkillToCharacterEnd(targetCharacters, ctx, select);
        }
    }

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
    lightCone->onFirstUltimateBuffLightCone(ctx, targetCharacters, select);
    //キャラの処理
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onUltimateToCharacterStart(targetCharacters, ctx, select);
        }
    }

    //EPの追加
    gainEP(5.0f);

    for(int i = 0; i < party.size(); ++i)
    {
        applyUltAttackBoostBuff(*party[i], ctx);
        applyUltCritDamageBuff(*party[i], ctx);
        
        BattleLog::addDamage( static_cast<void*>(this), static_cast<void*>(party[i]), false, 0, "CtoC", "ult_buff" );
    }
    


    //遺物の処理
    //光円錐の処理
    lightCone->onLastUltimateBuffLightCone(ctx, targetCharacters, select);
    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onUltimateToCharacterEnd(targetCharacters, ctx, select);
        }
    }

}

void Bronya::onBattleStart(BattleContext& ctx)
{
    mTable.Inititalize(&status);
    std::vector<Character*>& party = ctx.getParty();
    for(auto& c : party)
    {
        applyBronyaAdditional1(*c, ctx);
        applyBronyaAdditional3(*c, ctx);        
    }
}

void Bronya::onAlive(BattleContext& ctx)
{
    std::vector<Character*>& party = ctx.getParty();
    for(auto& c: party)
    {
        applyBronyaAdditional1(*c,ctx);
    }
}

void Bronya::onDead(BattleContext& ctx)
{
    std::vector<Character*>& party = ctx.getParty();

    for(auto& c : party)
    {
        c->removeBuffByBuffId(BUFFID_BRONYA_ADDITIONAL1);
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

void Bronya::onAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Bronya::onCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Bronya::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Bronya::onHealStart(Character& target, BattleContext& ctx)
{
}

void Bronya::onHealEnd(Character& target, BattleContext& ctx)
{
}

void Bronya::onHealedStart(Character& target, BattleContext& ctx)
{
}

void Bronya::onHealedEnd(Character& target, BattleContext& ctx)
{
}

void Bronya::onOutSiderHealStart(Character& target, BattleContext& ctx)
{
}

void Bronya::onOutSiderHealEnd(Character& target, BattleContext& ctx)
{
}

void Bronya::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{

}

void Bronya::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}

void Bronya::takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
    if(dmg < 0) dmg = 0;

    status.CurrentHp -= dmg;
    applyBuffsByDamageTaken(*this, ctx);
    Status_ClampHp(&status);

    if(!isAlive())
    {
        onDead(ctx);
        applyBuffsByDeath(*this, ctx);
    }

    printf("[%s] %dダメージ -> %d/%d\n",
    status.name.c_str(), dmg,
    status.CurrentHp, status.MaxHp);
}
