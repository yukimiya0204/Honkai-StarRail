// web_api.cpp
#include <emscripten/emscripten.h>
#include <string>
#include <vector>
#include <sstream>

#include "common/BuffComent.h"
#include "battle/BattleLog.h"
#include "character/CharacterFactory.h"
#include "battle/BattleSimulator.h"
#include "battle/ActionPoints.h"


static std::vector<Character*> party;
static std::vector<Enemy*>     enemies;
static BattleSimulator         sim;
static ActionPoints            ap;
int currentActiveIndex = -1;
BattleContext context(party, enemies);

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
void initBattle(char** charNames, int charCount, char** enemyNames, int enemyCount){
    CharacterFactory::destroyParty(party);
    party.clear();
    for(auto& e : enemies) delete e;
    enemies.clear();

    // 選択された全員をstd::vectorに入れる
    std::vector<std::string> cNames;
    for(int i = 0; i < charCount; i++) cNames.push_back(std::string(charNames[i]));
  

    std::vector<std::string> eNames;
    for(int i = 0; i < enemyCount ; i++) eNames.push_back(std::string(enemyNames[i]));

    party = CharacterFactory::createParty(cNames);
    enemies = CharacterFactory::createEnemyParty(eNames);

    for(auto& c : party)   ap.Add_Character(c);
    for(auto& e : enemies) ap.Add_Enemy(e);
}

EMSCRIPTEN_KEEPALIVE
void status_CalcAgain(bool check){
for(int i = 0; i < party.size(); i++){
    Character* c = party[i]; 
    c->Status_Atk_calc(check);
    /*printf("[%s atk] AddedAtkNotGame=%d AddedAtkValue=%d AddedAtkGame=%d AddedAtk=%d Atk=%d\n",
        c->name.c_str(), 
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

    for(int i = 0; i < party.size(); i++){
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
            << "\"name\":\"" << c->name << "\","
            //HP
            << "\"hp\":"    << c->status.Hp << ","
            << "\"maxHp\":" << c->status.MaxHp << ","
            << "\"currentHp\":" << c->status.CurrentHp << ","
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
            << "\"healingBoost\":" << (c->status.HealingBoost * 100.0f) << ","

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
            << "\"hp\":"         << e->status.Hp << ","
            << "\"currentHp\":"         << e->status.CurrentHp << ","
            << "\"maxHp\":"         << e->status.MaxHp << ","
            //レベル
            << "\"level\":"         << e->status.Level << ","
            //靭性
            << "\"toughness\":"  << e->status.Toughness << ","
            << "\"maxToughness\":" << e->status.MaxToughness << ","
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
        ((Character*)units[i].unit)->name : ((Enemy*)units[i].unit)->name;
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

// 1ステップだけ戦闘を進める関数
// 戻り値: 0 = 継続（まだ処理が続く）, 1 = プレイヤーのターンに到達, 2 = 勝利, 3 = 敗北
int stepBattle() {
    const int MAX_AUTO_TURNS = 5000;

    for(int i = 0; i < MAX_AUTO_TURNS; i++){
    // 1. 勝敗チェック
    if (enemies.empty()) return 2; // 勝利
    bool allDead = true;
    for(auto& c : party){ if(c->isAlive()){ allDead = false; break; } }
    if (allDead) return 3; // 敗北

    // 2. ActionPoints を進めて次のユニットを取得
    ap.ActionPoints_plus();
    ap.ActionValue_calc();
    TurnUnit* next = ap.getNext();
    if (!next) return 0; // まだ決まらなければ継続

    // 3. ターン開始処理
    for(size_t i = 0; i < party.size(); i++){
        Character* c = party[i]; 
        if(c == nullptr || c->lightCone == nullptr) continue;
        c->lightCone->onTurnStart(c, enemies);
    }
    status_CalcAgain(true);

    // 4. キャラクターか敵かによる分岐
    if(next->isCharacter){
        Character* c = (Character*)next->unit;
        currentActiveIndex = getCharacterIndex(c);
        // プレイヤーのターンが来たら、ここで自動進行を一時停止
        return 1; 
    } else {
        // 敵のターン：1体分だけ行動させる
        Enemy* e = (Enemy*)next->unit;
        if(e->isToughnessBreak()) e->resetToughness();
        if(e->isAlive()){
            e->act(party, enemies); // ここで敵の攻撃ログ等が生成される
        }

        // 倒された味方のチェックなど
        for(int j = (int)party.size() - 1; j >= 0; j--){
            if(!party[j]->isAlive()){
                // 必要ならここで死亡ログを追加
            }
        }

        e->tickBuffs(context);

        // ActionPoints をリセットして次のステップへ備える
        ap.ActionPoint_reset(next);
        ap.ActionPoints_plus();
        ap.ActionValue_calc();
    }
    }

    return 0; // まだプレイヤーのターンにはなっていないので継続
}
/*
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
        }
        if(allDead) return 2;
        // ActionPoints を進める
        ap.ActionPoints_plus();
        ap.ActionValue_calc();
        // 誰か一人でもActionValueが計算されているか確認
        //printf("DEBUG: First unit AV: %f\n", ap.units[0].ActionValue);
        TurnUnit* next = ap.getNext();
        if(!next) continue;
        
        
        for(int i = 0; i < party.size(); i++){
            Character* c = party[i]; 
            if(c == nullptr) continue;
            if(c->lightCone == nullptr) continue;          // ← ガード追加
            c->lightCone->onTurnStart(c, enemies);
        }
        status_CalcAgain(true);//ステータス再計算
        //バフ・デバフ表示

        if(next->isCharacter){
            //printf("check4\n");
            Character* c = (Character*)next->unit;
            currentActiveIndex = getCharacterIndex(c);
            if(c->isAdditionalTurn) printf("[oneMore] %s\n", c->name.c_str());
            return 0;
        } else {
            // 敵のターン → 自動で行動
            Enemy* e = (Enemy*)next->unit;
            if(e->isToughnessBreak())   e->resetToughness();
            if(e->isAlive()){
                e->act(party, enemies);
            }

            // 倒された味方をチェック
            for(int j = (int)party.size() - 1; j >= 0; j--){
                if(!party[j]->isAlive()){
                    printf("[%s] 戦闘不能\n", party[j]->name.c_str());
                }
            }

            //printf("check3\n");
            e->tickBuffs(context);

            // ActionPoints をリセット
            ap.ActionPoint_reset(next);
            ap.ActionPoints_plus();
            ap.ActionValue_calc();
        }
        
    }
    return 0;
}
*/


// ===== 戦闘初期化（ActionPointsの最初のターンを進める）=====
EMSCRIPTEN_KEEPALIVE
void startBattleLoop(){

      printf("[startBattleLoop] 開始 party=%d enemies=%d\n",
        (int)party.size(), (int)enemies.size());
    /*
    if(party.empty()){
        printf("[startBattleLoop] party が空！initBattle が呼ばれていない可能性\n");
        return;
    }
    if(enemies.empty()){
        printf("[startBattleLoop] enemies が空！\n");
        return;
    }
    */

    //printf("[startBattleLoop] ActionPoints_plus 前\n");
    ap.ActionPoints_plus();
    //printf("[startBattleLoop] ActionPoints_plus 後\n");

    ap.ActionValue_calc();
    //printf("[startBattleLoop] ActionValue_calc 後\n");
    stepBattle();
    //advanceUntilPlayerTurn();
    //printf("[startBattleLoop] advanceUntilPlayerTurn 後\n");
}



// ===== 通常攻撃 =====
EMSCRIPTEN_KEEPALIVE
int doBasicAttack(int charIndex, int enemyIndex){
    BattleLog::clear();
    printf("[debug] 1: 開始\n");

    if(charIndex  < 0 || charIndex  >= (int)party.size())   return 0;
    if(enemyIndex < 0 || enemyIndex >= (int)enemies.size()) return 0;

    printf("[debug] 2: インデックス確認OK charIndex=%d enemyIndex=%d\n",
        charIndex, enemyIndex);
    //printf("[debug] party.size()=%d enemies.size()=%d\n",
    //    (int)party.size(), (int)enemies.size());

    Character* c = party[charIndex];
    printf("[debug] 3: キャラ取得OK name=%s\n", c->name.c_str());

    // ProcessCharacter
    sim.ProcessCharacter(c, 'q', enemyIndex, enemies, party);
    printf("[debug] 4: ProcessCharacter OK\n");

    
    // 変更後：シンプルに直接構築
    std::vector<Enemy*> targetEnemies;
    if(enemyIndex >= 0 && enemyIndex < (int)enemies.size()){
        targetEnemies.push_back(enemies[enemyIndex]);
    }

    //printf("[debug] targetEnemies直接構築 size=%d\n", (int)targetEnemies.size());
    // onTurnEnd
    for(auto& member : party){
        printf("[debug] 6: onTurnEnd 呼び出し member=%s\n",
            member->name.c_str());
        
        // targetEnemies の中身を確認
        for(int k = 0; k < (int)targetEnemies.size(); k++){
            if(targetEnemies[k] == nullptr){
                printf("[debug] targetEnemies[%d] が nullptr!\n", k);
            } else {
                printf("[debug] targetEnemies[%d] = %s HP=%d\n",
                    k, targetEnemies[k]->name.c_str(),
                    targetEnemies[k]->status.CurrentHp);
            }
        }


        member->onTurnEnd(targetEnemies, enemies, party, enemyIndex);
        printf("[debug] 7: onTurnEnd OK\n");
    }

    sim.removeDeadEnemy(enemies, ap);
    printf("[debug] 8: removeDeadEnemy OK enemies.size()=%d\n",
        (int)enemies.size());



    // 再行動処理
    for(int i = 0; i < (int)party.size(); i++){
        printf("[debug] 9 remain[%d] = %d\n", i, party[i]->remainingExtraTurn);
        //デバック
        if(party[i]->oneMore){
            printf("[%s %d -1] onemore は立っている\n",party[i]->name.c_str(), i);
        }else{
            printf("[%s %d -1] onemore は立っていない\n",party[i]->name.c_str(), i);
        }
        if(party[i]->remainingExtraTurn > 0
            && !party[i]->oneMore
            &&  party[i]->isAdditionalTurn){
            party[i]->oneMore = true;
            printf("[debug] 9-1 oneMoreを立てる remain = %d\n", party[i]->remainingExtraTurn);
        }
        
        printf("[debug] 9 remain[%d] = %d\n", i, party[i]->remainingExtraTurn);

        if(party[i]->oneMore){
            printf("[%s %d -1] onemore は立っている\n",party[i]->name.c_str(), i);
        }else{
            printf("[%s %d -1] onemore は立っていない\n",party[i]->name.c_str(), i);
        }

        if(party[i]->oneMore && party[i]->remainingExtraTurn > 0){
            printf("[debug] 9-2: 再行動 i=%d\n", i);
            party[i]->oneMore = false;
            party[i]->isAdditionalTurn = true;
            printf("[debug] 9-3: remainingExtraTurn = %d\n", party[i]->remainingExtraTurn);
            party[i]->remainingExtraTurn--;
            printf("[debug] 9-4: remainingExtraTurn = %d\n", party[i]->remainingExtraTurn);
            ap.ActionPoints_again(party[i]);
            return stepBattle();
        }

        //デバック
        if(party[i]->oneMore){
            printf("[%s %d - 3] onemore は立っている\n",party[i]->name.c_str(), i);
        }
    }

    printf("[debug] 10: バフ処理\n");


    if(!c->isAdditionalTurn){
        c->tickBuffs();
        c->tickDebuffs(context);
        printf("[debug] 11: tickBuffs OK\n");
    }

    c->isAdditionalTurn = false;

    printf("[debug] 12: AP リセット\n");
    ap.ActionPoint_reset_byCharacter(c);
    ap.ActionPoints_plus();
    ap.ActionValue_calc();

    printf("[debug] 13: advanceUntilPlayerTurn 呼び出し\n");
    return stepBattle();
}

// ===== スキル =====
EMSCRIPTEN_KEEPALIVE
int doSkill(int charIndex, int enemyIndex){
    BattleLog::clear();
    if(charIndex  < 0 || charIndex  >= (int)party.size())   return 0;
    if(enemyIndex < 0 || enemyIndex >= (int)enemies.size()) return 0;
    if(!sim.canUseSkill()) return 0;

    Character* c = party[charIndex];
    std::vector<Enemy*> targetEmemies;

    sim.ProcessCharacter(c, 'e', enemyIndex, enemies, party);
    targetEmemies = sim.returnTarget(c, 'e', enemyIndex, enemies, party);
    for(auto& member : party){
        member->onTurnEnd(targetEmemies, enemies, party, enemyIndex);
    }
    sim.removeDeadEnemy(enemies, ap);

    //printf("[Skill後]check3\n");
    //再行動処理
    for(int i = 0; i < party.size(); i++){
        if(party[i]->oneMore && party[i]->remainingExtraTurn > 0){
            party[i]->oneMore = false;
            party[i]->isAdditionalTurn = true;
            party[i]->remainingExtraTurn--;
            ap.ActionPoints_again(party[i]);
            return stepBattle();
        }
    }

    if(!c->isAdditionalTurn){
        c->tickBuffs();
        c->tickDebuffs(context);
        printf("[web_api.cpp] tickBuff 適用\n");
    }

    c->isAdditionalTurn = false;
    //まだ追加ターンがあるときはtrueにする
    for(int i = 0; i < party.size(); i++){
        if(party[i]->remainingExtraTurn > 0 && !party[i]->oneMore && !party[i]->isAdditionalTurn){
            party[i]->oneMore = true;
            party[i]->remainingExtraTurn--;
        }
    }
    
    ap.ActionPoint_reset_byCharacter(c);
    ap.ActionPoints_plus();
    ap.ActionValue_calc();

    return stepBattle();
}

// ===== 奥義 =====
EMSCRIPTEN_KEEPALIVE
int doUltimate(int charIndex, int enemyIndex){
    if(charIndex < 0 || charIndex >= (int)party.size()) return 0;
    if(enemyIndex < 0 || enemyIndex >= (int)enemies.size()) return 0;
    Character* c = party[charIndex];
    if(!c->canUseUltimate()) return 0;

    c->useUltimate(*enemies[enemyIndex], enemies, party, enemyIndex);//ポインタ型の調整がうまくできてないので後で修正する　
    sim.removeDeadEnemy(enemies, ap);

    // 奥義はターンを消費しない（割り込み）ので ActionPoint_reset しない

    for(int i = 0; i < party.size(); i++){
        if(party[i]->oneMore){
            ap.ActionPoints_again(party[i]);
            return stepBattle();
        }
    }

    return stepBattle();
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
        sim.SkillPoints = 0;

       // 2. 他のグローバル変数のクリーンアップ
        for(auto& c : party) delete c;
        party.clear();
        for(auto& e : enemies) delete e;
        enemies.clear();
        
        // ap（ActionPoints）もリセット
        ap = ActionPoints();
    }

    
    
    

} // extern "C"