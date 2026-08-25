#include <cstdio>
#include <ctime>

#include "Himeko.h"
#include "../../battle/BattleLog.h"
#include "../../common/DoTCalc.h"
#include "../../battle/DamageCalc.h"
#include "../../battle/BattleSimulator.h"
#include "../../loader/JsonLoader.h"
#include "../../battle/BattleContext.h"





Himeko::Himeko(){
    //Character基底クラスのメンバを設定
    name = "Himeko";
    id   = JsonLoader::nameToId(name);
    element = ELEMENT_FIRE;
    path = PATH_ERUDITION;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化

    //固有ステート初期化
        trailblazingCharges = 0;
        canFollowUp         = false;
    //ステータスはCharacterFactory::create()で注入されるので
    //設定しない
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    BasicTrajectory = 1; //1~ 7
    SkillTrajectory_Main = 2;//1~ 12
    SkillTrajectory_Sub = 2;
    UltTrajectory = 3;//1~ 12
    GiftTrajectory = 2;//1~ 12
    SecretTrajectory = false;//bool型

    BasicAttackHitCount = 2;
    SkillHitCount_Main = 7;
    SkillHitCount_Sub  = 3;
    UltHitCount         = 1;
    TriggerFollowHitCount = 4;

    AdditionalAbility1_isOn = true;//昇格2 true or false
    AdditionalAbility2_isOn = true;//昇格4 true or false
    AdditionalAbility3_isOn = true;//昇格6 true or false

    
}

Himeko::~Himeko(){
    //何もしない
}

//----------------------------------------------------------
//ダメージ倍率テーブル
//---------------------------------------------------------
float Himeko::BasicTrajectoryTable() const {
    // Lv.1～Lv.7: 50%, 60%, 70%, 80%, 90%, 100%, 110%
    const float table[] = { 0.50f, 0.60f, 0.70f, 0.80f, 0.90f, 1.00f, 1.10f };
    return table[BasicTrajectory - 1];
}

float Himeko::SkillTrajectoryTable(std::string damage) const {
    // Lv.1～Lv.12 (Lv.11は欠番のためLv.10の値を代入想定)
    // 単体: 100, 110, 120, 130, 140, 150, 162, 175, 187, 200, 200, 220
    // 隣接: 40, 44, 48, 52, 56, 60, 65, 70, 75, 80, 80, 88
    const float singleTable[] = { 1.00f, 1.10f, 1.20f, 1.30f, 1.40f, 1.50f, 1.62f, 1.75f, 1.87f, 2.00f, 2.00f, 2.20f };
    const float multiTable[]  = { 0.40f, 0.44f, 0.48f, 0.52f, 0.56f, 0.60f, 0.65f, 0.70f, 0.75f, 0.80f, 0.80f, 0.88f };
    
    if (damage == "single") return singleTable[SkillTrajectory_Main - 1];
    if (damage == "multi")  return multiTable[SkillTrajectory_Sub - 1];
    return 0.0f;
}

float Himeko::UltTrajectoryTable() const {
    // Lv.1～Lv.12: 138, 147, 156, 165, 174, 184, 195, 207, 218, 230, 239, 248
    const float table[] = { 1.38f, 1.472f, 1.564f, 1.656f, 1.748f, 1.84f, 1.955f, 2.07f, 2.185f, 2.30f, 2.392f, 2.484f };
    return table[UltTrajectory - 1];
}

float Himeko::GiftTrajectoryTable() const {
    // Lv.1～Lv.12: 70, 77, 84, 91, 98, 105, 113, 122, 131, 140, 140, 154
    const float table[] = { 0.70f, 0.77f, 0.84f, 0.91f, 0.98f, 1.05f, 1.1375f, 1.225f, 1.3125f, 1.40f, 1.47f, 1.54f };
    return table[GiftTrajectory - 1];
}

//-------------------------------------------------
//追加能力１，２，３  trueの時だけ　コンストラクタで設定する
//-----------------------------------------------
//追加能力１
void Himeko::HimekoAdditional1(Enemy& target){
    float realchance = CalcRealChance(0.50f, status.EffectHit, target.status.EffectRes, target.status.BurnRes);
    srand((unsigned int) time(NULL));
    float roll = (float)rand()/(float)RAND_MAX;
    if(roll <= realchance){
        printf("[%s] skillDbuff\n", name.c_str());
        BuffEntry buff;
            buff.sourceId = this->id;   // Himeko固有のID
            buff.uniqueId = -1; 
            buff.either   = DEBUFF;
            buff.buffId   = DEBUFFID_HIMEKO_ADDITIONAL1;
            buff.type     = BUFF_DEBUFF_MAX;
            buff.IsChar     = true;
            buff.IsSkill   = true;
            buff.value    = 0.30f;
            buff.duration = 2;
            buff.stack   = 0;
            buff.durationType = DURATION_TYPE_TURN;
        
        target.removeBuffByBuffId(buff.buffId);
        printf("[HimekoAdditional1]\n");
        target.addBuff(buff);
    }
}


//追加能力２    
bool Himeko::hasBurnOrHimekoDebuff(const Enemy& target) const {
    for(const auto& buff : target.buffs){
        if(buff.type == DEBUFF_BURN ||
           buff.buffId == DEBUFFID_HIMEKO_ADDITIONAL1){
            return true;
        }
    }
    return false;
}


//追加能力３

void Himeko::applyAdditional3Boost(){
    printf("[昇格６適用前%s 会心率] : %.2f\n", name.c_str(), status.CritRate);
    if(!AdditionalAbility3_isOn || !isHpAbove80()) {
        for(size_t i = 0; i < this->buffs.size(); i++){
            if(buffs[i].buffId == BUFFID_HIMEKO_ADDITIONAL3){
                removeBuffByBuffId(BUFFID_HIMEKO_ADDITIONAL3);
            }
        }
        return;
    }

    BuffEntry buff;
        buff.sourceId = this->id;   // Himeko固有のID
        buff.uniqueId = -1;
        buff.either     = BUFF;
        buff.buffId     = BUFFID_HIMEKO_ADDITIONAL3;
        buff.type       = BUFF_CRIT_RATE_UP;
        buff.IsChar      = true;
        buff.IsSkill    = true;
        buff.value      = 0.15f;
        buff.duration   = -1;
        buff.stack      = 0;
        buff.durationType = DURATION_TYPE_FOREVER;
    removeBuffByBuffId(buff.buffId);
    addBuff(buff);

    
    //Status_ClampCrit(&status);   // 会心率を1.0fにクランプ 
    printf("[昇格6] HP80%%以上 → 会心率 +15%%\n");
    printf("[昇格６適用後%s 会心率] : %.2f\n", name.c_str(), status.CritRate);
    return ;
}


bool Himeko::isHpAbove80() const {
    if(status.MaxHp <= 0) return false;
    float hpRate = (float)status.CurrentHp / (float)status.MaxHp;
    return hpRate >= 0.80f;
}

void Himeko::takeDamage(int dmg, Unit_ID id, Unit_ID enemy_id, BattleContext& ctx, Element element){
    if(dmg < 0) dmg = 0;

    status.CurrentHp -= dmg;
    applyAdditional3Boost();
    Status_ClampHp(&status);

    if(status.CurrentHp == 0){
        
    }

    printf("[%s] %dダメージ -> %d/%d\n",
    name.c_str(), dmg, 
    status.CurrentHp, status.MaxHp);
}

//---------------------------------------------------------
//通常攻撃、スキル、ウルト、天賦詳細
//---------------------------------------------------------

void Himeko::useBasicAttack(Enemy& target, BattleContext& ctx, int select){
    
    std::vector<Character*> party = ctx.getParty();
    std::vector<Enemy*> enemies = ctx.getEnemies();

    if(path == lightCone->path) lightCone->onBasicAttack(this, ctx);
    // ===== 昇格6：HP80%以上なら会心率+15% =====
    applyAdditional3Boost();
    Damage d;
    printf("[%s] 通常攻撃\n", name.c_str());
    //通常攻撃でエネルギーを回復
    gainEP(20.0f);
    
    if(!target.isTargetable()){
        BattleLog::addDamage(this->name, target.name, 0, false,
            target.status.MaxHp, target.status.CurrentHp, target.status.MaxToughness,
            target.status.Toughness, status.MaxEP, status.CurrentEP, "basic");
        
    }
    else
    {
        float dmg_total = 0.0f;

        for(int i = 0; i < BasicAttackHitCount; i++){
            float basicTrajectry = 0.0f;
            switch(i){
                case 0: {basicTrajectry = BasicTrajectoryTable() * 0.40f;  printf("basicTrajectry%.3f\n", basicTrajectry); break;}
                case 1: {basicTrajectry = BasicTrajectoryTable() * 0.60f;  printf("basicTrajectry%.3f\n", basicTrajectry); break;}
                default: break;
            }
            srand((unsigned int) time(NULL));
            float roll = (float)rand()/(float)RAND_MAX;
            bool isCrit = false;

            if(roll < status.CritRate){
                printf("%.3f\n", status.CritRate);
                
                printf("会心！！\n");
                isCrit = true;    
            }

            //ダメージ計算
            float dmg = d.Damage_calc(
                d.BaseDmg_calc(status.RealAtk, basicTrajectry, 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Basic_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(target.status.Level,
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                //次は属性耐性係数から
                d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
                d.DMGTaken_calc(status.Fire_DMG_Taken, status.Basic_DMG_Taken),
                d.DMG_Mitigation_Multiplier(target.buffs),
                d.BreakMulti_calc(target.status.Toughness),
                &target.getStatus()
            );

            BattleLog::addDamage(this->name, target.name, (int)dmg, isCrit,
                target.status.MaxHp, math.sub(target.status.CurrentHp, dmg), target.status.MaxToughness,
                target.status.Toughness, status.MaxEP, status.CurrentEP, "basic");

            dmg_total += dmg;
        }

        if(!target.isToughnessBreak()){
            //靭性削り
            target.reduceToughness(10.0f, ELEMENT_FIRE, id);
        }
        
        BattleLog::addDamage(this->name, target.name, (int)dmg_total, false,
            target.status.MaxHp, math.sub(target.status.CurrentHp, dmg_total), target.status.MaxToughness,
            target.status.Toughness, status.MaxEP, status.CurrentEP, "basic_total");
        target.takeDamage((int)dmg_total, ELEMENT_FIRE, this->id, "basic", ctx);
    }
    
    for(int i = 0; i < party.size(); i++){
        if(party[i]->path == party[i]->lightCone->path && target.isToughnessBreak())
            party[i]->lightCone->onBreakEff(party[i], ctx);
    }
    
    

    // ===== 昇格6：HP80%以上なら会心率+15% =====
    applyAdditional3Boost();

    if(path == lightCone->path) lightCone->onBasicAttackEnd(this, ctx);
    if(AdditionalAbility1_isOn){
        HimekoAdditional1(target);   
    }

    if(!target.isAlive()){
        if(path == lightCone->path){
            lightCone->onKill(this, ctx);   // ← LightConeに追加
        }
    }


    //敵が弱点撃破されていたら炎核スタックを積む
    if(target.isToughnessBreak()){
        trailblazingCharges++;
        printf("[%s] 炎核スタック: %d / 3\n", 
            name.c_str(), trailblazingCharges);
        //スタックが3になったら追撃フラグを立てる
        if(trailblazingCharges >= 3){
            canFollowUp         = true;
            trailblazingCharges = 0;
        }
    }
    //追撃が発動できるなら発動
    if(canFollowUp){
        triggerFollowUp(target, ctx, select);
    }

}

void Himeko::useSkill(Enemy& target, BattleContext& ctx, int select){
    std::vector<Character*> party = ctx.getParty();
    std::vector<Enemy*> enemies = ctx.getEnemies();
    BattleSimulator& sim = ctx.getBattleSimulator();

    if(path == lightCone->path) lightCone->onSkill(this, ctx);
    printf("[%s] スキル:灼熱の波動\n", name.c_str());

    Damage d;
    //エネルギー回復
    gainEP(30.0f);
    std::vector<Enemy*> targets = ctx.getAdjacentTargets(&target, ctx, select);
    //スキルダメージ(全体攻撃)

    // ===== 昇格6：HP80%以上なら会心率+15% =====
    applyAdditional3Boost();
    printf("[%s 会心率] : %.2f\n", name.c_str(), status.CritRate);

    
    float dmgBoostAdd = 0.0f;
    if(AdditionalAbility2_isOn){
        if(hasBurnOrHimekoDebuff(target)){
            dmgBoostAdd = 0.20f;
            status.Skill_DMG_Boost += dmgBoostAdd;
            printf("[昇格4] 燃焼/デバフ確認 → スキルダメージ +20%% [%.2f]\n", status.Skill_DMG_Boost);
        }
    }

    if(!target.isTargetable()){
        BattleLog::addDamage(this->name, target.name, 0, false,
            target.status.CurrentHp, target.status.MaxHp, target.status.MaxToughness,
            target.status.Toughness, status.MaxEP, status.CurrentEP, "skill");
    }
    else
    {

        float dmg_total = 0;

        for(int i = 0; i < SkillHitCount_Main; i++){
            float skillTrajectry = 0.0f;
            switch(i){
                case 0: {skillTrajectry = SkillTrajectoryTable("single") * 0.20f;  printf("SkillTrajectry%.3f\n", skillTrajectry); break;}
                case 1: {skillTrajectry= SkillTrajectoryTable("single") * 0.20f;  printf("SkillTrajectry%.3f\n", skillTrajectry); break;}
                case 2: {skillTrajectry = SkillTrajectoryTable("single") * 0.05f;  printf("SkillTrajectry%.3f\n", skillTrajectry); break;}
                case 3: {skillTrajectry= SkillTrajectoryTable("single") * 0.05f;  printf("SkillTrajectry%.3f\n", skillTrajectry); break;}
                case 4: {skillTrajectry = SkillTrajectoryTable("single") * 0.05f;  printf("SkillTrajectry%.3f\n", skillTrajectry); break;}
                case 5: {skillTrajectry= SkillTrajectoryTable("single") * 0.05f;  printf("SkillTrajectry%.3f\n", skillTrajectry); break;}
                case 6: {skillTrajectry = SkillTrajectoryTable("single") * 0.40f;  printf("SkillTrajectry%.3f\n", skillTrajectry); break;}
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
                status.Level, target.status.Def, 0.0f, status.def_Ignore),
                //次は属性耐性係数から
                d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
                d.DMGTaken_calc(status.Fire_DMG_Taken, status.Skill_DMG_Taken),
                d.DMG_Mitigation_Multiplier(target.buffs),
                d.BreakMulti_calc(target.status.Toughness),
                &target.getStatus()
            );
            BattleLog::addDamage(this->name, target.name, (int)dmg, isCrit,
                target.status.MaxHp, math.sub(target.status.CurrentHp, dmg), target.status.MaxToughness,
                target.status.Toughness, status.MaxEP, status.CurrentEP, "skill");
            dmg_total += dmg;   

        }
        if(!target.isToughnessBreak()){
            //靭性削り
            target.reduceToughness(20.0f, ELEMENT_FIRE, id);
        }
        BattleLog::addDamage(this->name, target.name, (int)dmg_total, false,
            target.status.MaxHp, math.sub(target.status.CurrentHp, dmg_total), target.status.MaxToughness,
            target.status.Toughness, status.MaxEP, status.CurrentEP, "skill_total");
        target.takeDamage((int)dmg_total, ELEMENT_FIRE, this->id, "skill", ctx);
    }

    status.Skill_DMG_Boost -= dmgBoostAdd;

    //========================================
    //弱点撃破されたときに光円錐からのバフを受けるだけの処理　　このfor文の中には
    //光円錐からのoverride処理を置く可能性がある　　　
    //===================================
    for(int i = 0; i < party.size(); i++){
        if(party[i]->path == party[i]->lightCone->path && target.isToughnessBreak())
            party[i]->lightCone->onBreakEff(party[i], ctx);
    }


    HimekoAdditional1(target);
     // ===== 昇格6：HP80%以上なら会心率+15% =====
    applyAdditional3Boost();

    for(auto t : targets){

        if(!t->isTargetable()){
            BattleLog::addDamage(this->name, t->name, 0, false,
                t->status.CurrentHp, t->status.MaxHp, t->status.MaxToughness,
                t->status.Toughness, status.MaxEP, status.CurrentEP, "skill");
        }
        else
        {

            float dmgBoostAdd = 0.0f;
            if(AdditionalAbility2_isOn){
                if(hasBurnOrHimekoDebuff(*t)){
                    dmgBoostAdd = 0.20f;
                    status.Skill_DMG_Boost += dmgBoostAdd;
                    printf("[昇格4] 燃焼/デバフ確認 → スキルダメージ +20%% [%.2f]\n", status.Skill_DMG_Boost);
                }
            }

            float dmg_total =0;

            for(int i = 0; i < SkillHitCount_Sub; i++){
                float skillTrajectry = 0.0f;
                switch(i){
                    case 0: {skillTrajectry = SkillTrajectoryTable("multi") * 0.20f;  printf("SkillTrajectry%.3f\n", skillTrajectry); break;}
                    case 1: {skillTrajectry= SkillTrajectoryTable("multi") * 0.20f;  printf("SkillTrajectry%.3f\n", skillTrajectry); break;}
                    case 2: {skillTrajectry = SkillTrajectoryTable("multi") * 0.60f;  printf("SkillTrajectry%.3f\n", skillTrajectry); break;}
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
                d.DamageCalc_defMultiplier(t->status.Level,
                status.Level, t->status.RealDef, 0.0f, status.def_Ignore),
                //次は属性耐性係数から
                d.AttributeRes_calc(t->status.Fire_RES, status.Fire_RES_PEN),
                d.DMGTaken_calc(status.Fire_DMG_Taken, status.Skill_DMG_Taken),
                d.DMG_Mitigation_Multiplier(t->buffs),
                d.BreakMulti_calc(t->status.Toughness),
                &t->getStatus()
            );
            BattleLog::addDamage(this->name, t->name, (int)dmg, isCrit,
                t->status.MaxHp, math.sub(t->status.CurrentHp, dmg), t->status.MaxToughness,
                t->status.Toughness, status.MaxEP, status.CurrentEP, "skill");
            dmg_total += dmg;
            
            }

            if(t->isToughnessBreak()){
                //靭性削り
                t->reduceToughness(10.0f, ELEMENT_FIRE, id);
            }
            BattleLog::addDamage(this->name, t->name, (int)dmg_total, false,
                t->status.MaxHp, math.sub(t->status.CurrentHp, dmg_total), t->status.MaxToughness,
                t->status.Toughness, status.MaxEP, status.CurrentEP, "skill_total");
            t->takeDamage((int)dmg_total, ELEMENT_FIRE, this->id,  "skill", ctx);
            
            status.Skill_DMG_Boost -= dmgBoostAdd;

            for(int i = 0; i < party.size(); i++){
                if(party[i]->path == party[i]->lightCone->path && t->isToughnessBreak())
                party[i]->lightCone->onBreakEff(party[i], ctx);
            }

            HimekoAdditional1(*t);
            // ===== 昇格6：HP80%以上なら会心率+15% =====
            applyAdditional3Boost();
        }
        if(path == lightCone->path) lightCone->onSkillEnd(this, ctx);
        
        for(auto t: targets){
            if(!t->isAlive()){
                if(path == lightCone->path){
                    lightCone->onKill(this, ctx);   // ← LightConeに追加
                    break;
                }
            }
        }
    }

    if(canFollowUp){
        triggerFollowUp(target, ctx, select);
    }
    


}

void Himeko::useUltimate(Enemy& target, BattleContext& ctx, int select){
    std::vector<Character*> party = ctx.getParty();
    std::vector<Enemy*> enemies = ctx.getEnemies();
   
    if(path == lightCone->path) lightCone->onUltimate(this, ctx);

    printf("[%s] 奥義：終末の業火\n", name.c_str());
    Damage d;
    consumeEP();
    //エネルギー回復
    gainEP(5.0f);
   
    // ===== 昇格6：HP80%以上なら会心率+15% =====
    applyAdditional3Boost();
    printf("[%s 会心率] : %.2f\n", name.c_str(), status.CritRate);
    
    
    for(auto& e : enemies){
    
        if(!e->isTargetable()){
            BattleLog::addDamage(this->name, e->name, 0, false,
                e->status.MaxHp, math.sub(e->status.CurrentHp, 0), e->status.MaxToughness,
                e->status.Toughness, status.MaxEP, status.CurrentEP, "ult");
        }
        
            srand((unsigned int) time(NULL));
            float roll = (float)rand()/(float)RAND_MAX;
            bool isCrit = false;

            if(roll < status.CritRate){
                printf("会心！！\n");
                isCrit = true;    
            }

            //奥義ダメージ(全体攻撃・高倍率)
            float dmg = d.Damage_calc(
                d.BaseDmg_calc(status.RealAtk, UltTrajectoryTable(), 0),
                d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
                d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Ult_DMG_Boost),
                d.WeakMultiplier(status.Weaken),
                d.DamageCalc_defMultiplier(e->status.Level,
                status.Level, e->status.RealDef, 0.0f, status.def_Ignore),
                //次は属性耐性係数から
                d.AttributeRes_calc(e->status.Fire_RES, status.Fire_RES_PEN),
                d.DMGTaken_calc(status.Fire_DMG_Taken, status.Ult_DMG_Taken),
                d.DMG_Mitigation_Multiplier(buffs),
                d.BreakMulti_calc(e->status.Toughness),
                &e->getStatus()
            );

            if(!e->isToughnessBreak()){
                //靭性削り
                e->reduceToughness(10.0f, ELEMENT_FIRE, id);
            }
            BattleLog::addDamage(this->name, e->name, (int)dmg, isCrit,
                e->status.MaxHp, math.sub(e->status.CurrentHp, (int)dmg), e->status.MaxToughness,
                e->status.Toughness, status.MaxEP, status.CurrentEP, "ult");
            e->takeDamage((int)dmg, ELEMENT_FIRE, this->id, "ult", ctx);
            

            for(int i = 0; i < party.size(); i++){
                if(party[i]->path == party[i]->lightCone->path && e->isToughnessBreak())
                    party[i]->lightCone->onBreakEff(party[i], ctx);
            }

            HimekoAdditional1(*e);
            // ===== 昇格6：HP80%以上なら会心率+15% =====
            applyAdditional3Boost();
            }
    
    if(path == lightCone->path) lightCone->onUltimateEnd(this, ctx);
    for(auto t: enemies){
        if(!t->isAlive()){
            if(path == lightCone->path){
                lightCone->onKill(this, ctx);   // ← LightConeに追加
                break;
            }
        }
    }

    //奥義でも炎核スタックを積む
    trailblazingCharges++;
    if(trailblazingCharges >= 3){
        canFollowUp = true;
        trailblazingCharges = 0;
    }

    printf("[%s] 炎核スタック: %d / 3\n",
        name.c_str(), trailblazingCharges);
    
    if(canFollowUp){
        triggerFollowUp(target, ctx, select);
    }


}

void Himeko::triggerFollowUp(Enemy& target, BattleContext& ctx, int select){
    std::vector<Character*> party = ctx.getParty();

    Damage d;
    printf("[%s] 追撃発動！\n", name.c_str());
    
    gainEP(10.0f);
     // ===== 昇格6：HP80%以上なら会心率+15% =====
    applyAdditional3Boost();
    printf("[%s 会心率] : %.2f\n", name.c_str(), status.CritRate);

    float dmg_total =0;

    for(int i = 0; i < TriggerFollowHitCount; i++){
            float TriggerFollowTrajectry = 0.0f;
            switch(i){ //SkillTrajectoryTableを追加攻撃用のテーブルに変更する
                case 0: {TriggerFollowTrajectry = GiftTrajectoryTable() * 0.20f;  printf("TriggerFollowTrajectry%.3f\n", TriggerFollowTrajectry); break;}
                case 1: {TriggerFollowTrajectry = GiftTrajectoryTable() * 0.20f;  printf("TriggerFollowTrajectry%.3f\n", TriggerFollowTrajectry); break;}
                case 2: {TriggerFollowTrajectry = GiftTrajectoryTable() * 0.20f;  printf("TriggerFollowTrajectry%.3f\n", TriggerFollowTrajectry); break;}
                case 3: {TriggerFollowTrajectry = GiftTrajectoryTable() * 0.60f;  printf("TriggerFollowTrajectry%.3f\n", TriggerFollowTrajectry); break;}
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
        d.BaseDmg_calc(status.RealAtk, TriggerFollowTrajectry, 0),
        d.DamageCalc_critMultiplier(isCrit, status.CritDmg),
        d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Fire_DMG_Boost),
        d.WeakMultiplier(status.Weaken),
        d.DamageCalc_defMultiplier(target.status.Level,
        status.Level, target.status.Def, 0.0f, status.def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(target.status.Fire_RES, status.Fire_RES_PEN),
        d.DMGTaken_calc(status.Fire_DMG_Taken, status.Follow_DMG_Taken),
        d.DMG_Mitigation_Multiplier(buffs),
        d.BreakMulti_calc(target.status.Toughness),
        &target.getStatus()
    );
    
    
    BattleLog::addDamage(this->name, target.name, (int)dmg, isCrit,
        target.status.MaxHp, math.sub(target.status.CurrentHp, (int)dmg), target.status.MaxToughness,
        target.status.Toughness, status.MaxEP, status.CurrentEP, "Himeko_additional");
    dmg_total += dmg;
    }

    if(!target.isToughnessBreak()){
        //靭性削り
        target.reduceToughness(10.0f, ELEMENT_FIRE, id);
    }
    BattleLog::addDamage(this->name, target.name, (int)dmg_total, false,
        target.status.MaxHp, math.sub(target.status.CurrentHp, (int)dmg_total), target.status.MaxToughness,
        target.status.Toughness, status.MaxEP, status.CurrentEP, "Himeko_additional");
    target.takeDamage((int)dmg_total, ELEMENT_FIRE, this->id, "additional", ctx);
    

    for(int i = 0; i < party.size(); i++){
        if(party[i]->path == party[i]->lightCone->path && target.isToughnessBreak())
        party[i]->lightCone->onBreakEff(party[i], ctx);
    }
    HimekoAdditional1(target);
     // ===== 昇格6：HP80%以上なら会心率+15% =====
    applyAdditional3Boost();
    

    //フラグをリセット
    canFollowUp = false;


}

void Himeko::onTurnStart(Enemy& target, BattleContext& ctx, int select) {
    // ターン開始時の処理（なければ空でOK）
}
void Himeko::onTurnEnd(std::vector<Enemy*>& targets, BattleContext& ctx, int select) {
    // ターン終了時の処理（なければ空でOK）
}
void Himeko::onTakeDamaged(Enemy& target, BattleContext& ctx, int select) {
    // ダメージを受けた時の処理（なければ空でOK）
}