#include <cstdio>
#include <ctime>


#include "Tingyun.h"
#include "../../battle/BattleLog.h"
#include "../../common/DoTCalc.h"
#include "../../battle/DamageCalc.h"
#include "../../battle/BattleSimulator.h"
#include "../../loader/JsonLoader.h"
#include "../../battle/BattleContext.h"




Tingyun::Tingyun()
{
    //Character基底クラスのメンバを設定
    
    name = "Tingyun";
    id   = JsonLoader::nameToId(name);
    printf("[Tingyun コンストラクタ]id : %d\n", id);
    element = ELEMENT_LIGHTNING;
    path = PATH_HARMONY;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化


    
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    BasicTrajectory = 2; //1~ 7
    SkillTrajectory = 4;//1~ 12
    UltTrajectory = 4;//1~ 12
    GiftTrajectory = 5;//1~ 12

    BasicAttackHitCount = 2;

    AdditionalAbility1_isOn = true;//昇格2 true or false
    AdditionalAbility2_isOn = true;//昇格4 true or false
    AdditionalAbility3_isOn = true;//昇格6 true or false

    wasBasicAttack = false;
    isSkillActive = false;
}

float Tingyun::BasicTrajectoryTable() const 
{
    const float table[] = { 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f };
    return table[BasicTrajectory - 1];
}

float Tingyun::SkillAttackTrajectoryTable() const
{
    // 25%, 27.5%, 30%, 32.5%, 35%, 37.5%, 40.63%, 43.75%, 46.88%, 50%, 52.5%, 55%
    const float table[] = {0.25f, 0.275f, 0.30f, 0.325f, 0.35f, 0.375f, 0.4063f, 0.4375f, 0.4688f, 0.50f, 0.525f, 0.55f};
    return table[SkillTrajectory - 1];
}

float Tingyun::SkillAttackLimitTrajectoryTable() const
{
    // 15%, 16%, 17%, 18%, 19%, 20%, 21.25%, 22.5%, 23.75%, 25%, 26%, 27%
    const float table[] = {0.15f, 0.16f, 0.17f, 0.18f, 0.19f, 0.20f, 0.2125f, 0.225f, 0.2375f, 0.25f, 0.26f, 0.27f};
    return table[SkillTrajectory - 1]; 
}

float Tingyun::SkillAdditionalTrajectoryTable() const
{
    // 20%, 22%, 24%, 26%, 28%, 30%, 32.5%, 35%, 37.5%, 40%, 42%, 44%
    const float table[] = {0.20f, 0.22f, 0.24f, 0.26f, 0.28f, 0.30f, 0.325f, 0.35f, 0.375f, 0.40f, 0.42f, 0.44f};
    return table[SkillTrajectory - 1];
}

float Tingyun::UltTrajectoryTable() const
{
    // 20%, 23%, 26%, 29%, 32%, 35%, 38.75%, 42.5%, 46.25%, 50%, 53%, 56%
    const float table[] = {0.20f, 0.23f, 0.26f, 0.29f, 0.32f, 0.35f, 0.3875f, 0.425f, 0.4625f, 0.50f, 0.53f, 0.56f};
    return table[UltTrajectory - 1];
}

float Tingyun::GiftTrajectoryTable() const
{
    // 30%, 33%, 36%, 39%, 42%, 45%, 48.75%, 52.5%, 56.25%, 60%, 63%, 66%
    const float table[] = {0.30f, 0.33f, 0.36f, 0.39f, 0.42f, 0.45f, 0.4875f, 0.525f, 0.5625f, 0.60f, 0.63f, 0.66f};
    return table[GiftTrajectory - 1];
}


float Tingyun::clampSkillAttack(Character& target, BattleContext& ctx)
{
    float value = SkillAttackTrajectoryTable();
    float limit = SkillAttackLimitTrajectoryTable();

    float targetValue = target.status.Atk * value;
    float realValue = status.RealAtk * limit;

    if(targetValue > realValue)
    {
        value = realValue / target.status.Atk; 
    }
    return value;
}


void Tingyun::applySkillAttack(Character& target, BattleContext& ctx)
{
    std::vector<Character*>& party = ctx.getParty();

    BuffEntry buff;
    buff.sourceId = id;   // Tingyun固有ID
    buff.uniqueId = -1; // 固有IDは-1に設定
    buff.either   = BUFF;
    buff.buffId   = BUFFID_TINGYUN_SKILL;
    buff.type     = BUFF_ATK_UP;
    buff.isOwnBuff = (target.name == this->name ? true : false);
    buff.isChar   = true;
    buff.isSkill   = true;
    buff.isDoT = false;
    buff.value    = clampSkillAttack(target, ctx);
    buff.duration = 3;
    buff.stack    = -1;  
    buff.durationType = DURATION_TYPE_TURN;


    // ほかのキャラが同じバフを持っているときに、それを削除して対象キャラにバフを追加する
    for(auto& member : party)
    {
        if(member->isBuffActive(buff.buffId)){ member->removeBuffByBuffId(buff.buffId); break;}
    }
    target.addBuff(buff);
}

void Tingyun::removeSkillAttack(Character& target, BattleContext& ctx)
{
    target.removeBuffByBuffId(BUFFID_TINGYUN_SKILL);
}

void Tingyun::applyUltDmgBoostBuff(Character& target, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = id;   // Tingyun固有ID
    buff.uniqueId = -1; // 固有IDは-1に設定
    buff.either   = BUFF;
    buff.buffId   = BUFFID_TINGYUN_ULT_DMG_BOOST;
    buff.type     = BUFF_ALL_DMG_UP;
    buff.isOwnBuff = (target.name == this->name ? true : false);
    buff.isChar   = true;
    buff.isSkill   = true;
    buff.isDoT = false;
    buff.value    = UltTrajectoryTable();
    buff.duration = 2;
    buff.stack    = -1;  
    buff.durationType = DURATION_TYPE_TURN;

    target.removeBuffByBuffId(BUFFID_TINGYUN_ULT_DMG_BOOST);
    target.addBuff(buff);
}

float Tingyun::onGiftAdditionalDmg(Enemy& target, BattleContext& ctx, float currentDmg)
{
    std::vector<Character*>& party = ctx.getParty();
    for(auto& c : party)
    {
        if(searchBuffToCharacter(BUFFID_TINGYUN_SKILL, *c))
        {
            float dmg_total = 0.0f;
            Damage d;

            // 乱数生成 of 初期化
            float roll = RandomGen::getRandomFloat();
            bool isCrit = false;

            if(roll < status.CritRate)
            {
                isCrit = true;    
            }
            // ダメージ計算
            float dmg = d.Damage_calc
            (
                d.BaseDmg_calc(c->status.RealAtk, GiftTrajectoryTable(), 0),
                d.DamageCalc_critMultiplier(isCrit, c->status.CritDmg),
                d.DamageCoefficient_calc(c->status.Lightning_DMG_Boost, 0.0f),
                d.WeakMultiplier(c->status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                c->status.Level,  target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Lightning_RES, c->status.Lightning_RES_PEN),
                d.DMGTaken_calc(c->status.Lightning_DMG_Taken, 0.0f),
                d.DMG_Mitigation_Multiplier(buffs),
                d.BreakMulti_calc(target.status.Toughness),
                &target.getStatus()
            );
            dmg_total += dmg;
            // ログに追加
            BattleLog::addDamage(
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg_total + currentDmg)),
                target.status.MaxToughness, target.status.Toughness,
                target.status.MaxEP, target.status.CurrentEP,
                target.status.MaxShield, target.status.Shield,
                this->name, target.name, static_cast<int>(dmg_total), isCrit,
                "CtoE",
                "additional_total"
            );
            return dmg_total;
        }
    }
    return 0.0f;
}

//留晴 戦闘スキルを発動した時、停雲の速度+20%、1ターン継続。
void Tingyun::applyAdditional1(BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = id;   // Tingyun固有ID
    buff.uniqueId = -1; // 固有IDは-1に設定
    buff.either   = BUFF;
    buff.buffId   = BUFFID_TINGYUN_ADDITIONAL1;
    buff.type     = BUFF_SPD_UP;
    buff.isOwnBuff = true;
    buff.isChar   = true;
    buff.isSkill   = true;
    buff.isDoT = false;
    buff.value    = 0.20f;
    buff.duration = 1;
    buff.stack    = -1;  
    buff.durationType = DURATION_TYPE_TURN;

    removeBuffByBuffId(BUFFID_TINGYUN_ADDITIONAL1);
    addBuff(buff);

    printf("[%s] 戦闘スキル発動による追加効果1を適用\n", name.c_str());
    for(auto& buff: buffs)
    {
        printf("  適用されたバフ: %s\n", JsonLoader::BuffDebuffTypeToString(buff.type).c_str());
    }
}

//除災 通常攻撃の与ダメージ+40%。
void Tingyun::applyAdditional2(BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = id;   // Tingyun固有ID
    buff.uniqueId = -1; // 固有IDは-1に設定
    buff.either   = BUFF;
    buff.buffId   = BUFFID_TINGYUN_ADDITIONAL2;
    buff.type     = BUFF_BASIC_DMG_UP;
    buff.isOwnBuff = true;
    buff.isChar   = true;
    buff.isSkill   = true;
    buff.isDoT = false;
    buff.value    = 0.40f;
    buff.duration = -1;
    buff.stack    = -1;  
    buff.durationType = DURATION_TYPE_FOREVER;

    addBuff(buff);
}

//亨通 停雲はターンが回ってきた時、EPを5回復する。
void Tingyun::applyAdditional3()
{
    gainEP(5.0f);
    BattleLog::addDamage(
        status.MaxHp, status.CurrentHp,
        status.MaxToughness, status.Toughness,
        status.MaxEP, status.CurrentEP,
        status.MaxShield, status.Shield,
        status.MaxHp, status.CurrentHp,
        status.MaxToughness, status.Toughness,
        status.MaxEP, status.CurrentEP,
        status.MaxShield, status.Shield,
        this->name, this->name, 5, false,
        "CtoC",
        "additional3"
    );
}

Tingyun::~Tingyun()
{
    //何もしない
}




void Tingyun::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    float basicTrajectry = 0.0f;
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

    Damage d;
    printf("[%s] 通常攻撃\n", name.c_str());

    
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
    else
    {
        for(int i = 0; i < BasicAttackHitCount; i++)
        {
            switch(i)
            {
                case 0: {basicTrajectry = BasicTrajectoryTable() * 0.30f;  printf("basicTrajectry0%.3f\n", basicTrajectry); break;}
                case 1: {basicTrajectry = BasicTrajectoryTable() * 0.70f;  printf("basicTrajectry1%.3f\n", basicTrajectry); break;}
                default: break;
            }
            // 乱数生成の初期化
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
                d.BaseDmg_calc(status.RealAtk, basicTrajectry, 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Lightning_DMG_Boost, status.Basic_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                d.AttributeRes_calc(target.status.Lightning_RES, status.Lightning_RES_PEN),
                d.DMGTaken_calc(status.Lightning_DMG_Taken, status.Basic_DMG_Taken),
                d.DMG_Mitigation_Multiplier(target.buffs),
                d.BreakMulti_calc(target.status.Toughness),
                &target.getStatus()
            );

            dmg_total += dmg;

            BattleLog::addDamage
            (
                status.MaxHp, status.CurrentHp,
                status.MaxToughness, status.Toughness,
                status.MaxEP, status.CurrentEP,
                status.MaxShield, status.Shield,
                target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg)),
                target.status.MaxToughness, target.status.Toughness,
                target.status.MaxEP, target.status.CurrentEP,
                target.status.MaxShield, target.status.Shield,
                this->name, target.name, static_cast<int>(dmg), isCrit,
                "CtoE",
                "basic"
            );
            if(isSamePath && isCrit)
            {
                lightCone->onWarmerCriticalHit(this, ctx, &target);
            }
        }
        //靭性削り
        if(!target.isToughnessBreak())
        {
            target.reduceToughness(ctx, 10.0f, ELEMENT_LIGHTNING, id);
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
            this->name, target.name, static_cast<int>(dmg_total), false,
            "CtoE",
            "basic_total"
        );
        dmg_total += onGiftAdditionalDmg(target, ctx, dmg_total);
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
            if(target.isFirstToughnessBreak())          party[i]->lightCone->onBreakEff(party[i], ctx, targetEnemies);
            if(!target.isAlive())                       party[i]->lightCone->onKill(party[i], ctx);
            if(isCritOnAttack)                          party[i]->lightCone->onCriticalHit(party[i], ctx);
        }
    }

    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onAttackEnd(targetEnemies, ctx, select);
            party[i]->onBasicAttackEnd(targetEnemies, ctx, select);
        }
    }
    wasBasicAttack = true;
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);
    applyBuffsByAttackForThis(targetEnemies, *this, ctx);

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    if(target.isFirstToughnessBreak())
    {
        target.resetFirstToughness();
    }    
}

void Tingyun::useSkill(Enemy& target, BattleContext& ctx, int select)
{
}

void Tingyun::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    //遺物の処理
    //光円錐の処理
    if(isSamePath) lightCone->onSkill(&target, ctx, targetEnemies);
    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onSkillStart(targetEnemies, ctx, select);
        }
    }

    //EPの追加
    gainEP(30.0f);

    printf("[%s]スキル\n", name.c_str());
    if(!isSkillActive) { isSkillActive = true; }

    applySkillAttack(target, ctx);
    applyAdditional1(ctx);

    //ログに追加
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
        "skill"
    );
    
    //遺物の処理
    //光円錐の処理
    if(isSamePath) lightCone->onSkillEnd(&target, ctx, targetEnemies);
    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onSkillEnd(targetEnemies, ctx, select);
        }
    }
    
}

void Tingyun::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
}

void Tingyun::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    //遺物の処理
    //光円錐の処理
    if(isSamePath) lightCone->onUltimate(&target, ctx, targetEnemies);
    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onUltimateStart(targetEnemies, ctx, select);
        }
    }

    //EPの追加と消費
    consumeEP();
    gainEP(5.0f);

    Damage d;
    printf("[%s]必殺技\n", name.c_str());

    //対象にEPを付与
    target.gainEP(50.0f);
    applyUltDmgBoostBuff(target, ctx);

    //遺物の処理
    //光円錐の処理
    if(isSamePath) lightCone->onUltimateEnd(&target, ctx, targetEnemies);
    //キャラの処理

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != this)
        {
            party[i]->onUltimateEnd(targetEnemies, ctx, select);
        }
    }
}



void Tingyun::onBattleStart(BattleContext& ctx)
{
    applyAdditional2(ctx);
}

void Tingyun::onAlive(BattleContext& ctx)
{
}

void Tingyun::onDead(BattleContext& ctx)
{
}

void Tingyun::onTurnStart(BattleContext& ctx)
{
}

void Tingyun::onMyTurnStart(BattleContext& ctx)
{
    applyAdditional3();
}

void Tingyun::onMyTurnEnd(BattleContext& ctx)
{
}

void Tingyun::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onHealStart(Character& target, BattleContext& ctx)
{
}

void Tingyun::onHealEnd(Character& target, BattleContext& ctx)
{
}

void Tingyun::onHealedStart(Character& target, BattleContext& ctx)
{
}

void Tingyun::onHealedEnd(Character& target, BattleContext& ctx)
{
}

void Tingyun::onOutSiderHealStart(Character& target, BattleContext& ctx)
{
}

void Tingyun::onOutSiderHealEnd(Character& target, BattleContext& ctx)
{
}

void Tingyun::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
}


void Tingyun::takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
{
    //遺物の処理
    //光円錐の処理
    //キャラの処理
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
    //キャラの処理
    //光円錐の処理
    //遺物の処理
}

float Tingyun::onSkillAdditional(Enemy& target, BattleContext& ctx, float currentDmg)
{
     Damage d;
    float dmg_total = 0.0f;

    if(!target.isTargetable())
    {
        //ロブに追加
        BattleLog::addDamage(
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg_total + currentDmg)),
            target.status.MaxToughness, target.status.Toughness,
            target.status.MaxEP, target.status.CurrentEP,
            target.status.MaxShield, target.status.Shield,
            this->name, target.name, static_cast<int>(dmg_total), false,
            "CtoE",
            "additional_total"
        );
        return dmg_total + currentDmg;
    }
    else
    {

        // 乱数生成 of 初期化
        float roll = RandomGen::getRandomFloat();
        bool isCrit = false;

        if(roll < status.CritRate)
        {
            isCrit = true;    
        }
        // ダメージ計算
        float dmg = d.Damage_calc
        (
            d.BaseDmg_calc(status.RealAtk, SkillAttackTrajectoryTable(), 0),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
            d.DamageCoefficient_calc(status.Lightning_DMG_Boost, 0.0f),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,
            status.Level,  target.status.Def, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Lightning_RES, status.Lightning_RES_PEN),
            d.DMGTaken_calc(status.Lightning_DMG_Taken, 0.0f),
            d.DMG_Mitigation_Multiplier(buffs),
            d.BreakMulti_calc(target.status.Toughness),
            &target.getStatus()
        );
        dmg_total += dmg;
        // ログに追加
        BattleLog::addDamage(
            status.MaxHp, status.CurrentHp,
            status.MaxToughness, status.Toughness,
            status.MaxEP, status.CurrentEP,
            status.MaxShield, status.Shield,
            target.status.MaxHp, math.sub(target.status.CurrentHp, static_cast<int>(dmg_total + currentDmg)),
            target.status.MaxToughness, target.status.Toughness,
            target.status.MaxEP, target.status.CurrentEP,
            target.status.MaxShield, target.status.Shield,
            this->name, target.name, static_cast<int>(dmg_total), isCrit,
            "CtoE",
            "additional_total"
        );
        return dmg_total + currentDmg;
    }
}








