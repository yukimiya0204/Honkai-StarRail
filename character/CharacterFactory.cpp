#include <cstdio>

// src/character/CharacterFactory.cpp
#include "../character/CharacterFactory.h"

#include "../character/characters/Himeko.h"
#include "../character/characters/Seele.h"
#include "../enemy/enemies/SlimeEnemy.h"
#include "../loader/JsonLoader.h"
#include "../loader/jsonloader/CharacterJson.h"
#include "../loader/jsonloader/LightConeJson.h"
#include "../loader/jsonloader/RelicJson.h"    
#include "../relic/RelicSet.h"
#include "../lightcone/lightcones/hunt/InTheNight.h"
#include "../lightcone/lightcones/erudition/NightOnTheMilkyWay.h"


//////////////////////
//create関数はmain関数
///////////////////////

Character* CharacterFactory::create(const std::string& name) {

    Character* c = nullptr;

    if (name == "Himeko") c = new Himeko();
    else if( name == "Seele") c = new Seele();
    else {
        printf("[CharacterFactory] 未知のキャラ: %s\n",
            name.c_str());
        return nullptr;
    }

    // JSONからステータスを注入
    c->status = CharacterJson::loadCharacterStatus(name);

    // ★デバッグ：Statusに代入された後の値を出力 [CharacterFactory.cpp]からの呼び出し
    printf("[DEBUG] 代入後 MaxHp=%d Atk=%d Def=%d Spd=%d EP=%.1f Level=%d\n",
        c->status.Hp, c->status.Atk, c->status.Def, c->status.Spd, c->status.MaxEP, c->status.Level);

    LightCone lcData = LightConeJson::loadLightCone(name);
   
    printf("[DEBUG] 代入後 Hp=%d Atk=%d Def=%d Spd=%d EP=%.1f Level=%d\n\n",
    c->status.Hp, c->status.Atk, c->status.Def, c->status.Spd, c->status.MaxEP, c->status.Level);

    if(!lcData.name.empty()){
        LightCone* lc = createLightCone(lcData);
        printf("[createLightCone関数後] 代入後 Hp=%d Atk=%d Def=%d Spd=%d EP=%.1f Level=%d\n\n",
        c->status.Hp, c->status.Atk, c->status.Def, c->status.Spd, c->status.MaxEP, c->status.Level);
        c->equipLightCone(lc);//装備後の効果をステータスに追加する
         printf("[DEBUG] 代入後 Hp=%d Atk=%d Def=%d Spd=%d EP=%.1f Level=%d\n\n",
    c->status.Hp, c->status.Atk, c->status.Def, c->status.Spd, c->status.MaxEP, c->status.Level);
    }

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
        printf("[ca]AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", c->status.AddedHpNotGame, c->status.AddedAtkNotGame, c->status.AddedDefNotGame, c->status.AddedSpdNotGame);
        relicSet.apply(c);   // ステータスに反映
        printf("[cb]AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", c->status.AddedHpNotGame, c->status.AddedAtkNotGame, c->status.AddedDefNotGame, c->status.AddedSpdNotGame);
    }   
    printf("[cc]AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", c->status.AddedHpNotGame, c->status.AddedAtkNotGame, c->status.AddedDefNotGame, c->status.AddedSpdNotGame);
    
    
    c->Status_Atk_calc(false);
    printf("[c atk]AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", c->status.AddedHpNotGame, c->status.AddedAtkNotGame, c->status.AddedDefNotGame, c->status.AddedSpdNotGame);
    c->Status_Def_calc(false);
    printf("[c def]AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", c->status.AddedHpNotGame, c->status.AddedAtkNotGame, c->status.AddedDefNotGame, c->status.AddedSpdNotGame);
    c->Status_Hp_calc(false);
    printf("[c hp]AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", c->status.AddedHpNotGame, c->status.AddedAtkNotGame, c->status.AddedDefNotGame, c->status.AddedSpdNotGame);
    c->Status_Spd_calc(false);
    printf("[c spd]AddedHpNotGame=%d AddedAtkNotGame=%d AddedDefNotGame=%d AddedSpdNotGame=%d\n", c->status.AddedHpNotGame, c->status.AddedAtkNotGame, c->status.AddedDefNotGame, c->status.AddedSpdNotGame);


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
    if(name == "SlimeEnemy") e = new SlimeEnemy();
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
    else if(data.classkey == "NightOnTheMilkyWay") lc = new NightOnTheMilkyWay(data.rank);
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

            if(c != nullptr){
                c->id = (Unit_ID)i;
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
            e->id = ENEMY_ID_BASE + i;
            enemies.push_back(e);
        }
        
    }
    return enemies;

}


void CharacterFactory::destroyParty(std::vector<Character*>& party){
    for(auto& c : party) delete c;
    party.clear();
}