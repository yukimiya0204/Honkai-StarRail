#include <cstdio>

#include "CharacterFactory.h"

#include "characters\erudition\Himeko\Himeko.h"
#include "characters\hunt\Seele\Seele.h"
#include "characters\destruction\Clara\Clara.h"
#include "characters\destruction\Blade\Blade.h"
#include "characters\harmony\Bronya\Bronya.h"
#include "characters\nihility\Welt\Welt.h"
#include "characters\nihility\Kafka\Kafka.h"
#include "characters\nihility\SilverWolf\SilverWolf.h"
#include "characters\abundance\Bailu\Bailu.h"
#include "characters\harmony\Tingyun\Tingyun.h"
#include "characters\preservation\Gepard\Gepard.h"
#include "..\enemy\enemies\Jarilo-VI\AutomatonBeetle\AutomatonBeetle.h"
#include "..\enemy\enemies\Jarilo-VI\AutomatonHound\AutomatonHound.h"
#include "..\enemy\enemies\Jarilo-VI\AutomatonSpider\AutomatonSpider.h"
#include "..\enemy\enemies\Jarilo-VI\SilvermaneCannoneer\SilvermaneCannoneer.h"
#include "..\enemy\enemies\Jarilo-VI\SilvermaneGunner\SilvermaneGunner.h"
#include "..\enemy\enemies\Jarilo-VI\SilvermaneSoldier\SilvermaneSoldier.h"
#include "..\enemy\enemies\Test\Test.h"
#include "..\loader\JsonLoader.h"
#include "..\loader\jsonloader\CharacterJson.h"
#include "..\loader\jsonloader\LightconeJson.h"
#include "..\loader\jsonloader\RelicJson.h"    
#include "..\relic\RelicSet.h"
#include "..\lightcone\lightcones\hunt\InTheNight.h"
#include "..\lightcone\lightcones\hunt\Adversarial.h"
#include "..\lightcone\lightcones\hunt\Arrows.h"
#include "..\lightcone\lightcones\hunt\DartingArrow.h"
#include "..\lightcone\lightcones\hunt\Swordplay.h"
#include "..\lightcone\lightcones\hunt\SubscribeForMore.h"
#include "..\lightcone\lightcones\hunt\RiverFlowsInSpring.h"
#include "..\lightcone\lightcones\hunt\ShadowedByNight.h"
#include "..\lightcone\lightcones\hunt\OnlySilenceRemains.h"
#include "..\lightcone\lightcones\hunt\ReturnToDarkness.h"
#include "..\lightcone\lightcones\hunt\FinalVictor.h"
#include "..\lightcone\lightcones\hunt\SeeYouAtTheEnd.h"
#include "..\lightcone\lightcones\hunt\RaceToTheHorizon.h"
#include "..\lightcone\lightcones\erudition\NightOnTheMilkyWay.h"
#include "..\lightcone\lightcones\erudition\DataBank.h"
#include "..\lightcone\lightcones\erudition\Passkey.h"
#include "..\lightcone\lightcones\erudition\Sagacity.h"
#include "..\lightcone\lightcones\erudition\ADreamScentedInWheat.h"
#include "..\lightcone\lightcones\erudition\TheBirthOfTheSelf.h"
#include "..\lightcone\lightcones\erudition\MakeTheWorldClamor.h"
#include "..\lightcone\lightcones\erudition\GeniusesRepose.h"
#include "..\lightcone\lightcones\erudition\TheSeriousnessOfBreakfast.h"
#include "..\lightcone\lightcones\erudition\TodayIsAnotherPeacefulDay.h"
#include "..\lightcone\lightcones\erudition\TheDayTheCosmosFell.h"
#include "..\lightcone\lightcones\erudition\AfterTheCharmonyFall.h"
#include "..\lightcone\lightcones\erudition\TheGreatCosmicEnterprise.h"
#include "..\lightcone\lightcones\destruction\SomethingIrreplaceable.h"
#include "..\lightcone\lightcones\destruction\CollapsingSky.h"
#include "..\lightcone\lightcones\destruction\MutualDemise.h"
#include "..\lightcone\lightcones\destruction\ShatteredHome.h"
#include "..\lightcone\lightcones\destruction\UnderTheBlueSky.h"
#include "..\lightcone\lightcones\destruction\NowhereToRun.h"
#include "..\lightcone\lightcones\destruction\IndeliblePromise.h"
#include "..\lightcone\lightcones\destruction\ASecretVow.h"
#include "..\lightcone\lightcones\destruction\WoofWalkTime.h"
#include "..\lightcone\lightcones\destruction\ATrailOfBygoneBlood.h"
#include "..\lightcone\lightcones\destruction\TheMolesWelcomeYou.h"
#include "..\lightcone\lightcones\destruction\FlamesAfar.h"
#include "..\lightcone\lightcones\destruction\NinjaRecordSoundHunt.h"
#include "..\lightcone\lightcones\abundance\Cornucopia.h"
#include "..\lightcone\lightcones\abundance\FineFruit.h"
#include "..\lightcone\lightcones\abundance\Multiplication.h"
#include "..\lightcone\lightcones\abundance\PostOpConversation.h"
#include "..\lightcone\lightcones\abundance\SharedFeeling.h"
#include "..\lightcone\lightcones\abundance\PerfectTiming.h"
#include "..\lightcone\lightcones\abundance\QuidProQuo.h"
#include "..\lightcone\lightcones\abundance\WhatIsReal.h"
#include "..\lightcone\lightcones\abundance\DreamsMontage.h"
#include "..\lightcone\lightcones\abundance\HeyOverHere.h"
#include "..\lightcone\lightcones\abundance\WarmthShortensColdNights.h"
#include "..\lightcone\lightcones\abundance\UntoTomorrowsMorrow.h"
#include "..\lightcone\lightcones\nihility\BeforeTheTutorialMissionStarts.h"
#include "..\lightcone\lightcones\nihility\BoundlessChoreo.h"
#include "..\lightcone\lightcones\nihility\EyesOfThePrey.h"
#include "..\lightcone\lightcones\nihility\Fermata.h"
#include "..\lightcone\lightcones\nihility\HiddenShadow.h"
#include "..\lightcone\lightcones\nihility\GoodNightAndSleepWell.h"
#include "..\lightcone\lightcones\nihility\Loop.h"
#include "..\lightcone\lightcones\nihility\HolidayThermaeEscapade.h"
#include "..\lightcone\lightcones\nihility\ItsShowtime.h"
#include "..\lightcone\lightcones\nihility\ResolutionShinesAsPearlsOfSweat.h"
#include "..\lightcone\lightcones\nihility\WeWillMeetAgain.h"
#include "..\lightcone\lightcones\nihility\Void.h"
#include "..\lightcone\lightcones\preservation\Amber.h"
#include "..\lightcone\lightcones\preservation\Defense.h"
#include "..\lightcone\lightcones\preservation\ConcertForTwo.h"
#include "..\lightcone\lightcones\preservation\DayOneOfMyNewLife.h"
#include "..\lightcone\lightcones\preservation\DestinysThreadsForewoven.h"
#include "..\lightcone\lightcones\preservation\JourneyForeverPeaceful.h"
#include "..\lightcone\lightcones\preservation\LandausChoice.h"
#include "..\lightcone\lightcones\preservation\Pioneering.h"
#include "..\lightcone\lightcones\preservation\ThisIsMe.h"
#include "..\lightcone\lightcones\preservation\TrendOfTheUniversalMarket.h"
#include "..\lightcone\lightcones\preservation\WeAreWildfire.h"
#include "..\lightcone\lightcones\harmony\Chorus.h"
#include "..\lightcone\lightcones\harmony\Mediation.h"
#include "..\lightcone\lightcones\harmony\MemoriesOfThePast.h"
#include "..\lightcone\lightcones\harmony\MeshingCogs.h"
#include "..\lightcone\lightcones\harmony\PlanetaryRendezvous.h"
#include "..\lightcone\lightcones\harmony\DanceDanceDance.h"
#include "..\lightcone\lightcones\harmony\PastAndFuture.h"
#include "..\lightcone\lightcones\harmony\DreamvilleAdventure.h"
#include "..\lightcone\lightcones\harmony\PoisedToBloom.h"
#include "..\lightcone\lightcones\harmony\ForTomorrowsJourney.h"
#include "..\lightcone\lightcones\harmony\TheForeverVictual.h"
#include "..\lightcone\lightcones\harmony\CarveTheMoonWeaveTheClouds.h"
#include "..\lightcone\lightcones\harmony\InPursuitOfTheWind.h"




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
    else if( name == "Kafka") c = new Kafka();
    else if( name == "SilverWolf") c = new SilverWolf();
    else if( name == "Blade") c = new Blade();
    else {
        printf("[CharacterFactory] 未知のキャラ: %s\n",
            name.c_str());
        return nullptr;
    }
    printf("[create1] id : %d\n", c->id);

    // JSONからステータスを注入
    Status loadedStatus = CharacterJson::loadCharacterStatus(name);
    loadedStatus.additionalAbility1_isOn = c->status.additionalAbility1_isOn;
    loadedStatus.additionalAbility2_isOn = c->status.additionalAbility2_isOn;
    loadedStatus.additionalAbility3_isOn = c->status.additionalAbility3_isOn;
    c->status = loadedStatus;

    // ★デバッグ：Statusに代入された後の値を出力 [CharacterFactory.cpp]からの呼び出し
    printf("[DEBUG] 代入後 MaxHp=%d Atk=%d Def=%d Spd=%d EP=%.1f Level=%d\n",
        c->status.hp, c->status.Atk, c->status.Def, c->status.spd, c->status.maxEP, c->status.Level);
    printf("[create2] id : %d\n", c->id);
    // 光円錐はキャラクター選択画面で選ぶため、ここでは自動装備しない
    printf("[create] id : %d\n", c->id);

    printf("[DEBUG] 代入後 Hp=%d Atk=%d Def=%d Spd=%d EP=%.1f Level=%d\n\n",
    c->status.hp, c->status.Atk, c->status.Def, c->status.spd, c->status.maxEP, c->status.Level);
        
    // JSONから遺物を読んで装備
    std::vector<Relic> relics = RelicJson::loadRelics(name);
    if (!relics.empty()) {
        RelicSet relicSet;
        for (const Relic& r : relics) {
            relicSet.equip(r.slot, r);
        }
        relicSet.apply(c);   // ステータスに反映
    }
    printf("[create] id : %d\n", c->id);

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



Lightcone* CharacterFactory::createlightcone(
    const Lightcone& data
){
    Lightcone* lc = nullptr;

    if (data.classkey == "InTheNight") lc = new InTheNight(data.rank);
    else if(data.classkey == "Adversarial") lc = new Adversarial(data.rank);
    else if(data.classkey == "Arrows") lc = new Arrows(data.rank);
    else if(data.classkey == "DartingArrow") lc = new DartingArrow(data.rank);
    else if(data.classkey == "Swordplay") lc = new Swordplay(data.rank);
    else if(data.classkey == "SubscribeForMore") lc = new SubscribeForMore(data.rank);
    else if(data.classkey == "RiverFlowsInSpring") lc = new RiverFlowsInSpring(data.rank);
    else if(data.classkey == "ShadowedByNight") lc = new ShadowedByNight(data.rank);
    else if(data.classkey == "OnlySilenceRemains") lc = new OnlySilenceRemains(data.rank);
    else if(data.classkey == "ReturnToDarkness") lc = new ReturnToDarkness(data.rank);
    else if(data.classkey == "FinalVictor") lc = new FinalVictor(data.rank);
    else if(data.classkey == "SeeYouAtTheEnd") lc = new SeeYouAtTheEnd(data.rank);
    else if(data.classkey == "RaceToTheHorizon") lc = new RaceToTheHorizon(data.rank);
    else if(data.classkey == "NightOnTheMilkyWay") lc = new NightOnTheMilkyWay(data.rank);
    else if(data.classkey == "DataBank") lc = new DataBank(data.rank);
    else if(data.classkey == "Passkey") lc = new Passkey(data.rank);
    else if(data.classkey == "Sagacity") lc = new Sagacity(data.rank);
    else if(data.classkey == "ADreamScentedInWheat") lc = new ADreamScentedInWheat(data.rank);
    else if(data.classkey == "TheBirthOfTheSelf") lc = new TheBirthOfTheSelf(data.rank);
    else if(data.classkey == "MakeTheWorldClamor") lc = new MakeTheWorldClamor(data.rank);
    else if(data.classkey == "GeniusesRepose") lc = new GeniusesRepose(data.rank);
    else if(data.classkey == "TheSeriousnessOfBreakfast") lc = new TheSeriousnessOfBreakfast(data.rank);
    else if(data.classkey == "TodayIsAnotherPeacefulDay") lc = new TodayIsAnotherPeacefulDay(data.rank);
    else if(data.classkey == "TheDayTheCosmosFell") lc = new TheDayTheCosmosFell(data.rank);
    else if(data.classkey == "AfterTheCharmonyFall") lc = new AfterTheCharmonyFall(data.rank);
    else if(data.classkey == "TheGreatCosmicEnterprise") lc = new TheGreatCosmicEnterprise(data.rank);
    else if(data.classkey == "SomethingIrreplaceable") lc = new SomethingIrreplaceable(data.rank);
    else if(data.classkey == "CollapsingSky") lc = new CollapsingSky(data.rank);
    else if(data.classkey == "MutualDemise") lc = new MutualDemise(data.rank);
    else if(data.classkey == "ShatteredHome") lc = new ShatteredHome(data.rank);
    else if(data.classkey == "UnderTheBlueSky") lc = new UnderTheBlueSky(data.rank);
    else if(data.classkey == "NowhereToRun") lc = new NowhereToRun(data.rank);
    else if(data.classkey == "IndeliblePromise") lc = new IndeliblePromise(data.rank);
    else if(data.classkey == "ASecretVow") lc = new ASecretVow(data.rank);
    else if(data.classkey == "WoofWalkTime") lc = new WoofWalkTime(data.rank);
    else if(data.classkey == "ATrailOfBygoneBlood") lc = new ATrailOfBygoneBlood(data.rank);
    else if(data.classkey == "TheMolesWelcomeYou") lc = new TheMolesWelcomeYou(data.rank);
    else if(data.classkey == "FlamesAfar") lc = new FlamesAfar(data.rank);
    else if(data.classkey == "NinjaRecordSoundHunt") lc = new NinjaRecordSoundHunt(data.rank);
    else if(data.classkey == "Cornucopia") lc = new Cornucopia(data.rank);
    else if(data.classkey == "FineFruit") lc = new FineFruit(data.rank);
    else if(data.classkey == "Multiplication") lc = new Multiplication(data.rank);
    else if(data.classkey == "PostOpConversation") lc = new PostOpConversation(data.rank);
    else if(data.classkey == "SharedFeeling") lc = new SharedFeeling(data.rank);
    else if(data.classkey == "PerfectTiming") lc = new PerfectTiming(data.rank);
    else if(data.classkey == "QuidProQuo") lc = new QuidProQuo(data.rank);
    else if(data.classkey == "WhatIsReal") lc = new WhatIsReal(data.rank);
    else if(data.classkey == "DreamsMontage") lc = new DreamsMontage(data.rank);
    else if(data.classkey == "HeyOverHere") lc = new HeyOverHere(data.rank);
    else if(data.classkey == "WarmthShortensColdNights") lc = new WarmthShortensColdNights(data.rank);
    else if(data.classkey == "UntoTomorrowsMorrow") lc = new UntoTomorrowsMorrow(data.rank);
    else if(data.classkey == "BeforeTheTutorialMissionStarts") lc = new BeforeTheTutorialMissionStarts(data.rank);
    else if(data.classkey == "BoundlessChoreo") lc = new BoundlessChoreo(data.rank);
    else if(data.classkey == "EyesOfThePrey") lc = new EyesOfThePrey(data.rank);
    else if(data.classkey == "Fermata") lc = new Fermata(data.rank);
    else if(data.classkey == "HiddenShadow") lc = new HiddenShadow(data.rank);
    else if(data.classkey == "GoodNightAndSleepWell") lc = new GoodNightAndSleepWell(data.rank);
    else if(data.classkey == "Loop") lc = new Loop(data.rank);
    else if(data.classkey == "HolidayThermaeEscapade") lc = new HolidayThermaeEscapade(data.rank);
    else if(data.classkey == "ItsShowtime") lc = new ItsShowtime(data.rank);
    else if(data.classkey == "ResolutionShinesAsPearlsOfSweat") lc = new ResolutionShinesAsPearlsOfSweat(data.rank);
    else if(data.classkey == "WeWillMeetAgain") lc = new WeWillMeetAgain(data.rank);
    else if(data.classkey == "Void") lc = new Void(data.rank);
    else if(data.classkey == "Amber") lc = new Amber(data.rank);
    else if(data.classkey == "Defense") lc = new Defense(data.rank);
    else if(data.classkey == "ConcertForTwo") lc = new ConcertForTwo(data.rank);
    else if(data.classkey == "DayOneOfMyNewLife") lc = new DayOneOfMyNewLife(data.rank);
    else if(data.classkey == "DestinysThreadsForewoven") lc = new DestinysThreadsForewoven(data.rank);
    else if(data.classkey == "JourneyForeverPeaceful") lc = new JourneyForeverPeaceful(data.rank);
    else if(data.classkey == "LandausChoice") lc = new LandausChoice(data.rank);
    else if(data.classkey == "Pioneering") lc = new Pioneering(data.rank);
    else if(data.classkey == "ThisIsMe") lc = new ThisIsMe(data.rank);
    else if(data.classkey == "TrendOfTheUniversalMarket") lc = new TrendOfTheUniversalMarket(data.rank);
    else if(data.classkey == "WeAreWildfire") lc = new WeAreWildfire(data.rank);
    else if(data.classkey == "Chorus") lc = new Chorus(data.rank);
    else if(data.classkey == "Mediation") lc = new Mediation(data.rank);
    else if(data.classkey == "MemoriesOfThePast") lc = new MemoriesOfThePast(data.rank);
    else if(data.classkey == "MeshingCogs") lc = new MeshingCogs(data.rank);
    else if(data.classkey == "PlanetaryRendezvous") lc = new PlanetaryRendezvous(data.rank);
    else if(data.classkey == "DanceDanceDance") lc = new DanceDanceDance(data.rank);
    else if(data.classkey == "PastAndFuture") lc = new PastAndFuture(data.rank);
    else if(data.classkey == "DreamvilleAdventure") lc = new DreamvilleAdventure(data.rank);
    else if(data.classkey == "PoisedToBloom") lc = new PoisedToBloom(data.rank);
    else if(data.classkey == "ForTomorrowsJourney") lc = new ForTomorrowsJourney(data.rank);
    else if(data.classkey == "TheForeverVictual") lc = new TheForeverVictual(data.rank);
    else if(data.classkey == "CarveTheMoonWeaveTheClouds") lc = new CarveTheMoonWeaveTheClouds(data.rank);
    else if(data.classkey == "InPursuitOfTheWind") lc = new InPursuitOfTheWind(data.rank);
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

Lightcone* CharacterFactory::createlightconeByKey(const std::string& key) {
    Lightcone data = LightconeJson::loadlightconeByKey(key);
    if (data.name.empty() && data.classkey.empty()) return nullptr;
    return createlightcone(data);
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