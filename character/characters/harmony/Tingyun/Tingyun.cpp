#include <cstdio>
#include <ctime>


#include "Tingyun.h"
#include "..\..\..\..\enemy\Enemy.h"
#include "..\..\..\..\battle\BattleLog.h"
#include "..\..\..\..\battle\calcs\Calc.h"
#include "..\..\..\..\battle\BattleSimulator.h"
#include "..\..\..\..\loader\JsonLoader.h"
#include "..\..\..\..\battle\BattleContext.h"




Tingyun::Tingyun()
{
    //Character基底クラスのメンバを設定
    
    status.name = "Tingyun";
    id   = JsonLoader::nameToId(status.name);
    printf("[Tingyun コンストラクタ]id : %d\n", id);
    element = ELEMENT_LIGHTNING;
    path = PATH_HARMONY;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化
    mTable.Inititalize(&status);
    mDamageCalc.SetTable(&mTable);

    wasBasicAttack = false;
    isSkillActive = false;
}


float Tingyun::clampSkillAttack(Character& target, BattleContext& ctx)
{
    float value = mTable.getSkillAttackTrajectoryMultiplier();
    float limit = mTable.getSkillAttackLimitTrajectoryMultiplier();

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
    buff.isOwnBuff = (target.status.name == this->status.name ? true : false);
    buff.isChar   = true;
    buff.isSkill   = true;
    buff.isDoT = false;
    buff.value    = clampSkillAttack(target, ctx);
    buff.duration = mTable.getSkillAttackBuffDuration();
    buff.stack    = -1;  
    buff.durationType = DURATION_TYPE_TURN;


    // ほかのキャラが同じバフを持っているときに、それを削除して対象キャラにバフを追加する
    for(auto& member : party)
    {
        if(member->isBuffIdActive(buff.buffId)){ member->removeBuffByBuffId(buff.buffId); break;}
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
    buff.isOwnBuff = (target.status.name == this->status.name ? true : false);
    buff.isChar   = true;
    buff.isSkill   = true;
    buff.isDoT = false;
    buff.value    = mTable.getUltTrajectoryMultiplier();
    buff.duration = mTable.getUltDmgBoostBuffDuration();
    buff.stack    = -1;  
    buff.durationType = DURATION_TYPE_TURN;

    target.removeBuffByBuffId(BUFFID_TINGYUN_ULT_DMG_BOOST);
    target.addBuff(buff);
}

float Tingyun::onGiftAdditionalDmg(Enemy& target, BattleContext& ctx, float currentDmg)
{
    std::vector<Character*>& party = ctx.getParty();
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;
    for(auto& c : party)
    {
        if(hasBuffToCharacter(BUFFID_TINGYUN_SKILL, *c))
        {
            isCrit = isCritical();
            // ダメージ計算
            dmg = mDamageCalc.Damage(c, &target, Additional1, -1, isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg;
            // ログに追加
            BattleLog::addDamage(
                static_cast<void*>(c), static_cast<void*>(&target), isCrit,
                static_cast<int>(dmg_total),
                "CtoE",
                "additional_total"
            );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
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
    buff.value    = mTable.getAdditional1BuffValue();
    buff.duration = mTable.getAdditional1BuffDuration();
    buff.stack    = -1;  
    buff.durationType = DURATION_TYPE_TURN;

    removeBuffByBuffId(BUFFID_TINGYUN_ADDITIONAL1);
    addBuff(buff);

    printf("[%s] 戦闘スキル発動による追加効果1を適用\n", status.name.c_str());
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
    buff.value    = mTable.getAdditional2BuffValue();
    buff.duration = -1;
    buff.stack    = -1;  
    buff.durationType = DURATION_TYPE_FOREVER;

    addBuff(buff);
}

//亨通 停雲はターンが回ってきた時、EPを5回復する。
void Tingyun::applyAdditional3()
{
    gainEP(mTable.getAdditional3EP());
    BattleLog::addDamage(
        static_cast<void*>(this), static_cast<void*>(this), false, mTable.getAdditional3EP(),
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
        BattleLog::addDamage
        (
            static_cast<void*>(this), static_cast<void*>(&target), false,
            static_cast<int>(dmg_total),
            "CtoE",
            "basic_total"
        );

        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    else
    {
        for(int i = 0; i < mTable.getBasicAttackHitCount(); i++)
        {
            isCrit = isCritical();
            //ダメージ計算
            dmg = mDamageCalc.Damage(this, &target, Basic, i, isCrit, 0.0f, 0.0f, ctx);
            dmg_total += dmg;

            BattleLog::addDamage
            (
                static_cast<void*>(this), static_cast<void*>(&target), isCrit,
                static_cast<int>(dmg),
                "CtoE",
                "basic"
            );
            lightcone->onCriticalHitlightcone(ctx, &target, isCrit, id);
        }
        //靭性削り
        reductionToughness(target, mTable.getBasicAttackReduction(), ELEMENT_LIGHTNING, ctx);
        //ログに記録
        BattleLog::addDamage
        (
            static_cast<void*>(this), static_cast<void*>(&target), false,
            static_cast<int>(dmg_total),
            "CtoE",
            "basic_total"
        );
        dmg_total += onGiftAdditionalDmg(target, ctx, dmg_total);
        //ダメージを与える
        target.takeDamage(static_cast<int>(dmg_total), this, "basic_total", ctx);
    }
    //遺物の処理

    //光円錐の処理
    lightcone->onLastBasiclightcone(ctx, targetEnemies, select, id);
    lightcone->onLastInspectEnemylightcone(ctx, &target, id);
    //キャラの処理
    onLastBasicCharacter(targetEnemies, ctx, select);
    wasBasicAttack = true;
    //この先固定の処理
    checkTargetableForEnemies(targetEnemies, ctx);

    //敵を倒したときにバフを追加する処理
    //弱点撃破していたらfirstToughnessをリセット
    resetEnemyFirstToughness(ctx);
}

void Tingyun::useSkill(Enemy& target, BattleContext& ctx, int select)
{
}

void Tingyun::useSkillToCharacter(Character& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Character*> targetCharacters;
    targetCharacters.push_back(&target);
    //遺物の処理
    //光円錐の処理
    lightcone->onFirstSkillBufflightcone(ctx, targetCharacters, select, id);
    //キャラの処理
    onFirstSkillBuffCharacter(targetCharacters, ctx, select);

    //EPの追加
    gainEP(mTable.getSkillEP());

    printf("[%s]スキル\n", status.name.c_str());
    if(!isSkillActive) { isSkillActive = true; }

    applySkillAttack(target, ctx);
    applyAdditional1(ctx);

    //ログに追加
    BattleLog::addDamage
    (
        static_cast<void*>(this), static_cast<void*>(&target), false, 0,
        "CtoC",
        "skill"
    );
    
    //遺物の処理
    //光円錐の処理
    lightcone->onLastSkillBufflightcone(ctx, targetCharacters, select, id);
    //キャラの処理
    onLastSkillBuffCharacter(targetCharacters, ctx, select);
}

void Tingyun::useUltimate(Enemy& target, BattleContext& ctx, int select)
{
}

void Tingyun::useUltimateToCharacter(Character& target, BattleContext& ctx, int select)
{
    std::vector<Character*> targetCharacters;
    std::vector<Character*>& party = ctx.getParty();
    targetCharacters.push_back(&target);
    //遺物の処理
    //光円錐の処理
    lightcone->onFirstUltimateBufflightcone(ctx, targetCharacters, select, id);
    //キャラの処理
    onFirstUltimateBuffCharacter(targetCharacters, ctx, select);

    //EPの追加と消費
    consumeEP();
    gainEP(mTable.getUltEP());

    //対象にEPを付与
    target.gainEP(mTable.getUltTargetEP());
    applyUltDmgBoostBuff(target, ctx);

    //遺物の処理
    //光円錐の処理
    lightcone->onLastUltimateBufflightcone(ctx, targetCharacters, select, id);
    //キャラの処理
    onLastUltimateBuffCharacter(targetCharacters, ctx, select);
}



void Tingyun::onBattleStart(BattleContext& ctx)
{
    mTable.Inititalize(&status);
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

void Tingyun::onMyTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onInspectEnemy(Enemy& target, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onOwnInspectEnemy(Enemy& target, BattleContext& ctx, int select)
{
}

void Tingyun::onInspectEnemyEnd(Enemy& target, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onOwnInspectEnemyEnd(Enemy& target, BattleContext& ctx, int select)
{
}

void Tingyun::onAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onOwnAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
    if(source.isBuffIdActive(BUFFID_TINGYUN_SKILL)) onSkillAdditional(targets, source, ctx, select);
}

void Tingyun::onOwnAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onBasicAttackStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onOwnBasicAttackStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onBasicAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onOwnBasicAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onSkillStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onOwnSkillStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onSkillEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onOwnSkillEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onSkillToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onOwnSkillToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onSkillToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onOwnSkillToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onUltimateStart(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onOwnUltimateStart(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onUltimateEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onOwnUltimateEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onUltimateToCharacterStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onOwnUltimateToCharacterStart(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onUltimateToCharacterEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onOwnUltimateToCharacterEnd(std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onFollowUpAttack(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onOwnFollowUpAttack(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onFollowUpAttackEnd(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onOwnFollowUpAttackEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onCriticalHit(Enemy& target, Character& source, BattleContext& ctx)
{
}

void Tingyun::onOwnCriticalHit(Enemy& target, BattleContext& ctx)
{
}

void Tingyun::onHealStart(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onHealEnd(std::vector<Character*>& targets, Character& source, BattleContext& ctx, int select)
{
}

void Tingyun::onHealedStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onHealedEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onOutSiderHealStart(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onOutSiderHealEnd(Character& source, std::vector<Character*>& targets, BattleContext& ctx, int select)
{
}

void Tingyun::onTakeDamaged(Enemy& target, BattleContext& ctx, int select)
{
}


void Tingyun::onEnemyKilled(Enemy& target, BattleContext& ctx, int select)
{
}

void Tingyun::takeDamage(int dmg, CharacterID id, Unit_ID enemy_id, BattleContext& ctx, Element element)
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
    status.name.c_str(), dmg, 
    status.CurrentHp, status.MaxHp);
    //キャラの処理
    //光円錐の処理
    //遺物の処理
}

float Tingyun::onSkillAdditional(std::vector<Enemy*>& targets, Character& source, BattleContext& ctx, int select)
{
    float dmg_total = 0.0f;
    float dmg = 0.0f;
    bool isCrit = false;

    for(auto& target : targets)
    {
        if(!target->isTargetable())
        {
            //ロブに追加
            BattleLog::addDamage(
                static_cast<void*>(this), static_cast<void*>(target), false,
                static_cast<int>(dmg_total),
                "CtoE",
                "additional_total"
            );
            continue;
        }
        else
        {

        // 乱数生成 of 初期化
        isCrit = isCritical();
        // ダメージ計算
        dmg = mDamageCalc.Damage(this, target, Additional1, -1, isCrit, 0.0f, 0.0f, ctx);
        dmg_total += dmg;
        // ログに追加
        BattleLog::addDamage(
            static_cast<void*>(this), static_cast<void*>(target), isCrit,
            static_cast<int>(dmg_total),
            "CtoE",
            "additional_total"
        );
        lightcone->onCriticalHitlightcone(ctx, target, isCrit, id);
        }
    }
    return dmg_total;
}




