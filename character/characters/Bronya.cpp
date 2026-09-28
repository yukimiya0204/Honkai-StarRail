#include <cstdio>
#include <ctime>
#include <random>

#include "Bronya.h"
#include "../../battle/BattleLog.h"
#include "../../common/DoTCalc.h"
#include "../../battle/DamageCalc.h"
#include "../../battle/BattleSimulator.h"
#include "../../battle/ActionPoints.h"
#include "../../loader/JsonLoader.h"
#include "../../battle/BattleContext.h"

Bronya::Bronya()
{
    //Character基底クラスのメンバを設定
    name = "Bronya";
    id   = JsonLoader::nameToId(name);
    element = ELEMENT_WIND;
    path = PATH_HARMONY;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化

    //個別で設定する
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    BasicTrajectory = 6; //1~ 7
    SkillTrajectory = 10;//1~ 12
    UltTrajectory = 10;//1~ 12
    GiftTrajectory = 10;//1~ 12

    BasicAttackHitCount = 1;

    AdditionalAbility1_isOn = true;
    AdditionalAbility2_isOn = true;
    AdditionalAbility3_isOn = true;

}

float Bronya::BasicTrajectoryTable() const
{
    const float table[] = {0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f};
    return table[BasicTrajectory - 1];
}

float Bronya::SkillTrajectoryTable() const
{
    const float table[] = { 0.33f, 0.363f, 0.396f, 0.429f, 0.462f, 0.495f, 0.5363f, 0.5775f, 0.6188f, 0.66f, 0.693f, 0.726f };
    return table[SkillTrajectory - 1];
}


float Bronya::UltAtttackBoostTrajectoryTable() const
{
    const float table[] = { 0.33f, 0.352f, 0.374f, 0.396f, 0.418f, 0.44f, 0.4675f, 0.495f, 0.5225f, 0.55f, 0.572f, 0.594f };
    return table[UltTrajectory - 1];
}

float Bronya::UltCritDmgTrajectoryTable() const
{
    const float table[] = { 0.12f, 0.124f, 0.128f, 0.132f, 0.136f, 0.14f, 0.145f, 0.15f, 0.155f, 0.16f, 0.164f, 0.168f };
    return table[UltTrajectory - 1];
}

float Bronya::UltConstantCritDmgTrajectoryTable() const
{
    const float table[] = { 0.12f, 0.128f, 0.136f, 0.144f, 0.152f, 0.16f, 0.17f, 0.18f, 0.19f, 0.20f, 0.208f, 0.216f };
    return table[UltTrajectory - 1];
}


float Bronya::GiftTrajectoryTable() const
{
    const float table[] = { 0.15f, 0.165f, 0.18f, 0.195f, 0.21f, 0.225f, 0.24375f, 0.2625f, 0.28125f, 0.30f, 0.315f, 0.33f };
    return table[GiftTrajectory - 1];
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
    buff.isOwnBuff = (target.name == this->name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.10f;
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER;

    printf("[%s] ダメージバフが適用されました。\n", name.c_str());
    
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
    buff.isOwnBuff = (target.name == this->name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = 0.20f;
    buff.duration = 2; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN;

    printf("[%s] 防御バフが適用されました。\n", name.c_str());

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
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            target.status.MaxHp, target.status.CurrentHp,
            target.status.MaxToughness, target.status.Toughness,
            target.status.MaxEP, target.status.CurrentEP,
            target.status.MaxShield, target.status.Shield,
            this->name, target.name, 0, false,
            "CtoC",
            "defuse_debuff"
        );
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
    buff.isOwnBuff = (target.name == this->name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = SkillTrajectoryTable(); 
    buff.duration = 1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_OWN_TURN;

    printf("[%s] 反撃バフが適用されました。\n", name.c_str());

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
    buff.isOwnBuff = (target.name == this->name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = UltAtttackBoostTrajectoryTable();
    buff.duration = 2; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN;

    printf("[%s] 攻撃力バフが適用されました。\n", name.c_str());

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
    buff.isOwnBuff = (target.name == this->name ? true : false);
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = UltCritDmgTrajectoryTable() * status.CritDmg + UltConstantCritDmgTrajectoryTable();
    buff.duration = 2; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN;

    printf("[%s] 会心ダメージバフが適用されました。\n", name.c_str());

    target.removeBuffByBuffId(BUFFID_BRONYA_ULT_CRIT_DMG_UP); //既存のバフを削除
    target.addBuff(buff);
}

Bronya::~Bronya()
{
    //何もしない
}


void Bronya::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    isCritOnAttack = false;
    targetEnemies.push_back(&target);

    //遺物の処理
    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onAttack(this, ctx, targetEnemies);
        lightCone->onBasicAttack(this, ctx, targetEnemies);
        lightCone->onInspectEnemy(this, ctx, &target);
    }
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

    printf("[%s]通常攻撃\n", name.c_str());
    Damage d;

    if(!target.isTargetable())
    {
        //ログに記録
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            target.status.MaxHp, target.status.CurrentHp,
            target.status.MaxToughness, target.status.Toughness,
            target.status.MaxEP, target.status.CurrentEP,
            target.status.MaxShield, target.status.Shield,
            this->name, target.name, static_cast<int>(dmg_total), false,
            "CtoE",
            "basic_total"
        );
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
            d.BaseDmg_calc(status.RealAtk, BasicTrajectoryTable(), 0.0f),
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
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg_total)),
            target.status.MaxToughness, target.status.Toughness,
            target.status.MaxEP, target.status.CurrentEP,
            target.status.MaxShield, target.status.Shield,
            this->name, target.name, static_cast<int>(dmg_total), isCrit,
            "CtoE",
            "basic_total"
        );

        if(isSamePath && isCrit)
        {
            lightCone->onWarmerCriticalHit(this, ctx, &target);
        }

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
        
    }
    //遺物の処理
    //光円錐の処理
    if(isSamePath)
    {
        lightCone->onInspectEnemyEnd(this, ctx, &target);
        lightCone->onAttackEnd(this, ctx, targetEnemies);
        lightCone->onBasicAttackEnd(this, ctx, targetEnemies);
        if(target.isFirstToughnessBreak()) lightCone->onWarmerBreakEff(this, ctx, &target);
        if(!target.isAlive()) lightCone->onWarmerKill(this, ctx);
    }

    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath)
        {
            if(target.isFirstToughnessBreak())      party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
            if(!target.isAlive())                   party[i]->lightCone->onKill(party[i], ctx);
            if(isCritOnAttack)                    party[i]->lightCone->onCriticalHit(party[i], ctx);
            
        }
    }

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
    if(isSamePath) lightCone->onSkill(this, ctx, targetEnemies);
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

    BattleLog::addDamage
    (
        status.MaxHp, status.CurrentHp,
        status.MaxToughness, status.Toughness,
        status.MaxEP, status.CurrentEP,
        status.MaxShield, status.Shield,
        target.status.MaxHp, target.status.CurrentHp,
        0.0f, 0.0f,
        target.status.MaxEP, target.status.CurrentEP,
        target.status.MaxShield, target.status.Shield,
        this->name, target.name, 0, false,
        "CtoC",
        "skill_buff"
    );

    //遺物の処理
    //光円錐の処理
    if(isSamePath) lightCone->onSkillEnd(this, ctx, targetEnemies);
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
    if(isSamePath) lightCone->onUltimate(this, ctx, targetEnemies);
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
        
        BattleLog::addDamage
        (
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            party[i]->status.MaxHp, party[i]->status.CurrentHp,
            0.0f, 0.0f,
            party[i]->status.MaxEP, party[i]->status.CurrentEP,
            party[i]->status.MaxShield, party[i]->status.Shield,
            this->name, party[i]->name, 0, false,
            "CtoC",
            "ult_buff"
        );
    }
    


    //遺物の処理
    //光円錐の処理
    if(isSamePath) lightCone->onUltimateEnd(this, ctx, targetEnemies);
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

void Bronya::onMyTurnEnd(BattleContext& ctx)
{
}

void Bronya::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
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
    name.c_str(), dmg,
    status.CurrentHp, status.MaxHp);
}
