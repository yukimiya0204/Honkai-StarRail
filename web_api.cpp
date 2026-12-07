//--------------------------------
//web_api.cpp : index.html側との通信を行うAPI
//
//--------------------------------


#include <emscripten/emscripten.h>
#include <string>
#include <vector>
#include <sstream>

#include "common/buff/BuffComment.h"
#include "battle/BattleLog.h"
#include "character/CharacterFactory.h"
#include "character/characters/destruction/Blade/Blade.h"
#include "lightcone\Lightcone.h"
#include "battle/BattleSimulator.h"
#include "battle/ActionPoints.h"
#include "battle/BattleContext.h"

constexpr int CHARACTER_SETTINGS_PER_SLOT = 7;

static std::vector<Character*> party;
static std::vector<Enemy*>     enemies;
static BattleSimulator         sim;
static ActionPoints            ap;
int currentActiveIndex = -1;
std::unique_ptr<BattleContext> ctx = std::make_unique<BattleContext>(party, enemies, sim, ap);

extern "C" {
EMSCRIPTEN_KEEPALIVE
int getCharacterIndex(Character* c){
    for(int i = 0; i < (int)party.size(); i++){
        if(party[i] == c){
            printf("[getCharacterIndex] %d\n", i);
            return i;
        }
    }
    printf("[getCharacterIndex] undefined");
    return -1;
}

EMSCRIPTEN_KEEPALIVE
void initBattle(
    char** charNames, int charCount, 
    char** enemyNames, int enemyCount, 
    char** lightconeNames, int lightconeCount, 
    const int* characterSettings
){
    ap.units.clear();
    currentActiveIndex = -1;
    CharacterFactory::destroyParty(party);
    party.clear();
    for(auto& e : enemies) delete e;
    enemies.clear();
    
    // BattleContextのグローバルポインタを設定
    g_ctx = ctx.get();  

    // 選択された全員をstd::vectorに入れる
    std::vector<std::string> cNames;
    for(int i = 0; i < charCount; i++) cNames.push_back(std::string(charNames[i]));
    
    std::vector<std::string> eNames;
    for(int i = 0; i < enemyCount ; i++) eNames.push_back(std::string(enemyNames[i]));

    std::vector<std::string> lcKeys;
    for(int i = 0; i < lightconeCount; i++) lcKeys.push_back(std::string(lightconeNames[i]));

    party = CharacterFactory::createParty(cNames);
    for(int i = 0; i < (int)party.size(); i++){
        if(characterSettings != nullptr){
            const int* settings = characterSettings + i * CHARACTER_SETTINGS_PER_SLOT;
            const int* levels = settings;
            party[i]->status.basicTrajectory = levels[0];
            party[i]->status.skillTrajectory = levels[1];
            party[i]->status.ultTrajectory = levels[2];
            party[i]->status.giftTrajectory = levels[3];
            party[i]->status.skillTrajectory_Main = levels[1];
            party[i]->status.skillTrajectory_Sub = levels[1];
            if(party[i]->status.name == "Clara"){
                party[i]->status.claraSkillSvargTrajectory = levels[1];
                party[i]->status.claraUltDmgReduceTrajectory = levels[2];
                party[i]->status.claraUltSvargTrajectory = levels[2];
            }
            party[i]->status.additionalAbility1_isOn = settings[4] != 0;
            party[i]->status.additionalAbility2_isOn = settings[5] != 0;
            party[i]->status.additionalAbility3_isOn = settings[6] != 0;
        }
        if(i < (int)lcKeys.size() && !lcKeys[i].empty()){
            Lightcone* lc = CharacterFactory::createlightconeByKey(lcKeys[i]);
            if(lc != nullptr) {
                if(party[i]->path == lc->path)
                { 
                    party[i]->isSamePath = true;
                    party[i]->equiplightcone(lc);
                }
            }
        }
    }
    for(auto& c : party) {
        printf("id : %d\n", c->id);
        for(auto& buff : c->buffs){
            printf("[initBattle][%s] バフID: %d, タイプ: %d, 値: %.2f, 残りターン: %d\n", c->status.name.c_str(), buff.buffId, buff.type, buff.value, buff.duration);
        }
    }
    
    enemies = CharacterFactory::createEnemyParty(eNames);

    for(auto& c : party)   ap.Add_Character(c);
    for(auto& e : enemies) ap.Add_Enemy(e);

    for(auto& c : party) {
        c->onBattleStart();
        if(c->lightcone != nullptr) c->lightcone->onBattleStart(c->id);
    }
    
}

EMSCRIPTEN_KEEPALIVE
void status_CalcAgain(bool check){
    for(int i = 0; i < party.size(); i++){
        Character* c = party[i]; 
        c->Status_Atk_calc(check);
        c->Status_Def_calc(check);
        c->Status_Hp_calc(check);
        c->Status_Spd_calc(check);
    }

    for(int i = 0; i < enemies.size(); i++){
        Enemy* e = enemies[i]; 
        e->Status_Atk_calc(check);
        e->Status_Def_calc(check);
        e->Status_Hp_calc(check);
        e->Status_Spd_calc(check);
    }
}

EMSCRIPTEN_KEEPALIVE
const char* getBattleState(){
    static std::string result;
    std::ostringstream ss;

    ss << "{\"party\":[";
    for(int i = 0; i < (int)party.size(); i++){
        Character* c = party[i];
        if(i > 0) ss << ",";
        ss << "{"
            //名前
            << "\"name\":\"" << c->status.name << "\","
            << "\"trajectory\":{"
            << "\"BasicTrajectory\":" << c->status.basicTrajectory << ","
            << "\"SkillTrajectory\":" << c->status.skillTrajectory << ","
            << "\"UltTrajectory\":" << c->status.ultTrajectory << ","
            << "\"GiftTrajectory\":" << c->status.giftTrajectory << ","
            << "\"SkillTrajectory_Main\":" << c->status.skillTrajectory_Main << ","
            << "\"SkillTrajectory_Sub\":" << c->status.skillTrajectory_Sub << ","
            << "\"ClaraSkillSvargTrajectory\":" << c->status.claraSkillSvargTrajectory << ","
            << "\"ClaraUltDmgReduceTrajectory\":" << c->status.claraUltDmgReduceTrajectory << ","
            << "\"ClaraUltSvargTrajectory\":" << c->status.claraUltSvargTrajectory << "},"
            << "\"hellscape\":" << (dynamic_cast<Blade*>(c) != nullptr && dynamic_cast<Blade*>(c)->isHellscape() ? "true" : "false") << ","
            //HP
            << "\"hp\":"    << c->status.hp << ","
            << "\"maxHp\":" << c->status.MaxHp << ","
            << "\"currentHp\":" << c->status.CurrentHp << ","
            //シールド
            << "\"shield\":" << c->status.shield << ","
            << "\"maxShield\":" << c->status.maxShield << ","
            << "\"addedHpGame\":" << c->status.addedHpGame << ","
            << "\"addedHpNotGame\":" << c->status.addedHpNotGame << ","
            << "\"addedHp\":"    << c->status.addedHp << ","
            << "\"hpValue\":"    << c->status.hpValue << ","
            //SP
            << "\"sp\":"    << sim.skillPoints << ","
            //ATK
            << "\"atk\":"    << c->status.Atk << ","
            << "\"addedAtkGame\":" << c->status.addedAtkGame << ","
            << "\"addedAtkNotGame\":" << c->status.addedAtkNotGame << ","
            << "\"addedAtk\":"    << c->status.addedAtk << ","
            << "\"realAtk\":"    << c->status.realAtk << ","
            << "\"atkValue\":"    << c->status.AtkValue << ","
            // DEF関連の追加
            << "\"def\":"           << c->status.Def << ","
            << "\"addedDefGame\":"  << c->status.addedDefGame << ","
            << "\"addedDefNotGame\":" << c->status.addedDefNotGame << ","
            << "\"addedDef\":"      << c->status.addedDef << ","
            << "\"realDef\":"       << c->status.realDef << ","
            << "\"defValue\":"      << c->status.defValue << ","

            // SPD関連の追加
            << "\"spd\":"           << c->status.spd << ","
            << "\"addedSpdGame\":"  << c->status.addedSpdGame << ","
            << "\"addedSpdNotGame\":" << c->status.addedSpdNotGame << ","
            << "\"addedSpd\":"      << c->status.addedSpd << ","
            << "\"realSpd\":"       << c->status.realSpd << ","
            << "\"spdValue\":"      << c->status.spdValue << ","
            << "\"spd\":"   << c->status.spd << ","
            //会心系
            << "\"critRate\":" << (c->status.critRate * 100.0f) << ","
            << "\"critDmg\":"  << (c->status.CritDmg * 100.0f) << ","
            //その他特殊
            //撃破特攻
            << "\"breakEff\":" << (c->status.breakEff * 100.0f) << ","
            //EP
            << "\"ep\":"    << (int)c->status.currentEP << ","
            << "\"maxEp\":" << (int)c->status.maxEP << ","
             //EP回復効率
            << "\"energyRegene\":" << (c->status.energyRegene * 100.0f) << ","
            //効果命中・効果抵抗
            << "\"effectHit\":" << (c->status.EffectHit * 100.0f) << ","
            << "\"effectRes\":" << (c->status.effectRes * 100.0f) << ","
            << "\"bleedRes\":" << (c->status.bleed_RES * 100.0f) << ","
            << "\"burnRes\":" << (c->status.burn_RES * 100.0f) << ","
            << "\"frozenRes\":" << (c->status.frozen_RES * 100.0f) << ","
            << "\"shockRes\":" << (c->status.shock_RES * 100.0f) << ","
            << "\"windSheerRes\":" << (c->status.windShear_RES * 100.0f) << ","
            << "\"entanglementRes\":" << (c->status.entanglement_RES * 100.0f) << ","
            << "\"imprisonmentRes\":" << (c->status.imprisonment_RES * 100.0f) << ","
            << "\"controlEffectsRes\":" << (c->status.controlEffects_RES * 100.0f) << ","
            //愉悦度
            << "\"elation\":" << (c->status.elation * 100.0f) << ","

            << "\"fire_Dmg_Boost\":" << (c->status.fire_DMG_Boost * 100.0f) << ","
            << "\"ice_Dmg_Boost\":" << (c->status.ice_DMG_Boost * 100.0f) << ","
            << "\"lightning_Dmg_Boost\":" << (c->status.lightning_DMG_Boost * 100.0f) << ","
            << "\"wind_Dmg_Boost\":" << (c->status.wind_DMG_Boost * 100.0f) << ","
            << "\"imaginary_Dmg_Boost\":" << (c->status.imaginary_DMG_Boost * 100.0f) << ","
            << "\"quantum_Dmg_Boost\":" << (c->status.quantum_DMG_Boost * 100.0f) << ","
            << "\"physical_Dmg_Boost\":" << (c->status.physical_DMG_Boost * 100.0f) << ","
            << "\"fire_RES_PEN\":" << (c->status.fire_RES_PEN * 100.0f) << ","
            << "\"ice_RES_PEN\":" << (c->status.ice_RES_PEN * 100.0f) << ","
            << "\"lightning_RES_PEN\":" << (c->status.lightning_RES_PEN * 100.0f) << ","
            << "\"wind_RES_PEN\":" << (c->status.wind_RES_PEN * 100.0f) << ","
            << "\"imaginary_RES_PEN\":" << (c->status.imaginary_RES_PEN * 100.0f) << ","
            << "\"quantum_RES_PEN\":" << (c->status.quantum_RES_PEN * 100.0f) << ","
            << "\"physical_RES_PEN\":" << (c->status.physical_RES_PEN * 100.0f) << ","
            // ％バフ関連
            << "\"hpBoost\":" << (c->status.hpBoost * 100.0f) << ","
            << "\"atkBoost\":" << (c->status.atkBoost * 100.0f) << ","
            << "\"defBoost\":" << (c->status.defBoost * 100.0f) << ","
            << "\"spdBoost\":" << (c->status.spdBoost * 100.0f) << ","
            << "\"healingBoost\":" << (c->status.outGoingHealingBoost * 100.0f) << ","
            << "\"outGoingHealingBoost\":" << (c->status.outGoingHealingBoost * 100.0f) << ","
            << "\"inComingHealingBoost\":" << (c->status.inComingHealingBoost * 100.0f) << ","
            << "\"inComingHealingReduction\":" << (c->status.inComingHealingReduction * 100.0f) << ","

            // 与ダメージバフ％
            << "\"basic_DMG_Boost\":" << (c->status.basic_DMG_Boost * 100.0f) << ","
            << "\"skill_DMG_Boost\":" << (c->status.skill_DMG_Boost * 100.0f) << ","
            << "\"ult_DMG_Boost\":" << (c->status.ult_DMG_Boost * 100.0f) << ","
            << "\"follow_DMG_Boost\":" << (c->status.follow_DMG_Boost * 100.0f) << ","
            << "\"dot_DMG_Boost\":" << (c->status.dot_DMG_Boost * 100.0f) << ","
            << "\"additional_DMG_Boost\":" << (c->status.additional_DMG_Boost * 100.0f) << ","

            // 防御無視
            << "\"def_Ignore\":" << (c->status.def_Ignore * 100.0f) << ","

            // 属性耐性
            << "\"physical_RES\":" << (c->status.physical_RES * 100.0f) << ","
            << "\"fire_RES\":" << (c->status.fire_RES * 100.0f) << ","
            << "\"ice_RES\":" << (c->status.ice_RES * 100.0f) << ","
            << "\"lightning_RES\":" << (c->status.lightning_RES * 100.0f) << ","
            << "\"wind_RES\":" << (c->status.wind_RES * 100.0f) << ","
            << "\"quantum_RES\":" << (c->status.quantum_RES * 100.0f) << ","
            << "\"imaginary_RES\":" << (c->status.imaginary_RES * 100.0f) << ","

            // 被ダメージボーナス
            << "\"physical_DMG_Taken\":" << (c->status.physical_DMG_Taken * 100.0f) << ","
            << "\"fire_DMG_Taken\":" << (c->status.fire_DMG_Taken * 100.0f) << ","
            << "\"ice_DMG_Taken\":" << (c->status.ice_DMG_Taken * 100.0f) << ","
            << "\"lightning_DMG_Taken\":" << (c->status.lightning_DMG_Taken * 100.0f) << ","
            << "\"wind_DMG_Taken\":" << (c->status.wind_DMG_Taken * 100.0f) << ","
            << "\"quantum_DMG_Taken\":" << (c->status.quantum_DMG_Taken * 100.0f) << ","
            << "\"imaginary_DMG_Taken\":" << (c->status.imaginary_DMG_Taken * 100.0f) << ","
            << "\"basic_DMG_Taken\":" << (c->status.basic_DMG_Taken * 100.0f) << ","
            << "\"skill_DMG_Taken\":" << (c->status.skill_DMG_Taken * 100.0f) << ","
            << "\"ult_DMG_Taken\":" << (c->status.ult_DMG_Taken * 100.0f) << ","
            << "\"follow_DMG_Taken\":" << (c->status.follow_DMG_Taken * 100.0f) << ","
            << "\"dot_DMG_Taken\":" << (c->status.dot_DMG_Taken * 100.0f) << ","
            << "\"additional_DMG_Taken\":" << (c->status.additional_DMG_Taken * 100.0f)<< ","
            << "\"dmg_Migration\":" << (c->status.dmg_Migration * 100.0f) << ","
            << "\"weaken\":" << (c->status.weaken * 100.0f) << ","
            << "\"isFrozen\":" << (c->isFrozen() ? "true" : "false") << ","
            << "\"isImprisoned\":" << ((c->isImprisoned() || c->isBuffIdActive(DEBUFFID_IMPRISMONMENT) || c->isBuffIdActive(DEBUFFID_WELT_IMPRISONED)) ? "true" : "false") << ","
            << "\"buffs\": [";
            for (size_t i = 0; i < c->buffs.size(); ++i) {
                ss << "\"" << commentedBuff(c->buffs[i]) << "\"";
                if (i < c->buffs.size() - 1) ss << ",";
            }
            ss << "]"; // buffs配列を閉じる
            ss << "}"; // キャラオブジェクトを閉じる                      
        }
    ss << "],\"enemies\":[";
    for(int i = 0; i < (int)enemies.size(); i++){
        Enemy* e = enemies[i];
        if(i > 0) ss << ",";
        ss << "{"
            //名前
            << "\"name\":\"" << e->name << "\","
            //Hp
            << "\"hp\":"         << e->status.hp << ","
            << "\"currentHp\":"         << e->status.CurrentHp << ","
            << "\"maxHp\":"         << e->status.MaxHp << ","
            //シールド
            << "\"shield\":" << e->status.shield << ","
            << "\"maxShield\":" << e->status.maxShield << ","
            //レベル
            << "\"level\":"         << e->status.Level << ","
            //靭性
            << "\"toughness\":"  << e->status.Toughness << ","
            << "\"maxToughness\":" << e->status.MaxToughness << ","
            << "\"isFrozen\":" << (e->isFrozen() ? "true" : "false") << ","
            << "\"isImprisoned\":" << ((e->isImprisoned() || e->isBuffIdActive(DEBUFFID_IMPRISMONMENT) || e->isBuffIdActive(DEBUFFID_WELT_IMPRISONED)) ? "true" : "false") << ","
            << "\"buffs\": [";
            for (size_t i = 0; i < e->buffs.size(); ++i) {
                ss << "\"" << commentedBuff(e->buffs[i]) << "\"";
                if (i < e->buffs.size() - 1) ss << ",";
            }
            ss << "]"; // buffs配列を閉じる
            ss << "}";
    }
    ss << "],";
    ss << "\"units\":[";
    std::vector<TurnUnit> units = ap.getUnit();
    for(int i = 0; i < (int)units.size(); i++){
        // ★ここを追加：2番目以降の要素の前にカンマを入れる
        if (i > 0) ss << ",";

        std::string unitName = units[i].isCharacter ? 
        ((Character*)units[i].unit)->status.name : ((Enemy*)units[i].unit)->name;
        // あとはそれを使うだけ
        ss << "{"
        << "\"name\":\"" << unitName << "\","
        << "\"actionValue\":" << units[i].actionValue
        << "}";
        }

    ss << "],\"activeCharIndex\":" << currentActiveIndex << 
        
    "}";

    result = ss.str();
    return result.c_str();
}



// ===== ターンを進めて次の味方ターンまで自動進行 =====
// 戻り値: 0=継続 1=勝利 2=敗北
static int advanceUntilPlayerTurn(){
    printf("DEBUG: Entering loop. Party size: %zu, Enemies size: %zu\n", party.size(), enemies.size());
    for(int i = 0; i < MAX_AUTO_TURNS; i++){
        
        // 勝敗チェック
        if(enemies.empty()) return 1;
        bool allDead = true;
        for(auto& c : party){
            if(c->isAlive()){ allDead = false; break; }
            else            {c->onDead();}
        }
        if(allDead) return 2;
        // ActionPoints を進める
        ap.ActionPoints_plus();
        ap.ActionValue_calc();
        //次のターンに動くunitを取得
        TurnUnit* next = ap.getNext();
        if(!next) continue;
        
        
    for(int i = 0; i < party.size(); i++)
    {
        Character* c = party[i]; 
        if(c == nullptr) continue;
        if(!c->isAlive()) continue;
        c->onTurnStartToCheckBuffs();
        c->onAlive();
        c->onTurnStart();
        if(!c->isSamePath) c->lightcone->onTurnStart(c->id);
        
        status_CalcAgain(true);//ステータス再計算
    }

    for(int i = 0; i < enemies.size(); i++)
    {
        Enemy* e = enemies[i];
        if(e == nullptr) continue;
        if(!e->isAlive()) continue;
        e->onTurnStartToCheckBuffs();
    }


        if(next->isCharacter){
            Character* c = (Character*)next->unit;

            c->onMyTurnStart();
            if(c->isSamePath) c->lightcone->onMyTurnStart(c->id);
            //バフ・デバフ
            if(!c->isAdditionalTurn){
                c->tickDot();
            }
            if(c->isTurnSkip) { c->isTurnSkip = false; continue; }
            status_CalcAgain(true);//ステータス再計算
            printf("[a] name : %s id : %d\n",c->status.name.c_str(), c->id);
            currentActiveIndex = getCharacterIndex(c);
            return 0;
        } else {
            // 敵のターン → 自動で行動
            Enemy* e = (Enemy*)next->unit;
            e->tickDot();
            if(e->isTurnSkip) { e->isTurnSkip = false; continue;}
            e->onTurnStartToResetStack();
            for(auto& buff : e->buffs)  printf("[debug] debuff ticked for enemy: %d, buffId: %d, duration: %d\n", e->id, buff.buffId, buff.duration);
            if(e->isToughnessBreak())   e->resetToughness();
            if(e->isAlive()){
                e->act();
                //sim.removeDeadEnemy();
            }

            // 倒された味方をチェック
            for(int j = (int)party.size() - 1; j >= 0; j--){
                if(!party[j]->isAlive()){
                    printf("[%s] 戦闘不能\n", party[j]->status.name.c_str());
                }
            }

            e->tickBuffs();
            sim.removeDeadEnemy();
            // ActionPoints をリセット
            ap.ActionPoint_reset(next);
            ap.ActionPoints_plus();
            ap.ActionValue_calc();
        }
        
    }
    return 0;
}

// ===== 戦闘初期化（ActionPointsの最初のターンを進める）=====
EMSCRIPTEN_KEEPALIVE
void startBattleLoop()
{
    ap.ActionPoints_plus();
    ap.ActionValue_calc();
    advanceUntilPlayerTurn();
}



// ===== 通常攻撃 =====
EMSCRIPTEN_KEEPALIVE
int doBasicAttack(int charIndex, int enemyIndex)
{
    printf("[debug] 1: 開始\n");

    if(charIndex  < 0 || charIndex  >= (int)party.size())   return 0;
    if(enemyIndex < 0 || enemyIndex >= (int)enemies.size()) return 0;

    BattleLog::clear();

    Character* c = party[charIndex];
    std::vector<Enemy*> targetEnemies;
    
    sim.ProcessCharacter(c, 'b', enemyIndex);
    targetEnemies = g_ctx->returnTarget(c, 'b', enemyIndex);

    for(auto& member : party)
    {
        member->onTurnEnd(targetEnemies, enemyIndex);
    }
   
    sim.removeDeadEnemy();

    // 再行動処理
    for(int i = 0; i < (int)party.size(); i++)
    {

        if(party[i]->remainingExtraTurn > 0
            && !party[i]->oneMore
            &&  party[i]->isAdditionalTurn){
            party[i]->oneMore = true;
            printf("[debug]oneMoreを立てる remain = %d\n", party[i]->remainingExtraTurn);
        }

    
        if(party[i]->oneMore && party[i]->remainingExtraTurn > 0)
        {
            party[i]->oneMore = false;
            party[i]->isAdditionalTurn = true;
            party[i]->remainingExtraTurn--;
            int nextIndex = i;
            if (nextIndex != -1) 
            {
                currentActiveIndex = nextIndex; // web_api.cpp 側の変数を安全に更新
            }
            return 0;
        }
    }
    // ターンを消費するかの処理
    if(c->notUseTurn)
    {
        c->notUseTurn = false;
        c->isAdditionalTurn = false;
    }

    if(!c->isAdditionalTurn){
        c->tickBuffs();
        c->onMyTurnEnd(targetEnemies, enemyIndex);
    if(c->isSamePath) c->lightcone->onMyTurnEnd(targetEnemies, c->id);
    }

    c->isAdditionalTurn = false;

    ap.ActionPoint_reset_byCharacter(c);
    ap.ActionPoints_plus();
    ap.ActionValue_calc();

    return advanceUntilPlayerTurn();
}

// ===== スキル =====
EMSCRIPTEN_KEEPALIVE
int doSkill(int charIndex, int enemyIndex)
{
    BattleLog::clear();
    if(charIndex  < 0 || charIndex  >= (int)party.size())   return 0;
    if(enemyIndex < 0 || enemyIndex >= (int)enemies.size()) return 0;
    if(!sim.canUseSkill()) return 0;

    Character* c = party[charIndex];
    printf("[doskill] name : %s id : %d\n",c->status.name.c_str(), c->id);
    std::vector<Enemy*> targetEnemies;

    sim.ProcessCharacter(c, 'e', enemyIndex);
    targetEnemies = g_ctx->returnTarget(c, 'e', enemyIndex);

    sim.removeDeadEnemy();

    //再行動処理
    for(int i = 0; i < (int)party.size(); i++)
    {
         if(party[i]->remainingExtraTurn > 0
            && !party[i]->oneMore
            &&  party[i]->isAdditionalTurn){
            party[i]->oneMore = true;
            printf("[debug] 9-1 oneMoreを立てる remain = %d\n", party[i]->remainingExtraTurn);
        }

        if(party[i]->oneMore && party[i]->remainingExtraTurn > 0)
        {
            party[i]->oneMore = false;
            party[i]->isAdditionalTurn = true;
            party[i]->remainingExtraTurn--;

            ap.ActionPoints_again(party[i]);
            return 0;
        }
    }

    if(!c->isAdditionalTurn){
        c->tickBuffs();
        for(auto& member : party)
        {
            member->onTurnEnd(targetEnemies, enemyIndex);
        }
        c->onMyTurnEnd(targetEnemies, enemyIndex);
        if(c->isSamePath) c->lightcone->onMyTurnEnd(targetEnemies, c->id);
    }

    c->isAdditionalTurn = false;

    ap.ActionPoint_reset_byCharacter(c);
    ap.ActionPoints_plus();
    ap.ActionValue_calc();

    return advanceUntilPlayerTurn();
}

// ===== 味方に対するスキル =====
EMSCRIPTEN_KEEPALIVE
int doSkillToUs(int charIndex, int targetCharIndex)
{
    BattleLog::clear();
    if(charIndex  < 0 || charIndex  >= (int)party.size())   return 0;
    if(targetCharIndex < 0 || targetCharIndex >= (int)party.size()) return 0;
    if(!sim.canUseSkill()) return 0;

    Character* c = party[charIndex];
    Character* target = party[targetCharIndex];
    printf("[doskillToUs] name : %s id : %d\n",c->status.name.c_str(), c->id);
    std::vector<Character*> targetCharacters;

    sim.ProcessCharacter(c, 'c', targetCharIndex);

    
    // 再行動処理
    for(int i = 0; i < (int)party.size(); i++){
         if(party[i]->remainingExtraTurn > 0
            && !party[i]->oneMore
            &&  party[i]->isAdditionalTurn)
            {
                party[i]->oneMore = true;
                printf("[debug] 9-1 oneMoreを立てる remain = %d\n", party[i]->remainingExtraTurn);
            }

        if(party[i]->oneMore && party[i]->remainingExtraTurn > 0)
        {
            party[i]->oneMore = false;
            party[i]->isAdditionalTurn = true;
            party[i]->remainingExtraTurn--;
            ap.ActionPoints_again(party[i]);
            return 0;
        }
        //デバック
        if(party[i]->oneMore)
        {
            printf("[%s %d - 3] onemore は立っている\n",party[i]->status.name.c_str(), i);
        }
    }

    if(!c->isAdditionalTurn){
        c->tickBuffs();
        c->onMyTurnEnd(c->targetEnemies, targetCharIndex);
        if(c->isSamePath) c->lightcone->onMyTurnEnd(c->targetEnemies, c->id);
    }

    c->isAdditionalTurn = false;

    printf("[debug] 12: AP リセット\n");
    ap.ActionPoint_reset_byCharacter(c);
    ap.ActionPoints_plus();
    ap.ActionValue_calc();

    return advanceUntilPlayerTurn();
}

// ===== 必殺技 =====
EMSCRIPTEN_KEEPALIVE
int doUltimate(int charIndex, int enemyIndex){
    BattleLog::clear();
    if(charIndex < 0 || charIndex >= (int)party.size()) return 0;
    if(enemyIndex < 0 || enemyIndex >= (int)enemies.size()) return 0;
    Character* c = party[charIndex];
    if(!c->canUseUltimate()) return 0;

    c->useUltimate(*enemies[enemyIndex], enemyIndex);//ポインタ型の調整がうまくできてないので後で修正する　
    sim.removeDeadEnemy();

    // 必殺技はターンを消費しない（割り込み）ので ActionPoint_reset しない

    for(int i = 0; i < party.size(); i++){
        if(party[i]->oneMore){
            ap.ActionPoints_again(party[i]);
            return advanceUntilPlayerTurn();
        }
    }

    return advanceUntilPlayerTurn();
}

// ===== 味方に対しての必殺技 =====
EMSCRIPTEN_KEEPALIVE
int doUltimateToUs(int charIndex, int targetCharIndex){
    BattleLog::clear();
    if(charIndex < 0 || charIndex >= (int)party.size()) return 0;
    if(targetCharIndex < 0 || targetCharIndex >= (int)party.size()) return 0;
    Character* c = party[charIndex];
    Character* target = party[targetCharIndex];
    if(!c->canUseUltimate()) return 0;

    c->useUltimateToCharacter(*target, targetCharIndex);//ポインタ型の調整がうまくできてないので後で修正する
    sim.removeDeadEnemy();

    // 必殺技はターンを消費しない（割り込み）ので ActionPoint_reset しない

    for(int i = 0; i < party.size(); i++){
        if(party[i]->oneMore){
            ap.ActionPoints_again(party[i]);
            return advanceUntilPlayerTurn();
        }
    }

    return advanceUntilPlayerTurn();
}



EMSCRIPTEN_KEEPALIVE
int checkBattleResult(){
    if(enemies.empty()) return 1;
    bool allDead = true;
    for(auto& c : party){
        if(c->isAlive()){ allDead = false; break; }
    }
    if(allDead) return 2;
    return 0;
}

// web_api.cpp に追加

// 利用可能なキャラ一覧を返す
EMSCRIPTEN_KEEPALIVE
const char* getAvailableCharacters(){
    static std::string result;
    result = "[\"Himeko\",\"Seele\"]";
    return result.c_str();
}

// 利用可能な敵一覧を返す
EMSCRIPTEN_KEEPALIVE
const char* getAvailableEnemies(){
    static std::string result;
    result = "[\"AutomatonBeetle\",\"AutomatonHound\",\"AutomatonSpider\"]";
    return result.c_str();
}

// ログをJSON文字列で返す
EMSCRIPTEN_KEEPALIVE
const char* getBattleLog(){
    static std::string result;
    result = BattleLog::toJson();
    return result.c_str();
}



// 戦闘状態をリセットする関数
    void EMSCRIPTEN_KEEPALIVE resetBattle() {

        // 1. BattleSimulator のSPを強制的に0にする
        sim.skillPoints = 3;

       // 2. 他のグローバル変数のクリーンアップ
        for(auto& c : party) delete c;
        party.clear();
        for(auto& e : enemies) delete e;
        enemies.clear();
        
        // ap（ActionPoints）もリセット
        ap = ActionPoints();

        // 3. 戦闘ログもクリアする（クリアしないと前回の戦闘のログが残り続ける）
        BattleLog::clear();
    }

    
    
    

} // extern "C"