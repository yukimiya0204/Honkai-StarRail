// web_api.cpp
#include <emscripten/emscripten.h>
#include <string>
#include <vector>
#include <sstream>

#include "common/buff/BuffComment.h"
#include "battle/BattleLog.h"
#include "character/CharacterFactory.h"
#include "character/characters/destruction/Blade/Blade.h"
#include "battle/BattleSimulator.h"
#include "battle/ActionPoints.h"
#include "battle/BattleContext.h"

constexpr int CHARACTER_SETTINGS_PER_SLOT = 7;

static std::vector<Character*> party;
static std::vector<Enemy*>     enemies;
static BattleSimulator         sim;
static ActionPoints            ap;
int currentActiveIndex = -1;
BattleContext ctx(party, enemies, sim, ap);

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
void initBattle(char** charNames, int charCount, char** enemyNames, int enemyCount, char** lightconeNames, int lightconeCount, const int* characterSettings){
    ap.units.clear();
    currentActiveIndex = -1;
    CharacterFactory::destroyParty(party);
    party.clear();
    for(auto& e : enemies) delete e;
    enemies.clear();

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
            party[i]->status.BasicTrajectory = levels[0];
            party[i]->status.SkillTrajectory = levels[1];
            party[i]->status.UltTrajectory = levels[2];
            party[i]->status.GiftTrajectory = levels[3];
            party[i]->status.SkillTrajectory_Main = levels[1];
            party[i]->status.SkillTrajectory_Sub = levels[1];
            if(party[i]->status.name == "Clara"){
                party[i]->status.ClaraSkillSvargTrajectory = levels[1];
                party[i]->status.ClaraUltDmgReduceTrajectory = levels[2];
                party[i]->status.ClaraUltSvargTrajectory = levels[2];
            }
            party[i]->status.AdditionalAbility1_isOn = settings[4] != 0;
            party[i]->status.AdditionalAbility2_isOn = settings[5] != 0;
            party[i]->status.AdditionalAbility3_isOn = settings[6] != 0;
        }
        if(i < (int)lcKeys.size() && !lcKeys[i].empty()){
            Lightcone* lc = CharacterFactory::createlightconeByKey(lcKeys[i]);
            if(lc != nullptr) {
                if(party[i]->path == lc->path)
                { 
                    party[i]->isSamePath = true;
                    party[i]->equiplightcone(lc, ctx);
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
        c->onBattleStart(ctx);
        if(c->lightcone != nullptr) c->lightcone->onBattleStart(ctx, c->id);
    }
    
}

EMSCRIPTEN_KEEPALIVE
void status_CalcAgain(bool check){
for(int i = 0; i < party.size(); i++){
    Character* c = party[i]; 
    c->Status_Atk_calc(check);
    /*printf("[%s atk] AddedAtkNotGame=%d AddedAtkValue=%d AddedAtkGame=%d AddedAtk=%d Atk=%d\n",
        c->status.name.c_str(), 
        c->status.AddedAtkNotGame,
        c->status.AtkValue, 
        c->status.AddedAtkGame, 
        c->status.AddedAtk, 
        c->status.Atk);
    */

    // DEF
    c->Status_Def_calc(check);
    /*printf("[c def] AddedDefNotGame=%d AddedDefValue=%d AddedDefGame=%d AddedDef=%d Def=%d\n", 
        c->status.AddedDefNotGame,
        c->status.DefValue,
        c->status.AddedDefGame, 
        c->status.AddedDef, 
        c->status.Def);
    */
    // HP
    c->Status_Hp_calc(check);
    /*printf("[c hp] AddedHpNotGame=%d AddedHpValue=%d AddedHpGame=%d AddedHp=%d Hp=%d CurrentHp=%d MaxHp=%d\n", 
        c->status.AddedHpNotGame,
        c->status.HpValue,
        c->status.AddedHpGame, 
        c->status.AddedHp, 
        c->status.Hp,
        c->status.CurrentHp,
        c->status.MaxHp);
    */
    // SPD
    c->Status_Spd_calc(check);
    /*printf("[c spd] AddedSpdNotGame=%d AddedSpdValue=%d AddedSpdGame=%d AddedSpd=%d Spd=%d\n", 
        c->status.AddedSpdNotGame,
        c->status.SpdValue,
        c->status.AddedSpdGame, 
        c->status.AddedSpd, 
        c->status.Spd);
    */
    }

    for(int i = 0; i < enemies.size(); i++){
        Enemy* e = enemies[i]; 
        //ATK
        e->Status_Atk_calc(check);
        // DEF
        e->Status_Def_calc(check);
        // HP
        e->Status_Hp_calc(check);
        // SPD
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
            << "\"BasicTrajectory\":" << c->status.BasicTrajectory << ","
            << "\"SkillTrajectory\":" << c->status.SkillTrajectory << ","
            << "\"UltTrajectory\":" << c->status.UltTrajectory << ","
            << "\"GiftTrajectory\":" << c->status.GiftTrajectory << ","
            << "\"SkillTrajectory_Main\":" << c->status.SkillTrajectory_Main << ","
            << "\"SkillTrajectory_Sub\":" << c->status.SkillTrajectory_Sub << ","
            << "\"ClaraSkillSvargTrajectory\":" << c->status.ClaraSkillSvargTrajectory << ","
            << "\"ClaraUltDmgReduceTrajectory\":" << c->status.ClaraUltDmgReduceTrajectory << ","
            << "\"ClaraUltSvargTrajectory\":" << c->status.ClaraUltSvargTrajectory << "},"
            << "\"hellscape\":" << (dynamic_cast<Blade*>(c) != nullptr && dynamic_cast<Blade*>(c)->isHellscape() ? "true" : "false") << ","
            //HP
            << "\"hp\":"    << c->status.Hp << ","
            << "\"maxHp\":" << c->status.MaxHp << ","
            << "\"currentHp\":" << c->status.CurrentHp << ","
            //シールド
            << "\"shield\":" << c->status.Shield << ","
            << "\"maxShield\":" << c->status.MaxShield << ","
            << "\"addedHpGame\":" << c->status.AddedHpGame << ","
            << "\"addedHpNotGame\":" << c->status.AddedHpNotGame << ","
            << "\"addedHp\":"    << c->status.AddedHp << ","
            << "\"hpValue\":"    << c->status.HpValue << ","
            //SP
            << "\"sp\":"    << sim.SkillPoints << ","
            //ATK
            << "\"atk\":"    << c->status.Atk << ","
            << "\"addedAtkGame\":" << c->status.AddedAtkGame << ","
            << "\"addedAtkNotGame\":" << c->status.AddedAtkNotGame << ","
            << "\"addedAtk\":"    << c->status.AddedAtk << ","
            << "\"realAtk\":"    << c->status.RealAtk << ","
            << "\"atkValue\":"    << c->status.AtkValue << ","
            // DEF関連の追加
            << "\"def\":"           << c->status.Def << ","
            << "\"addedDefGame\":"  << c->status.AddedDefGame << ","
            << "\"addedDefNotGame\":" << c->status.AddedDefNotGame << ","
            << "\"addedDef\":"      << c->status.AddedDef << ","
            << "\"realDef\":"       << c->status.RealDef << ","
            << "\"defValue\":"      << c->status.DefValue << ","

            // SPD関連の追加
            << "\"spd\":"           << c->status.Spd << ","
            << "\"addedSpdGame\":"  << c->status.AddedSpdGame << ","
            << "\"addedSpdNotGame\":" << c->status.AddedSpdNotGame << ","
            << "\"addedSpd\":"      << c->status.AddedSpd << ","
            << "\"realSpd\":"       << c->status.RealSpd << ","
            << "\"spdValue\":"      << c->status.SpdValue << ","
            << "\"spd\":"   << c->status.Spd << ","
            //会心系
            << "\"critRate\":" << (c->status.CritRate * 100.0f) << ","
            << "\"critDmg\":"  << (c->status.CritDmg * 100.0f) << ","
            //その他特殊
            //撃破特攻
            << "\"breakEff\":" << (c->status.BreakEff * 100.0f) << ","
            //EP
            << "\"ep\":"    << (int)c->status.CurrentEP << ","
            << "\"maxEp\":" << (int)c->status.MaxEP << ","
             //EP回復効率
            << "\"energyRegene\":" << (c->status.EnergyRegene * 100.0f) << ","
            //効果命中・効果抵抗
            << "\"effectHit\":" << (c->status.EffectHit * 100.0f) << ","
            << "\"effectRes\":" << (c->status.EffectRes * 100.0f) << ","
            << "\"bleedRes\":" << (c->status.Bleed_RES * 100.0f) << ","
            << "\"burnRes\":" << (c->status.Burn_RES * 100.0f) << ","
            << "\"frozenRes\":" << (c->status.Frozen_RES * 100.0f) << ","
            << "\"shockRes\":" << (c->status.Shock_RES * 100.0f) << ","
            << "\"windSheerRes\":" << (c->status.WindShear_RES * 100.0f) << ","
            << "\"entanglementRes\":" << (c->status.Entanglement_RES * 100.0f) << ","
            << "\"imprisonmentRes\":" << (c->status.Imprisonment_RES * 100.0f) << ","
            << "\"controlEffectsRes\":" << (c->status.ControlEffects_RES * 100.0f) << ","
            //愉悦度
            << "\"elation\":" << (c->status.Elation * 100.0f) << ","

            << "\"fire_Dmg_Boost\":" << (c->status.Fire_DMG_Boost * 100.0f) << ","
            << "\"ice_Dmg_Boost\":" << (c->status.Ice_DMG_Boost * 100.0f) << ","
            << "\"lightning_Dmg_Boost\":" << (c->status.Lightning_DMG_Boost * 100.0f) << ","
            << "\"wind_Dmg_Boost\":" << (c->status.Wind_DMG_Boost * 100.0f) << ","
            << "\"imaginary_Dmg_Boost\":" << (c->status.Imaginary_DMG_Boost * 100.0f) << ","
            << "\"quantum_Dmg_Boost\":" << (c->status.Quantum_DMG_Boost * 100.0f) << ","
            << "\"physical_Dmg_Boost\":" << (c->status.Physical_DMG_Boost * 100.0f) << ","
            << "\"fire_RES_PEN\":" << (c->status.Fire_RES_PEN * 100.0f) << ","
            << "\"ice_RES_PEN\":" << (c->status.Ice_RES_PEN * 100.0f) << ","
            << "\"lightning_RES_PEN\":" << (c->status.Lightning_RES_PEN * 100.0f) << ","
            << "\"wind_RES_PEN\":" << (c->status.Wind_RES_PEN * 100.0f) << ","
            << "\"imaginary_RES_PEN\":" << (c->status.Imaginary_RES_PEN * 100.0f) << ","
            << "\"quantum_RES_PEN\":" << (c->status.Quantum_RES_PEN * 100.0f) << ","
            << "\"physical_RES_PEN\":" << (c->status.Physical_RES_PEN * 100.0f) << ","
            // ％バフ関連
            << "\"hpBoost\":" << (c->status.HpBoost * 100.0f) << ","
            << "\"atkBoost\":" << (c->status.AtkBoost * 100.0f) << ","
            << "\"defBoost\":" << (c->status.DefBoost * 100.0f) << ","
            << "\"spdBoost\":" << (c->status.SpdBoost * 100.0f) << ","
            << "\"healingBoost\":" << (c->status.outGoingHealingBoost * 100.0f) << ","
            << "\"outGoingHealingBoost\":" << (c->status.outGoingHealingBoost * 100.0f) << ","
            << "\"inComingHealingBoost\":" << (c->status.inComingHealingBoost * 100.0f) << ","
            << "\"inComingHealingReduction\":" << (c->status.inComingHealingReduction * 100.0f) << ","

            // 与ダメージバフ％
            << "\"basic_DMG_Boost\":" << (c->status.Basic_DMG_Boost * 100.0f) << ","
            << "\"skill_DMG_Boost\":" << (c->status.Skill_DMG_Boost * 100.0f) << ","
            << "\"ult_DMG_Boost\":" << (c->status.Ult_DMG_Boost * 100.0f) << ","
            << "\"follow_DMG_Boost\":" << (c->status.Follow_DMG_Boost * 100.0f) << ","
            << "\"dot_DMG_Boost\":" << (c->status.Dot_DMG_Boost * 100.0f) << ","
            << "\"additional_DMG_Boost\":" << (c->status.Additional_DMG_Boost * 100.0f) << ","

            // 防御無視
            << "\"def_Ignore\":" << (c->status.def_Ignore * 100.0f) << ","

            // 属性耐性
            << "\"physical_RES\":" << (c->status.Physical_RES * 100.0f) << ","
            << "\"fire_RES\":" << (c->status.Fire_RES * 100.0f) << ","
            << "\"ice_RES\":" << (c->status.Ice_RES * 100.0f) << ","
            << "\"lightning_RES\":" << (c->status.Lightning_RES * 100.0f) << ","
            << "\"wind_RES\":" << (c->status.Wind_RES * 100.0f) << ","
            << "\"quantum_RES\":" << (c->status.Quantum_RES * 100.0f) << ","
            << "\"imaginary_RES\":" << (c->status.Imaginary_RES * 100.0f) << ","

            // 被ダメージボーナス
            << "\"physical_DMG_Taken\":" << (c->status.Physical_DMG_Taken * 100.0f) << ","
            << "\"fire_DMG_Taken\":" << (c->status.Fire_DMG_Taken * 100.0f) << ","
            << "\"ice_DMG_Taken\":" << (c->status.Ice_DMG_Taken * 100.0f) << ","
            << "\"lightning_DMG_Taken\":" << (c->status.Lightning_DMG_Taken * 100.0f) << ","
            << "\"wind_DMG_Taken\":" << (c->status.Wind_DMG_Taken * 100.0f) << ","
            << "\"quantum_DMG_Taken\":" << (c->status.Quantum_DMG_Taken * 100.0f) << ","
            << "\"imaginary_DMG_Taken\":" << (c->status.Imaginary_DMG_Taken * 100.0f) << ","
            << "\"basic_DMG_Taken\":" << (c->status.Basic_DMG_Taken * 100.0f) << ","
            << "\"skill_DMG_Taken\":" << (c->status.Skill_DMG_Taken * 100.0f) << ","
            << "\"ult_DMG_Taken\":" << (c->status.Ult_DMG_Taken * 100.0f) << ","
            << "\"follow_DMG_Taken\":" << (c->status.Follow_DMG_Taken * 100.0f) << ","
            << "\"dot_DMG_Taken\":" << (c->status.Dot_DMG_Taken * 100.0f) << ","
            << "\"additional_DMG_Taken\":" << (c->status.Additional_DMG_Taken * 100.0f)<< ","
            << "\"dmg_Migration\":" << (c->status.Dmg_Migration * 100.0f) << ","
            << "\"weaken\":" << (c->status.Weaken * 100.0f) << ","
            << "\"isFrozen\":" << (c->isFrozen() ? "true" : "false") << ","
            << "\"isImprisoned\":" << ((c->isImprisoned() || c->isBuffIdActive(DEBUFFID_IMPRISMONMENT) || c->isBuffIdActive(DEBUFFID_WELT_IMPRISONED)) ? "true" : "false") << ","
            << "\"buffs\": [";
            for (size_t i = 0; i < c->buffs.size(); ++i) {
                ss << "\"" << commentedBuff(c->buffs[i], ctx) << "\"";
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
            << "\"hp\":"         << e->status.Hp << ","
            << "\"currentHp\":"         << e->status.CurrentHp << ","
            << "\"maxHp\":"         << e->status.MaxHp << ","
            //シールド
            << "\"shield\":" << e->status.Shield << ","
            << "\"maxShield\":" << e->status.MaxShield << ","
            //レベル
            << "\"level\":"         << e->status.Level << ","
            //靭性
            << "\"toughness\":"  << e->status.Toughness << ","
            << "\"maxToughness\":" << e->status.MaxToughness << ","
            << "\"isFrozen\":" << (e->isFrozen() ? "true" : "false") << ","
            << "\"isImprisoned\":" << ((e->isImprisoned() || e->isBuffIdActive(DEBUFFID_IMPRISMONMENT) || e->isBuffIdActive(DEBUFFID_WELT_IMPRISONED)) ? "true" : "false") << ","
            << "\"buffs\": [";
            for (size_t i = 0; i < e->buffs.size(); ++i) {
                ss << "\"" << commentedBuff(e->buffs[i], ctx) << "\"";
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
        << "\"actionValue\":" << units[i].ActionValue
        << "}";
        }

    ss << "],\"activeCharIndex\":" << currentActiveIndex << 
        
    "}";

    result = ss.str();
    return result.c_str();
}
// web_api.cpp



// ===== ターンを進めて次の味方ターンまで自動進行 =====
// 戻り値: 0=継続 1=勝利 2=敗北
static int advanceUntilPlayerTurn(){
    const int MAX_AUTO_TURNS = 5000;
    printf("DEBUG: Entering loop. Party size: %zu, Enemies size: %zu\n", party.size(), enemies.size());
    for(int i = 0; i < MAX_AUTO_TURNS; i++){
        
        // 勝敗チェック
        if(enemies.empty()) return 1;
        bool allDead = true;
        for(auto& c : party){
            if(c->isAlive()){ allDead = false; break; }
            else            {c->onDead(ctx);}
        }
        if(allDead) return 2;
        // ActionPoints を進める
        ap.ActionPoints_plus();
        ap.ActionValue_calc();
        // 誰か一人でもActionValueが計算されているか確認
        //printf("DEBUG: First unit AV: %f\n", ap.units[0].ActionValue);
        TurnUnit* next = ap.getNext();
        if(!next) continue;
        
        
    for(int i = 0; i < party.size(); i++)
    {
        Character* c = party[i]; 
        if(c == nullptr) continue;
        if(!c->isAlive()) continue;
        c->onTurnStartToCheckBuffs(ctx);
        c->onAlive(ctx);
        c->onTurnStart(ctx);
        if(!c->isSamePath) continue;          // ← ガード追加
        c->lightcone->onTurnStart(ctx, c->id);
        
        status_CalcAgain(true);//ステータス再計算
    }

    for(int i = 0; i < enemies.size(); i++)
    {
        Enemy* e = enemies[i];
        if(e == nullptr) continue;
        if(!e->isAlive()) continue;
        e->onTurnStartToCheckBuffs(ctx);
    }


        if(next->isCharacter){
            Character* c = (Character*)next->unit;

            c->onMyTurnStart(ctx);
            if(c->isSamePath) c->lightcone->onMyTurnStart(ctx, c->id);
            //バフ・デバフ
            if(!c->isAdditionalTurn){
                c->tickDebuffs(ctx);
            }
            if(c->isTurnSkip) { c->isTurnSkip = false; continue; }
            status_CalcAgain(true);//ステータス再計算
            printf("[a] name : %s id : %d\n",c->status.name.c_str(), c->id);
            currentActiveIndex = getCharacterIndex(c);
            //if(c->isAdditionalTurn) printf("[oneMore] %s\n", c->status.name.c_str());
            return 0;
        } else {
            // 敵のターン → 自動で行動
            Enemy* e = (Enemy*)next->unit;
            //printf("check3\n");
            e->tickDebuffs(ctx);
            if(e->isTurnSkip) { e->isTurnSkip = false; continue;}
            e->onTurnStartToResetStack(ctx);
            for(auto& buff : e->buffs)  printf("[debug] debuff ticked for enemy: %d, buffId: %d, duration: %d\n", e->id, buff.buffId, buff.duration);
            if(e->isToughnessBreak())   e->resetToughness();
            if(e->isAlive()){
                e->act(ctx);
                //sim.removeDeadEnemy(ctx);
            }

            // 倒された味方をチェック
            for(int j = (int)party.size() - 1; j >= 0; j--){
                if(!party[j]->isAlive()){
                    printf("[%s] 戦闘不能\n", party[j]->status.name.c_str());
                }
            }

            e->tickBuffs(ctx);
            sim.removeDeadEnemy(ctx);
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
    
    sim.ProcessCharacter(c, 'b', enemyIndex, ctx);
    targetEnemies = ctx.returnTarget(c, 'b', enemyIndex);

    for(auto& member : party)
    {
        member->onTurnEnd(targetEnemies, ctx, enemyIndex);
    }
   
    sim.removeDeadEnemy(ctx);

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
        c->tickBuffs(ctx);
        c->onMyTurnEnd(targetEnemies, ctx, enemyIndex);
    if(c->isSamePath) c->lightcone->onMyTurnEnd(ctx, targetEnemies, c->id);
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

    sim.ProcessCharacter(c, 'e', enemyIndex, ctx);
    targetEnemies = ctx.returnTarget(c, 'e', enemyIndex);

    sim.removeDeadEnemy(ctx);

    //printf("[Skill後]check3\n");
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
        c->tickBuffs(ctx);
        for(auto& member : party)
        {
            member->onTurnEnd(targetEnemies, ctx, enemyIndex);
        }
        c->onMyTurnEnd(targetEnemies, ctx, enemyIndex);
        if(c->isSamePath) c->lightcone->onMyTurnEnd(ctx, targetEnemies, c->id);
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

    sim.ProcessCharacter(c, 'c', targetCharIndex, ctx);

    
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
        c->tickBuffs(ctx);
        c->onMyTurnEnd(c->targetEnemies, ctx, targetCharIndex);
        if(c->isSamePath) c->lightcone->onMyTurnEnd(ctx, c->targetEnemies, c->id);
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

    c->useUltimate(*enemies[enemyIndex], ctx, enemyIndex);//ポインタ型の調整がうまくできてないので後で修正する　
    sim.removeDeadEnemy(ctx);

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

    c->useUltimateToCharacter(*target, ctx, targetCharIndex);//ポインタ型の調整がうまくできてないので後で修正する
    sim.removeDeadEnemy(ctx);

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
        sim.SkillPoints = 3;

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