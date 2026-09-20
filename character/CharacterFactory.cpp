#include <cstdio>

#include "../character/CharacterFactory.h"

#include "../character/characters/Himeko.h"
#include "../character/characters/Seele.h"
#include "../character/characters/Clara.h"
#include "../character/characters/Bronya.h"
#include "../character/characters/Welt.h"
#include "../character/characters/Bailu.h"
#include "../character/characters/Tingyun.h"
#include "../character/characters/Gepard.h"
#include "../enemy/enemies/Jarilo-VI/AutomatonBeetle.h"
#include "../enemy/enemies/Jarilo-VI/AutomatonHound.h"
#include "../enemy/enemies/Jarilo-VI/AutomatonSpider.h"
#include "../enemy/enemies/Jarilo-VI/SilvermaneCannoneer.h"
#include "../enemy/enemies/Jarilo-VI/SilvermaneGunner.h"
#include "../enemy/enemies/Jarilo-VI/SilvermaneSoldier.h"
#include "../enemy/enemies/Test.h"
#include "../loader/JsonLoader.h"
#include "../loader/jsonloader/CharacterJson.h"
#include "../loader/jsonloader/LightConeJson.h"
#include "../loader/jsonloader/RelicJson.h"    
#include "../relic/RelicSet.h"
#include "../lightcone/lightcones/hunt/InTheNight.h"
#include "../lightcone/lightcones/hunt/Adversarial.h"
#include "../lightcone/lightcones/hunt/DartingArrow.h"
#include "../lightcone/lightcones/erudition/NightOnTheMilkyWay.h"
#include "../lightcone/lightcones/erudition/DataBank.h"
#include "../lightcone/lightcones/destruction/SomethingIrreplaceable.h"
#include "../lightcone/lightcones/destruction/CollapsingSky.h"
#include "../lightcone/lightcones/abundance/Cornucopia.h"
#include "../lightcone/lightcones/preservation/Amber.h"
#include "../lightcone/lightcones/harmony/Chorus.h"




//////////////////////
//create関数はmain関数
///////////////////////

Character* CharacterFactory::create(const std::string& name) {

    Character* c = nullptr;

    if (name == "Himeko") c = new Himeko();
    else if( name == "Seele") c = new Seele();
    else if( name == "Clara") c = new Clara();
    else if( name == "Bronya") c = new Bronya();
    else if( name == "Welt") c = new Welt();
    else if( name == "Bailu") c = new Bailu();
    else if( name == "Tingyun") c = new Tingyun();
    else if( name == "Gepard") c = new Gepard();
    else {
        printf("[CharacterFactory] 未知のキャラ: %s\n",
            name.c_str());
        return nullptr;
    }
    printf("[create1] id : %d\n", c->id);

    // JSONからステータスを注入
    c->status = CharacterJson::loadCharacterStatus(name);

    // ★デバッグ：Statusに代入された後の値を出力 [CharacterFactory.cpp]からの呼び出し
    printf("[DEBUG] 代入後 MaxHp=%d Atk=%d Def=%d Spd=%d EP=%.1f Level=%d\n",
        c->status.Hp, c->status.Atk, c->status.Def, c->status.Spd, c->status.MaxEP, c->status.Level);
    printf("[create2] id : %d\n", c->id);
    // 光円錐はキャラクター選択画面で選ぶため、ここでは自動装備しない
    printf("[create] id : %d\n", c->id);

    printf("[DEBUG] 代入後 Hp=%d Atk=%d Def=%d Spd=%d EP=%.1f Level=%d\n\n",
    c->status.Hp, c->status.Atk, c->status.Def, c->status.Spd, c->status.MaxEP, c->status.Level);
        
    //printf("＊＊＊＊＊[デバック] MaxEP = %.1f\n", c->status.MaxEP);
    // JSONから遺物を読んで装備
    std::vector<Relic> relics = RelicJson::loadRelics(name);
    //printf("＊＊＊＊＊[デバック] MaxEP = %.1f\n", c->status.MaxEP);
    if (!relics.empty()) {
        RelicSet relicSet;
        for (const Relic& r : relics) {
            relicSet.equip(r.slot, r);
        }
        //printf("[ca]AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", c->status.AddedHpNotGame, c->status.AddedAtkNotGame, c->status.AddedDefNotGame, c->status.AddedSpdNotGame);
        relicSet.apply(c);   // ステータスに反映
        //printf("[cb]AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", c->status.AddedHpNotGame, c->status.AddedAtkNotGame, c->status.AddedDefNotGame, c->status.AddedSpdNotGame);
    }
    printf("[create] id : %d\n", c->id);
    printf("[cc]AddedHpNotGame=%d AtkValue=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", c->status.AddedHpNotGame, c->status.AtkValue, c->status.AddedAtkNotGame, c->status.AddedDefNotGame, c->status.AddedSpdNotGame);
    
   

    printf("[DEBUG] 代入後 Hp=%d Atk=%d addedAtk=%d NotGame=%d Def=%d Spd=%d EP=%.1f Level=%d\n\n",
    c->status.Hp, c->status.Atk,c->status.AddedAtk, c->status.AddedAtkNotGame, c->status.Def, c->status.Spd, c->status.MaxEP, c->status.Level);


    printf("基礎ステ%d : 追加ステ%d : 追加後ステ%d\n", c->status.Atk, c->status.AddedAtkNotGame, c->status.RealAtk);

      // ★デバッグ：Statusに代入された後の値を出力 [CharacterFactory.cpp]からの呼び出し
    printf("[DEBUG] 代入後 MaxHp=%d Atk=%d Def=%d Spd=%d CritRate=%5f,CritDmg=%5f, MaxEP=%.1f\n",
        c->status.MaxHp, c->status.Atk, c->status.Def, c->status.Spd, c->status.CritRate,
        c->status.MaxEP, c->status.CritDmg);

    
    
    printf("[CharacterFactory] %s を生成しました\n",
        name.c_str());
    
  
    return c;
}

//------------------------------
//敵を生成する
//------------------------------
Enemy* CharacterFactory::createEnemy(const std::string& name){
    Enemy* e = nullptr;
    if(name == "AutomatonBeetle") e = new AutomatonBeetle();
    else if(name == "AutomatonHound") e = new AutomatonHound();
    else if(name == "AutomatonSpider") e = new AutomatonSpider();
    else if(name == "SilvermaneCannoneer") e = new SilvermaneCannoneer();
    else if(name == "SilvermaneGunner") e = new SilvermaneGunner();
    else if(name == "SilvermaneSoldier") e = new SilvermaneSoldier();
    else if(name == "Test") e = new Test();
    else{
        printf("[%s]未知のキャラクター\n", name.c_str());
        return nullptr;
    }

    printf("[EnemyFactory]%sを生成しました\n", 
        name.c_str());
    
    return e;


}



LightCone* CharacterFactory::createLightCone(
    const LightCone& data   
){
    LightCone* lc = nullptr;

    if (data.classkey == "InTheNight") lc = new InTheNight(data.rank);
    else if(data.classkey == "Adversarial") lc = new Adversarial(data.rank);
    else if(data.classkey == "DartingArrow") lc = new DartingArrow(data.rank);
    else if(data.classkey == "NightOnTheMilkyWay") lc = new NightOnTheMilkyWay(data.rank);
    else if(data.classkey == "DataBank") lc = new DataBank(data.rank);
    else if(data.classkey == "SomethingIrreplaceable") lc = new SomethingIrreplaceable(data.rank);
    else if(data.classkey == "CollapsingSky") lc = new CollapsingSky(data.rank);
    else if(data.classkey == "Cornucopia") lc = new Cornucopia(data.rank);
    else if(data.classkey == "Amber") lc = new Amber(data.rank);
    else if(data.classkey == "Chorus") lc = new Chorus(data.rank);
    //else if (data.name == "MomentOfVictory") lc = new MomentOfVictory(data.rank);
    else {
        printf("[CharacterFactory] 未知の光円錐: %s\n", data.name.c_str());
        return nullptr;
    }

    // JSONから読んだ基礎ステータスを上書き注入
    lc->baseStatus = data.baseStatus;
    lc->level      = data.level;
    lc->classkey   = data.classkey;
    lc->name       = data.name;
    lc->rank       = data.rank;

    return lc;
}

LightCone* CharacterFactory::createLightConeByKey(const std::string& key) {
    LightCone data = LightConeJson::loadLightConeByKey(key);
    if (data.name.empty() && data.classkey.empty()) return nullptr;
    return createLightCone(data);
}

//////////////////////
//createPartyはmain関数
////////////////////
std::vector<Character*> CharacterFactory::createParty(
        const std::vector<std::string>& names){
        std::vector<Character*> party;

        if(names.size() > MAX_PARTY_SIZE){
            printf("パーティは%d人までです。",MAX_PARTY_SIZE);
        }
        for(int i = 0;i < names.size();i++){
            Character* c = create(names[i]);
            printf("[create] id : %d\n", c->id);

            if(c != nullptr){
                printf("[create] id : %d\n", c->id);
                party.push_back(c);
            }
        }

        return party;

}

std::vector<Enemy*> CharacterFactory::createEnemyParty(
    const std::vector<std::string>& names
){
    std::vector<Enemy*> enemies;

    if(names.size() > MAX_ENEMY_SIZE){
        printf("パーティは%d体までです\n", MAX_ENEMY_SIZE);
    }

    for(int i = 0; i < names.size(); i++){
        Enemy* e = createEnemy(names[i]);

        if(e != nullptr){
            enemies.push_back(e);
        }
        
    }
    return enemies;

}


void CharacterFactory::destroyParty(std::vector<Character*>& party){
    for(auto& c : party) delete c;
    party.clear();
}