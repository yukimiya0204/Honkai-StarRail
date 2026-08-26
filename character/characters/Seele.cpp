#include <cstdio>


#include "Seele.h"
#include "../../battle/BattleLog.h"
#include "../../common/DoTCalc.h"
#include "../../battle/DamageCalc.h"
#include "../../battle/BattleSimulator.h"
#include "../../loader/JsonLoader.h"
#include "../../battle/BattleContext.h"




Seele::Seele(){
    //Character基底クラスのメンバを設定
    
    name = "Seele";
    id   = JsonLoader::nameToId(name);
    printf("[Seele コンストラクタ]id : %d\n", id);
    element = ELEMENT_QUANTUM;
    path = PATH_THEHUNT;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化

    //固有ステート初期化
     
        canFollowUp         = false;
        zouhuku             = false;
        previouszouhuku     = false;

    //ステータスはCharacterFactory::create()で注入されるので
    //設定しない
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    //実験用の軌跡レベル（鍋のゼーレ）
    BasicTrajectory = 4; //1~ 7
    SkillTrajectory = 6;//1~ 12
    UltTrajectory = 6;//1~ 12
    GiftTrajectory = 6;//1~ 12
    canFollowUp = false;//bool型

    BasicAttackHitCount = 2;
    SkillkHitCount      = 4;
    UltHitCount         = 1;

    AdditionalAbility1_isOn = true;//昇格2 true or false
    AdditionalAbility2_isOn = true;//昇格4 true or false
    AdditionalAbility3_isOn = true;//昇格6 true or false
}

Seele::~Seele(){
    //何もしない
}



//昇格２  ========完成=========
void Seele::WhenKillEnemyBuff(){
    printf("WhenKillEnemyBuff start. Current buff count: %zu\n", buffs.size());
    if (!AdditionalAbility1_isOn) return;
    printf("WhenKillEnemyBuff On\n");
    BuffEntry buff;
        buff.sourceId   = this->id;
        buff.uniqueId   = -1; // 固有IDは-1に設定
        buff.either     = BUFF;
        buff.buffId     = BUFFID_SEELE_ADDITIONAL1;
        buff.type       = BUFF_ELEMENT_DMG_ALL_UP;
        buff.IsChar     = true;
        buff.IsSkill    = true;
        buff.value      = 0.50f;
        buff.duration   = 3;
        buff.stack = 3;
        buff.durationType = DURATION_TYPE_TURN;
    
    printf("complete preparation\n");

    // 1. バフが既に存在するかを判定する
    BuffEntry* existingBuff = nullptr;
    for (auto& b : buffs) {
        if (b.buffId == buff.buffId) {
            existingBuff = &b;
            break; // 見つかったのでループを抜ける
        }
    }
    
    if(existingBuff != nullptr){
        printf("既存のバフが見つかりました。更新します。\n");
        removeBuffEffect(*existingBuff);
        // 値を更新
        existingBuff->value += buff.value;
        existingBuff->duration = buff.duration;
        printf("ecistingBuff-> duration %d\n", existingBuff->duration);
        if (existingBuff->value > (buff.value * buff.stack)) { // 元のbuff.valueは0.50fなので注意
            existingBuff->value = (0.50f * buff.stack);
            printf("超過したので上限の%.3fに丸めました\n", existingBuff->value);
        }
        applyBuffEffect(*existingBuff);
    } else {
        printf("バフが一つもない、または対象IDが存在しないため、新規追加します。\n");
        addBuff(buff);
    }

}
    
       

//昇格４ ===ここだけわからない===
void Seele::isZouhukuBuff(){
    if(zouhuku){
    BuffEntry buff;
        buff.sourceId   = this->id;
        buff.uniqueId   = -1; // 固有IDは-1に設定
        buff.either     = BUFF;
        buff.buffId     = BUFFID_SEELE_ADDITIONAL2;
        buff.type       = BUFF_QUANTUM_RES;
        buff.IsChar     = true;
        buff.IsSkill    = true;
        buff.value      = 0.25f;
        buff.duration   = 3;
        buff.stack      = 0;
        buff.durationType   = DURATION_TYPE_TURN;
        
        removeBuffByBuffId(buff.buffId);
        addBuff(buff);
    }

    
}

//戦闘スキルを使用したときにゼーレの速度25%ブースト　3ターン継続
void Seele::addSpeedBoostBySkill(){

    BuffEntry buff;
        buff.sourceId = this->id;   // Seele固有のID
        buff.uniqueId = -1; // 固有IDは-1に設定
        buff.either   = BUFF;
        buff.buffId   = BUFFID_SEELE_SKILL_SPD_BOOST;
        buff.type     = BUFF_SPD_UP;
        buff.IsChar   = true;
        buff.IsSkill   = true;
        buff.value    = 0.25f;
        buff.duration = 3;
        buff.stack    = 0;  
        buff.durationType = DURATION_TYPE_TURN;

        // 同じ光円錐からの同じバフだけ上書き
    removeBuffByBuffId(buff.buffId);
    addBuff(buff);       
}


//天賦　増幅状態のゼーレの与ダメがUP　軌跡レベルで変わる
void Seele::isGiftTrajectory()  {
    if(zouhuku){   
        BuffEntry buff;
            buff.sourceId = this->id;   // Seele固有のID
            buff.uniqueId = -1; // 固有IDは-1に設定
            buff.either   = BUFF;
            buff.buffId   = BUFFID_SEELE_GIFT_DMG_ALL_UP;
            buff.type     = BUFF_ELEMENT_DMG_ALL_UP;
            buff.IsChar   = true;
            buff.IsSkill   = true;
            buff.value    = GiftTrajectoryTable();
            buff.duration = 3;
            buff.stack    = 0;
            buff.durationType = DURATION_TYPE_TURN;

        // 同じ光円錐からの同じバフだけ上書き
        removeBuffByBuffId(buff.buffId);
        addBuff(buff);
    }
    
}

//追加ターンを呼ぶ main関数からか、BattleSimulatorかは謎 一旦BattleSimulator.cppから
void Seele::additionalTurn(){
    
    if(!oneMore){
        oneMore = true;
        remainingExtraTurn++;
        printf("onemore false\n");  
        printf("[additionalTurn]現在のremainingExtraTurnのスタック%d\n", remainingExtraTurn);
    }else{
        remainingExtraTurn++;
        printf("[additionalTurn]現在のremainingExtraTurnのスタック%d\n", remainingExtraTurn);
    }
}

void Seele::takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element){
    if(dmg < 0) dmg = 0;

    status.CurrentHp -= dmg;
    Status_ClampHp(&status);

    printf("[%s] %dダメージ -> %d/%d\n",
    name.c_str(), dmg, 
    status.CurrentHp, status.MaxHp);
}

//----------------------------------------------------------
//ダメージ倍率テーブル
//---------------------------------------------------------
// 通常攻撃 (Lv.1〜Lv.7)
float Seele::BasicTrajectoryTable() const {
    const float table[] = { 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f };
    return table[BasicTrajectory - 1];
}

// 戦闘スキル (Lv.1〜Lv.12)
float Seele::SkillTrajectoryTable() const {
    const float table[] = { 
        1.80f, 1.98f, 2.16f, 2.34f, 2.52f, 2.70f, 
        2.925f, 3.15f, 3.375f, 3.60f, 3.78f, 3.96f 
    };
    return table[SkillTrajectory - 1];
}

// 必殺技 (Lv.1〜Lv.12)
float Seele::UltTrajectoryTable() const {
    const float table[] = { 
        3.60f, 3.96f, 4.32f, 4.68f, 5.04f, 5.40f, 
        5.85f, 6.30f, 6.75f, 7.20f, 7.56f, 7.92f 
    };
    return table[UltTrajectory - 1];
}

// 天賦 (Lv.1〜Lv.12)
float Seele::GiftTrajectoryTable() const {
    // 40%, 44%, 48%, 52%, 56%, 60%, 65%, 70%, 75%, 80%, 84%, 88%
    const float table[] = { 0.40f, 0.44f, 0.48f, 0.52f, 0.56f, 0.60f, 0.65f, 0.70f, 0.75f, 0.80f, 0.84f, 0.88f };
    return table[GiftTrajectory - 1];
}



void Seele::useBasicAttack(Enemy& target, BattleContext& ctx, int select){

    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    /*
    if(isAdditionalTurn){
        printf("true\n");
    }

    if(isAdditionalTurn){
        printf("true\n");
    }
    */

    if(canFollowUp && !isAdditionalTurn) {
        canFollowUp =false; //追加攻撃フラグリセット
        printf("canFollowUp を false にしました。\n");        
    }
        


    if(path == lightCone->path) lightCone->onBasicAttack(this, ctx);

    
    Damage d;
    printf("[%s] 通常攻撃\n", name.c_str());
    //通常攻撃でエネルギーを回復
    gainEP(20.0f);

    float dmg_total = 0.0f;
    
    for(int i = 0; i < BasicAttackHitCount; i++){
        float basicTrajectry = 0.0f;
        switch(i){
            case 0: {basicTrajectry = BasicTrajectoryTable() * 0.30f;  printf("basicTrajectry0%.3f\n", basicTrajectry); break;}
            case 1: {basicTrajectry = BasicTrajectoryTable() * 0.70f;  printf("basicTrajectry0%.3f\n", basicTrajectry); break;}
            default: break;
        }
        srand((unsigned int) time(NULL));
        float roll = (float)rand()/(float)RAND_MAX;
        bool isCrit = false;

        if(roll < status.CritRate){
            printf("会心！！\n");
            isCrit = true;    
        }
        //ダメージ計算
        float dmg = d.Damage_calc(
            d.BaseDmg_calc(status.RealAtk, basicTrajectry, 0),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),//
            d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Basic_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,//
            status.Level, target.status.Def, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
            d.DMGTaken_calc(status.Fire_DMG_Taken, status.Basic_DMG_Taken),//
            d.DMG_Mitigation_Multiplier(target.buffs),
            d.BreakMulti_calc(target.status.Toughness),
            &target.getStatus()
        );
        BattleLog::addDamage(this->name, target.name, (int)dmg, isCrit,
            target.status.MaxHp, math.sub(target.status.CurrentHp, (int)dmg), target.status.MaxToughness,
            target.status.Toughness, status.MaxEP, status.CurrentEP, "basic");
        dmg_total += dmg;
    }
    if(!target.isToughnessBreak()){
        //靭性削り
        target.reduceToughness(10.0f, ELEMENT_QUANTUM, id);
    }
    BattleLog::addDamage(this->name, target.name, (int)dmg_total, false,
        target.status.MaxHp, math.sub(target.status.CurrentHp, (int)dmg_total), target.status.MaxToughness,
        target.status.Toughness, status.MaxEP, status.CurrentEP, "basic_total");
    target.takeDamage((int)dmg_total, ELEMENT_QUANTUM, this->id, "basic", ctx);

    //=======初めて靭性破壊をしたときの光円錐の追加効果=================
    if(target.isToughnessBreak()){
        printf("A\n");
        for(int i = 0; i < (int)party.size(); i++){
            printf("A[%d]\n", i);
            if(party[i]->path == party[i]->lightCone->path){
                printf("[lightcone BreakEff]%d回\n",i);
                party[i]->lightCone->onBreakEff(party[i], ctx);
            }
        }
    }
    //=========================================================




   if(!target.isAlive()){  
        printf("[WhenkillEnemyBuff]\n");
        WhenKillEnemyBuff();
        if(path == lightCone->path){
            lightCone->onKill(this, ctx);   // ← LightConeに追加
        }
        
        //追加ターン
        if(!isAdditionalTurn) {
            zouhuku = true;
            printf("Flag Up [additionalTurnFlag]\n");
            isZouhukuBuff();//昇格４
            isGiftTrajectory();//天賦
            additionalTurn();
            zouhuku = false;
            return;
        }
    }

}



void Seele::useSkill(Enemy& target, BattleContext& ctx, int select){
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
/*
    if(isAdditionalTurn){
        printf("true\n");
    }

    if(isAdditionalTurn){
        printf("true\n");
    }
    
*/
    if(canFollowUp && !isAdditionalTurn) {
        canFollowUp =false; //追加攻撃フラグリセット
        printf("canFollowUp を false にしました。\n");        
    }

    if(path == lightCone->path) lightCone->onSkill(this, ctx);


    printf("[%s] スキル:\n", name.c_str());
    addSpeedBoostBySkill();

    Damage d;
    //エネルギー回復
    gainEP(30.0f);
    
    float dmg_total =0;

    for(int i = 0; i < SkillkHitCount; i++){
        float skillTrajectry = 0.0f;
        switch(i){
            case 0: {skillTrajectry = SkillTrajectoryTable() * 0.20f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
            case 1: {skillTrajectry = SkillTrajectoryTable() * 0.10f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
            case 2: {skillTrajectry = SkillTrajectoryTable() * 0.10f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
            case 3: {skillTrajectry= SkillTrajectoryTable() * 0.60f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
            default: break;
        }
        srand((unsigned int) time(NULL));
        float roll = (float)rand()/(float)RAND_MAX;
        bool isCrit = false;

        if(roll < status.CritRate){
            printf("会心！！\n");
            isCrit = true;    
        }
    
        float dmg = d.Damage_calc(
            d.BaseDmg_calc(status.RealAtk, skillTrajectry, 0),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
            d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Skill_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,
            status.Level,  target.status.Def, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
            d.DMGTaken_calc(status.Fire_DMG_Taken, status.Skill_DMG_Taken),
            d.DMG_Mitigation_Multiplier(buffs),
            d.BreakMulti_calc(target.status.Toughness),
            &target.getStatus()
        );
        BattleLog::addDamage(this->name, target.name, (int)dmg, isCrit,
            target.status.MaxHp, math.sub(target.status.CurrentHp, (int)dmg), target.status.MaxToughness,
            target.status.Toughness, status.MaxEP, status.CurrentEP, "skill");
        dmg_total += dmg;   
    }

    if(!target.isToughnessBreak()){
        //靭性削り
        target.reduceToughness(20.0f, ELEMENT_QUANTUM, id);
    }
    BattleLog::addDamage(this->name, target.name, (int)dmg_total, false,
        target.status.MaxHp, math.sub(target.status.CurrentHp, (int)dmg_total), target.status.MaxToughness,
        target.status.Toughness, status.MaxEP, status.CurrentEP, "skill_total");
    target.takeDamage((int)dmg_total, ELEMENT_QUANTUM, this->id, "skill", ctx);
    

    //=======初めて靭性破壊をしたときの光円錐の追加効果=================
    if(target.isToughnessBreak()){
        for(int i = 0; i < party.size(); i++){
            printf("A[%d]\n", i);
            if(party[i]->path == party[i]->lightCone->path){
                printf("[lightcone BreakEff]%d回",i);
                party[i]->lightCone->onBreakEff(party[i], ctx);
            }
            printf("a[%d]\n", i);
        }
    }
    //=========================================================



    if(path == lightCone->path) lightCone->onSkillEnd(this, ctx);

    if(!target.isAlive()){  
        printf("[WhenkillEnemyBuff]\n");
        WhenKillEnemyBuff();
        if(path == lightCone->path){
            lightCone->onKill(this, ctx);   // ← LightConeに追加
        }
        //追加ターン
        if(!isAdditionalTurn){
            zouhuku = true;
            printf("Flag Up [additionalTurnFlag]\n");
            isZouhukuBuff();//昇格４
            isGiftTrajectory();//天賦
            additionalTurn();
            zouhuku = false;
            return;
        }
    }

}



void Seele::useSkillByAttack(std::vector<Enemy*>& target, BattleContext& ctx, int select)
{
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    
    // ===== ガード =====
    if(target.empty() && enemies.empty()){
        printf("[Seele useSkillByAttack] 対象なし\n");
        return;
    }

    // ===== target 内の生存確認 =====
    std::vector<Enemy*> aliveTargets;
    for(Enemy* e : target){
        if(e && e->isAlive()) aliveTargets.push_back(e);
    }

    if(aliveTargets.empty()){
        // target が全滅 → enemies 全体から最小HPの生存敵を探す
        printf("[Seele useSkillByAttack] target全滅 → 代替を探す\n");

        Enemy* subTarget = nullptr;
        int minSubHp = INT_MAX;

        for(Enemy* e : enemies){
            if(!e || !e->isAlive()) continue;

            // target に含まれていない敵を対象にする
            bool inTarget = false;
            for(Enemy* t : target){
                if(e == t){ inTarget = true; break; }
            }

            if(!inTarget && e->status.CurrentHp < minSubHp){
                minSubHp  = e->status.CurrentHp;
                subTarget = e;
            }
        }

        if(subTarget){
            printf("[Seele] 代替追撃対象: %s HP=%d\n",
                subTarget->name.c_str(), subTarget->status.CurrentHp);
            useSkillByAttackZero(*subTarget, ctx, select);
        } else {
            // enemies 全体も全滅
            printf("[Seele] 全敵が倒れているため追撃なし\n");
        }

    } else {
        // target に生存している敵がいる → 最小HP の敵を攻撃
        Enemy* minEnemy = aliveTargets[0];
        int minHp = aliveTargets[0]->status.CurrentHp;

        for(int i = 1; i < (int)aliveTargets.size(); i++){
            if(aliveTargets[i]->status.CurrentHp < minHp){
                minHp    = aliveTargets[i]->status.CurrentHp;
                minEnemy = aliveTargets[i];
            }
        }

        printf("[Seele] 追撃対象（最小HP）: %s HP=%d\n",
            minEnemy->name.c_str(), minEnemy->status.CurrentHp);
        useSkillByAttackMin(*minEnemy, ctx, select);
    }

}



void Seele::useSkillByAttackMin(Enemy& target, BattleContext& ctx, int select){
    
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    if(!canFollowUp) {printf("[useSkillByAttackMin] return"); return;}

    printf("[%s] スキル:追加攻撃\n", name.c_str());
    addSpeedBoostBySkill();
    if(path == lightCone->path) lightCone->onSkill(this, ctx);

    
    Damage d;
    //エネルギー回復
    gainEP(30.0f);

    float dmg_total =0;

    for(int i = 0; i < SkillkHitCount; i++){
        float skillTrajectry = 0.0f;
        switch(i){
            case 0: {skillTrajectry = SkillTrajectoryTable() * 0.20f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
            case 1: {skillTrajectry = SkillTrajectoryTable() * 0.10f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
            case 2: {skillTrajectry = SkillTrajectoryTable() * 0.10f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
            case 3: {skillTrajectry= SkillTrajectoryTable() * 0.60f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
            default: break;
        }
        srand((unsigned int) time(NULL));
        float roll = (float)rand()/(float)RAND_MAX;
        bool isCrit = false;

        if(roll < status.CritRate){
            printf("会心！！\n");
            isCrit = true;    
        }
    
        float dmg = d.Damage_calc(
            d.BaseDmg_calc(status.RealAtk, skillTrajectry, 0),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
            d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Skill_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,
            status.Level,  target.status.Def, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
            d.DMGTaken_calc(status.Fire_DMG_Taken, status.Skill_DMG_Taken),
            d.DMG_Mitigation_Multiplier(buffs),
            d.BreakMulti_calc(target.status.Toughness),
            &target.getStatus()
        );
        BattleLog::addDamage(this->name, target.name, (int)dmg, isCrit,
            target.status.MaxHp, math.sub(target.status.CurrentHp, (int)dmg), target.status.MaxToughness,
            target.status.Toughness, status.MaxEP, status.CurrentEP, "skill");
        dmg_total +=dmg;
    }

    if(!target.isToughnessBreak()){
        //靭性削り
        target.reduceToughness(20.0f, ELEMENT_QUANTUM, id);
    }

    BattleLog::addDamage(this->name, target.name, (int)dmg_total, false,
        target.status.MaxHp, math.sub(target.status.CurrentHp, (int)dmg_total), target.status.MaxToughness,
        target.status.Toughness, status.MaxEP, status.CurrentEP, "skill_total");
    target.takeDamage((int)dmg_total, ELEMENT_QUANTUM, this->id, "skill", ctx);
    

    //=======初めて靭性破壊をしたときの光円錐の追加効果=================
    if(target.isToughnessBreak()){
        for(int i = 0; i < party.size(); i++){
            if(party[i]->path == party[i]->lightCone->path){
                printf("[lightcone BreakEff]%d回",i);
                party[i]->lightCone->onBreakEff(party[i], ctx);
            }
        }
    }
    //=========================================================
    
    //エネルギー回復
    gainEP(30.0f);
    if(path == lightCone->path) lightCone->onSkillEnd(this, ctx);

    if(!target.isAlive()){
        zouhuku = true;
        WhenKillEnemyBuff();
        if(path == lightCone->path){
            lightCone->onKill(this, ctx);   // ← LightConeに追加
        }
        isGiftTrajectory();//天賦
        isZouhukuBuff();//昇格４
        additionalTurn();

        printf("[debug] : useSkillByAttackZero remainingExtraTurn = %d\n", remainingExtraTurn);
        zouhuku = false;
    }
}

void Seele::useSkillByAttackZero(Enemy& target, BattleContext& ctx, int select){

    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    if(!canFollowUp) {printf("[useSkillByAttackZero] return"); return;}
    printf("[%s] スキル:追加攻撃\n", name.c_str());
    addSpeedBoostBySkill();
    
    if(path == lightCone->path) lightCone->onSkill(this, ctx);

    Damage d;
    //エネルギー回復
    gainEP(30.0f);

    float dmg_total =0;

   for(int i = 0; i < SkillkHitCount; i++){
        float skillTrajectry = 0.0f;
        switch(i){
            case 0: {skillTrajectry = SkillTrajectoryTable() * 0.20f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
            case 1: {skillTrajectry = SkillTrajectoryTable() * 0.10f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
            case 2: {skillTrajectry = SkillTrajectoryTable() * 0.10f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
            case 3: {skillTrajectry= SkillTrajectoryTable() * 0.60f;  printf("skillTrajectry0%.3f\n", skillTrajectry); break;}
            default: break;
        }
        srand((unsigned int) time(NULL));
        float roll = (float)rand()/(float)RAND_MAX;
        bool isCrit = false;

        if(roll < status.CritRate){
            printf("会心！！\n");
            isCrit = true;    
        }
    
        float dmg = d.Damage_calc(
            d.BaseDmg_calc(status.RealAtk, skillTrajectry, 0),
            d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
            d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Skill_DMG_Boost),
            d.WeakMultiplier(status.Weaken),
            d.DamageCalc_defMultiplier(target.status.Level,
            status.Level,  target.status.Def, 0.0f, status.def_Ignore),
            d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
            d.DMGTaken_calc(status.Fire_DMG_Taken, status.Skill_DMG_Taken),
            d.DMG_Mitigation_Multiplier(buffs),
            d.BreakMulti_calc(target.status.Toughness),
            &target.getStatus()
        );
        BattleLog::addDamage(this->name, target.name, (int)dmg, isCrit,
            target.status.MaxHp, math.sub(target.status.CurrentHp, (int)dmg), target.status.MaxToughness,
            target.status.Toughness, status.MaxEP, status.CurrentEP, "skill");
        dmg_total += dmg;
        
    }

    if(!target.isToughnessBreak()){
        //靭性削り
        target.reduceToughness(10.0f, ELEMENT_QUANTUM, id);
    }
    BattleLog::addDamage(this->name, target.name, (int)dmg_total, false,
        target.status.MaxHp, math.sub(target.status.CurrentHp, (int)dmg_total), target.status.MaxToughness,
        target.status.Toughness, status.MaxEP, status.CurrentEP, "skill_total");
    target.takeDamage((int)dmg_total, ELEMENT_QUANTUM, this->id, "skill", ctx);

    if(path == lightCone->path) lightCone->onSkillEnd(this, ctx);
    

    //=======初めて靭性破壊をしたときの光円錐の追加効果=================
    if(target.isToughnessBreak()){
        for(int i = 0; i < party.size(); i++){
            if(party[i]->path == party[i]->lightCone->path){
                printf("[lightcone BreakEff]%d回",i);
                party[i]->lightCone->onBreakEff(party[i], ctx);
            }
        }
    }
    //=========================================================

    if(path == lightCone->path) lightCone->onSkillEnd(this, ctx);

    if(!target.isAlive()){
        zouhuku = true;
        WhenKillEnemyBuff();
        if(path == lightCone->path){
            lightCone->onKill(this, ctx);   // ← LightConeに追加
        }
       
        isGiftTrajectory();//天賦
        isZouhukuBuff();//昇格４
        additionalTurn();
        
        printf("[debug] : useSkillByAttackZero remainingExtraTurn = %d\n", remainingExtraTurn);
        zouhuku = false;
    }    
} 



void Seele::useUltimate(Enemy& target, BattleContext& ctx, int select){
    std::vector<Character*>& party = ctx.getParty();
    //-----確定で増幅状態になる------
    zouhuku = true;
    isGiftTrajectory();
    isZouhukuBuff();//昇格４
    zouhuku = false;
    //-----------------------------
    
    if(path == lightCone->path) lightCone->onUltimate(this, ctx);
    printf("[%s] 奥義：乱れ蝶\n", name.c_str());
    Damage d;
    //エネルギー消費
    consumeEP();
    //エネルギー回復
    gainEP(5.0f);

    srand((unsigned int) time(NULL));
    float roll = (float)rand()/(float)RAND_MAX;
    bool isCrit = false;

    if(roll < status.CritRate){
        printf("会心！！\n");
        isCrit = true;    
    }

    //奥義ダメージ(単体攻撃・高倍率)
    float dmg = d.Damage_calc(
        d.BaseDmg_calc(status.RealAtk, UltTrajectoryTable(), 0),
        d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
        d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Ult_DMG_Boost),
        d.WeakMultiplier(status.Weaken),
        d.DamageCalc_defMultiplier(target.status.Level,
        status.Level,  target.status.Def, 0.0f, status.def_Ignore),
        d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
        d.DMGTaken_calc(status.Fire_DMG_Taken, status.Ult_DMG_Taken),
        d.DMG_Mitigation_Multiplier(buffs),
        d.BreakMulti_calc(target.status.Toughness),
        &target.getStatus()
    );

    if(!target.isToughnessBreak()){
        //靭性削り
        target.reduceToughness(30.0f, ELEMENT_QUANTUM, id);
    }
    BattleLog::addDamage(this->name, target.name, (int)dmg, isCrit,
        target.status.MaxHp, math.sub(target.status.CurrentHp, (int)dmg), target.status.MaxToughness,
        target.status.Toughness, status.MaxEP, status.CurrentEP, "ult");
    target.takeDamage(dmg, ELEMENT_QUANTUM, this->id, "ult", ctx);

    //=======初めて靭性破壊をしたときの光円錐の追加効果=================
    if(target.isToughnessBreak()){
        for(int i = 0; i < party.size(); i++){
            if(party[i]->path == party[i]->lightCone->path){
                printf("[lightcone BreakEff]%d回",i);
                party[i]->lightCone->onBreakEff(party[i], ctx);
            }
        }
    }
    //=========================================================

    if(path == lightCone->path) lightCone->onUltimateEnd(this, ctx);

    if(!target.isAlive()){
        WhenKillEnemyBuff();
        if(path == lightCone->path){
            lightCone->onKill(this, ctx);   // ← LightConeに追加
        }
            additionalTurn();
    }
}


void Seele::onTurnStart(Enemy& target, BattleContext& ctx, int select) {
    // ターン開始時の処理（なければ空でOK）
}

void Seele::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select){
    //if(canFollowUp) { printf("[onTurnEnd]true\n"); return;}
    //else{printf("[onTurnEnd] false\n");}
    printf("[onTurnEnd] debug\n");
    if(targets.empty()){
        printf("empty\n");
    }
    for(auto& target: targets){
        printf("[auto debug]\n");
    }

    if(!canFollowUp){
        for(auto& target : targets){
            printf("[onTurnEnd] %d, %d\n", target->status.CurrentHp, target->status.MaxHp);
            if(target->status.CurrentHp < (target->status.MaxHp * 0.50f)){
                printf("[Seele onTurnEnd] canFollowUp が立った\n");
                canFollowUp = true;
                useSkillByAttack(targets, ctx, select);
                break;
            }
        }
    }else{
        printf("[Seele onTurnEnd] canFollowUP 使攻撃なし\n");
    }
}

void Seele::onTakeDamaged(Enemy& target, BattleContext& ctx, int select) {
    // ダメージを受けたときの処理（なければ空でOK）
}