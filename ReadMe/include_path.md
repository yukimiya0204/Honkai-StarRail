# include_path

各 `.h`／`.cpp` ファイルが直接 `#include` しているファイルを、ファイル名だけで示します。ディレクトリパスは省略しています。
取り込み先の数が少ないファイルから順に並べ、同数の場合はファイル名順にしています。

- 対象: 追跡されている `.h`／`.cpp`（`emsdk/` 配下を除く）
- 見出しの数値は整理後の直接の取り込み数です。
- リスト内のヘッダ名の横の数値は、そのヘッダ自身の直接の `#include` 記述数です。再帰的な合計ではありません。
- 標準ライブラリや外部ヘッダなど、対象ソースで確認できないものは「対象外」と表示します。
- 61ファイルから重複includeを93件削除しました。対象ヘッダには `#pragma once` があり、各ファイルの最初の1件を保持しています。
- 削除した重複の件数は、保持した項目の横に「削除」と記載しています。削除した分は取り込み数に含みません。
- 不要と確実に判断できないincludeは削除していません。
- 検証: 変更した61ファイルのプリプロセス結果が、空行を除いて削除前後で一致しました。構文チェックは変更前から既存の `override` エラーがあり、ビルド成功は未確認です。

## `AutomatonBeetleDamageCalc.cpp` (0)
- 取り込みなし

## `AutomatonBeetleDamageCalc.h` (0)
- 取り込みなし

## `AutomatonHoundDamageCalc.cpp` (0)
- 取り込みなし

## `AutomatonHoundDamageCalc.h` (0)
- 取り込みなし

## `AutomatonSpiderDamageCalc.cpp` (0)
- 取り込みなし

## `AutomatonSpiderDamageCalc.h` (0)
- 取り込みなし

## `BuffId.h` (0)
- 取り込みなし

## `Element.h` (0)
- 取り込みなし

## `FuriaeArcherDamageCalc.cpp` (0)
- 取り込みなし

## `FuriaeArcherDamageCalc.h` (0)
- 取り込みなし

## `Jingliu.cpp` (0)
- 取り込みなし

## `Jingliu.h` (0)
- 取り込みなし

## `JingliuTables.h` (0)
- 取り込みなし

## `Luocha.cpp` (0)
- 取り込みなし

## `Luocha.h` (0)
- 取り込みなし

## `LuochaTables.h` (0)
- 取り込みなし

## `Math.h` (0)
- 取り込みなし

## `SilvermaneCannoneerDamageCalc.cpp` (0)
- 取り込みなし

## `SilvermaneCannoneerDamageCalc.h` (0)
- 取り込みなし

## `SilvermaneGunnerDamageCalc.cpp` (0)
- 取り込みなし

## `SilvermaneGunnerDamageCalc.h` (0)
- 取り込みなし

## `SilvermaneSoldierDamageCalc.cpp` (0)
- 取り込みなし

## `SilvermaneSoldierDamageCalc.h` (0)
- 取り込みなし

## `Table.h` (0)
- 取り込みなし

## `TestDamageCalc.cpp` (0)
- 取り込みなし

## `TestDamageCalc.h` (0)
- 取り込みなし

## `ADreamScentedInWheat.h` (1)
- `LightCone.h` (6)

## `Adversarial.h` (1)
- `LightCone.h` (6)

## `AfterTheCharmonyFall.h` (1)
- `LightCone.h` (6)

## `ALittleGetaway.cpp` (1)
- `ALittleGetaway.h` (1)

## `ALittleGetaway.h` (1)
- `LightCone.h` (6)

## `Amber.h` (1)
- `LightCone.h` (6)

## `Arrows.h` (1)
- `LightCone.h` (6)

## `ASecretVow.h` (1)
- `LightCone.h` (6)

## `ATrailOfBygoneBlood.h` (1)
- `LightCone.h` (6)

## `AutomatonBeetle.h` (1)
- `Enemy.h` (5)

## `AutomatonHound.h` (1)
- `Enemy.h` (5)

## `AutomatonSpider.h` (1)
- `Enemy.h` (5)

## `BailuDamageCalc.cpp` (1)
- `BailuDamageCalc.h` (2)

## `BailuTables.cpp` (1)
- `BailuTables.h` (1)

## `BailuTables.h` (1)
- `CharacterTable.h` (2)

## `BeforeTheTutorialMissionStarts.h` (1)
- `LightCone.h` (6)

## `BladeTables.cpp` (1)
- `BladeTables.h` (1)

## `BladeTables.h` (1)
- `CharacterTable.h` (2)

## `BoundlessChoreo.h` (1)
- `LightCone.h` (6)

## `BronyaDamageCalc.cpp` (1)
- `BronyaDamageCalc.h` (2)

## `BronyaTables.cpp` (1)
- `BronyaTables.h` (1)

## `BronyaTables.h` (1)
- `CharacterTable.h` (2)

## `CarveTheMoonWeaveTheClouds.h` (1)
- `LightCone.h` (6)

## `Chorus.h` (1)
- `LightCone.h` (6)

## `ClaraDamageCalc.cpp` (1)
- `ClaraDamageCalc.h` (2)

## `ClaraTables.cpp` (1)
- `ClaraTables.h` (1)

## `ClaraTables.h` (1)
- `CharacterTable.h` (2)

## `CollapsingSky.h` (1)
- `LightCone.h` (6)

## `ConcertForTwo.h` (1)
- `LightCone.h` (6)

## `Cornucopia.h` (1)
- `LightCone.h` (6)

## `DanceDanceDance.h` (1)
- `LightCone.h` (6)

## `DartingArrow.h` (1)
- `LightCone.h` (6)

## `DataBank.h` (1)
- `LightCone.h` (6)

## `DayOneOfMyNewLife.h` (1)
- `LightCone.h` (6)

## `Defense.h` (1)
- `LightCone.h` (6)

## `DestinysThreadsForewoven.h` (1)
- `LightCone.h` (6)

## `DreamsMontage.h` (1)
- `LightCone.h` (6)

## `DreamvilleAdventure.h` (1)
- `LightCone.h` (6)

## `EnemyIdgenerator.cpp` (1)
- `EnemyIdGenerator.h` (1)

## `EnemyIdGenerator.h` (1)
- `Types.h` (3)

## `EyesOfThePrey.h` (1)
- `LightCone.h` (6)

## `Fermata.h` (1)
- `LightCone.h` (6)

## `FinalVictor.h` (1)
- `LightCone.h` (6)

## `FineFruit.h` (1)
- `LightCone.h` (6)

## `FlamesAfar.h` (1)
- `LightCone.h` (6)

## `FlyIntoAPinkTomorrow.cpp` (1)
- `FlyIntoAPinkTomorrow.h` (1)

## `FlyIntoAPinkTomorrow.h` (1)
- `LightCone.h` (6)

## `ForTomorrowsJourney.h` (1)
- `LightCone.h` (6)

## `FuriaeArcher.h` (1)
- `Enemy.h` (5)

## `GeniusesGreetings.cpp` (1)
- `GeniusesGreetings.h` (1)

## `GeniusesGreetings.h` (1)
- `LightCone.h` (6)

## `GeniusesRepose.h` (1)
- `LightCone.h` (6)

## `GepardDamageCalc.cpp` (1)
- `GepardDamageCalc.h` (2)

## `GepardTables.cpp` (1)
- `GepardTables.h` (1)

## `GepardTables.h` (1)
- `CharacterTable.h` (2)

## `GoodNightAndSleepWell.h` (1)
- `LightCone.h` (6)

## `HeyOverHere.h` (1)
- `LightCone.h` (6)

## `HiddenShadow.h` (1)
- `LightCone.h` (6)

## `HimekoTables.cpp` (1)
- `HimekoTables.h` (1)

## `HimekoTables.h` (1)
- `CharacterTable.h` (2)

## `HolidayThermaeEscapade.h` (1)
- `LightCone.h` (6)

## `IndeliblePromise.h` (1)
- `LightCone.h` (6)

## `InPursuitOfTheWind.h` (1)
- `LightCone.h` (6)

## `InTheNight.h` (1)
- `LightCone.h` (6)

## `ItsShowtime.h` (1)
- `LightCone.h` (6)

## `JingliuDamageCalc.cpp` (1)
- `JingliuDamageCalc.h` (1)

## `JingliuDamageCalc.h` (1)
- `DamageCalc.h` (5)

## `JingliuTables.cpp` (1)
- `JingliuTables.h` (0)

## `JourneyForeverPeaceful.h` (1)
- `LightCone.h` (6)

## `KafkaTables.cpp` (1)
- `KafkaTables.h` (1)

## `KafkaTables.h` (1)
- `CharacterTable.h` (2)

## `LandausChoice.h` (1)
- `LightCone.h` (6)

## `LingeringTear.h` (1)
- `LightCone.h` (6)

## `Loop.h` (1)
- `LightCone.h` (6)

## `LuochaDamageCalc.cpp` (1)
- `LuochaDamageCalc.h` (1)

## `LuochaDamageCalc.h` (1)
- `DamageCalc.h` (5)

## `LuochaTables.cpp` (1)
- `LuochaTables.h` (0)

## `MakeTheWorldClamor.h` (1)
- `LightCone.h` (6)

## `Mediation.h` (1)
- `LightCone.h` (6)

## `MemoriesOfThePast.h` (1)
- `LightCone.h` (6)

## `MeshingCogs.h` (1)
- `LightCone.h` (6)

## `Multiplication.h` (1)
- `LightCone.h` (6)

## `MushyShroomysAdventures.cpp` (1)
- `MushyShroomysAdventures.h` (1)

## `MushyShroomysAdventures.h` (1)
- `LightCone.h` (6)

## `MutualDemise.h` (1)
- `LightCone.h` (6)

## `NightOnTheMilkyWay.h` (1)
- `LightCone.h` (6)

## `NinjaRecordSoundHunt.h` (1)
- `LightCone.h` (6)

## `NowhereToRun.h` (1)
- `LightCone.h` (6)

## `OnlySilenceRemains.h` (1)
- `LightCone.h` (6)

## `Passkey.h` (1)
- `LightCone.h` (6)

## `PastAndFuture.h` (1)
- `LightCone.h` (6)

## `PerfectTiming.h` (1)
- `LightCone.h` (6)

## `Pioneering.h` (1)
- `LightCone.h` (6)

## `PlanetaryRendezvous.h` (1)
- `LightCone.h` (6)

## `PoisedToBloom.h` (1)
- `LightCone.h` (6)

## `PostOpConversation.h` (1)
- `LightCone.h` (6)

## `QuidProQuo.h` (1)
- `LightCone.h` (6)

## `RaceToTheHorizon.h` (1)
- `LightCone.h` (6)

## `Relic.cpp` (1)
- `Relic.h` (4)

## `Reminiscence.cpp` (1)
- `Reminiscence.h` (1)

## `Reminiscence.h` (1)
- `LightCone.h` (6)

## `ResolutionShinesAsPearlsOfSweat.h` (1)
- `LightCone.h` (6)

## `ReturnToDarkness.h` (1)
- `LightCone.h` (6)

## `RiverFlowsInSpring.h` (1)
- `LightCone.h` (6)

## `Sagacity.h` (1)
- `LightCone.h` (6)

## `SeeleTables.cpp` (1)
- `SeeleTables.h` (1)

## `SeeleTables.h` (1)
- `CharacterTable.h` (2)

## `SeeYouAtTheEnd.h` (1)
- `LightCone.h` (6)

## `Shadowburn.cpp` (1)
- `Shadowburn.h` (1)

## `Shadowburn.h` (1)
- `LightCone.h` (6)

## `ShadowedByNight.h` (1)
- `LightCone.h` (6)

## `SharedFeeling.h` (1)
- `LightCone.h` (6)

## `ShatteredHome.h` (1)
- `LightCone.h` (6)

## `SilvermaneCannoneer.h` (1)
- `Enemy.h` (5)

## `SilvermaneGunner.h` (1)
- `Enemy.h` (5)

## `SilvermaneSoldier.h` (1)
- `Enemy.h` (5)

## `SilverWolf_EnhancedTables.cpp` (1)
- `SilverWolf_EnhancedTables.h` (1)

## `SilverWolf_EnhancedTables.h` (1)
- `CharacterTable.h` (2)

## `SilverWolfDamageCalc.cpp` (1)
- `SilverWolfDamageCalc.h` (2)

## `SilverWolfEnhancedDamageCalc.cpp` (1)
- `SilverWolfEnhancedDamageCalc.h` (2)

## `SilverWolfTables.cpp` (1)
- `SilverWolfTables.h` (1)

## `SilverWolfTables.h` (1)
- `CharacterTable.h` (2)

## `Sneering.h` (1)
- `LightCone.h` (6)

## `SomethingIrreplaceable.h` (1)
- `LightCone.h` (6)

## `SubscribeForMore.h` (1)
- `LightCone.h` (6)

## `SweatNowCryLess.cpp` (1)
- `SweatNowCryLess.h` (1)

## `SweatNowCryLess.h` (1)
- `LightCone.h` (6)

## `Swordplay.h` (1)
- `LightCone.h` (6)

## `Table.cpp` (1)
- `Table.h` (0)

## `Test.h` (1)
- `Enemy.h` (5)

## `TheBirthOfTheSelf.h` (1)
- `LightCone.h` (6)

## `TheDayTheCosmosFell.h` (1)
- `LightCone.h` (6)

## `TheFlowerRemembers.cpp` (1)
- `TheFlowerRemembers.h` (1)

## `TheFlowerRemembers.h` (1)
- `LightCone.h` (6)

## `TheForeverVictual.h` (1)
- `LightCone.h` (6)

## `TheGreatCosmicEnterprise.h` (1)
- `LightCone.h` (6)

## `TheMolesWelcomeYou.h` (1)
- `LightCone.h` (6)

## `TheSeriousnessOfBreakfast.h` (1)
- `LightCone.h` (6)

## `TheStorysNextPage.cpp` (1)
- `TheStorysNextPage.h` (1)

## `TheStorysNextPage.h` (1)
- `LightCone.h` (6)

## `ThisIsMe.h` (1)
- `LightCone.h` (6)

## `TingyunDamageCalc.cpp` (1)
- `TingyunDamageCalc.h` (2)

## `TingyunTables.cpp` (1)
- `TingyunTables.h` (1)

## `TingyunTables.h` (1)
- `CharacterTable.h` (2)

## `TodayIsAnotherPeacefulDay.h` (1)
- `LightCone.h` (6)

## `TodaysGoodLuck.cpp` (1)
- `TodaysGoodLuck.h` (1)

## `TodaysGoodLuck.h` (1)
- `LightCone.h` (6)

## `TomorrowTogether.cpp` (1)
- `TomorrowTogether.h` (1)

## `TomorrowTogether.h` (1)
- `LightCone.h` (6)

## `TrajectoryTable.cpp` (1)
- `TrajectoryTable.h` (1)

## `TrajectoryTable.h` (1)
- `vector` (対象外)

## `TrendOfTheUniversalMarket.h` (1)
- `LightCone.h` (6)

## `UnderTheBlueSky.h` (1)
- `LightCone.h` (6)

## `UntoTomorrowsMorrow.h` (1)
- `LightCone.h` (6)

## `VictoryInABlink.cpp` (1)
- `VictoryInABlink.h` (1)

## `VictoryInABlink.h` (1)
- `LightCone.h` (6)

## `Void.h` (1)
- `LightCone.h` (6)

## `WarmthShortensColdNights.h` (1)
- `LightCone.h` (6)

## `WeAreWildfire.h` (1)
- `LightCone.h` (6)

## `WeltDamageCalc.cpp` (1)
- `WeltDamageCalc.h` (2)

## `WeltTables.cpp` (1)
- `WeltTables.h` (1)

## `WeltTables.h` (1)
- `CharacterTable.h` (2)

## `WeWillMeetAgain.h` (1)
- `LightCone.h` (6)

## `WhatIsReal.h` (1)
- `LightCone.h` (6)

## `WoofWalkTime.h` (1)
- `LightCone.h` (6)

## `YanqingTables.cpp` (1)
- `YanqingTables.h` (1)

## `YanqingTables.h` (1)
- `CharacterTable.h` (2)

## `ActionPoints.cpp` (2)
- `algorithm` (対象外)
- `ActionPoints.h` (3)

## `BailuDamageCalc.h` (2)
- `DamageCalc.h` (5)
- `BailuTables.h` (1)

## `BladeDamageCalc.cpp` (2)
- `BladeDamageCalc.h` (2)
- `Blade.h` (6)

## `BladeDamageCalc.h` (2)
- `DamageCalc.h` (5)
- `BladeTables.h` (1)

## `BronyaDamageCalc.h` (2)
- `DamageCalc.h` (5)
- `BronyaTables.h` (1)

## `CharacterFactory.h` (2)
- `vector` (対象外)
- `string` (対象外)

## `CharacterJson.cpp` (2)
- `fstream` (対象外)
- `CharacterJson.h` (5)

## `CharacterTable.h` (2)
- `TrajectoryTable.h` (1)
- `Status.h` (2)

## `ClaraDamageCalc.h` (2)
- `DamageCalc.h` (5)
- `ClaraTables.h` (1)

## `DoTCalc.h` (2)
- `Status.h` (2)
- `DamageCalc.h` (5)

## `GepardDamageCalc.h` (2)
- `DamageCalc.h` (5)
- `GepardTables.h` (1)

## `HimekoDamageCalc.cpp` (2)
- `HimekoDamageCalc.h` (2)
- `Himeko.h` (6)

## `HimekoDamageCalc.h` (2)
- `DamageCalc.h` (5)
- `HimekoTables.h` (1)

## `KafkaDamageCalc.cpp` (2)
- `KafkaDamageCalc.h` (2)
- `Kafka.h` (6)

## `KafkaDamageCalc.h` (2)
- `DamageCalc.h` (5)
- `KafkaTables.h` (1)

## `LightConeJson.cpp` (2)
- `fstream` (対象外)
- `LightConeJson.h` (5)

## `RelicJson.cpp` (2)
- `fstream` (対象外)
- `RelicJson.h` (6)

## `SeeleDamageCalc.cpp` (2)
- `SeeleDamageCalc.h` (2)
- `Seele.h` (6)

## `SeeleDamageCalc.h` (2)
- `DamageCalc.h` (5)
- `SeeleTables.h` (1)

## `SilverWolfDamageCalc.h` (2)
- `DamageCalc.h` (5)
- `SilverWolfTables.h` (1)

## `SilverWolfEnhancedDamageCalc.h` (2)
- `DamageCalc.h` (5)
- `SilverWolf_EnhancedTables.h` (1)

## `Status.h` (2)
- `BuffId.h` (0)
- `Types.h` (3)

## `TingyunDamageCalc.h` (2)
- `DamageCalc.h` (5)
- `TingyunTables.h` (1)

## `WeltDamageCalc.h` (2)
- `DamageCalc.h` (5)
- `WeltTables.h` (1)

## `YanqingDamageCalc.cpp` (2)
- `YanqingDamageCalc.h` (2)
- `Yanqing.h` (6)

## `YanqingDamageCalc.h` (2)
- `DamageCalc.h` (5)
- `YanqingTables.h` (1)

## `ActionPoints.h` (3)
- `vector` (対象外)
- `Character.h` (4)
- `Enemy.h` (5)

## `ADreamScentedInWheat.cpp` (3)
- `ADreamScentedInWheat.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `AfterTheCharmonyFall.cpp` (3)
- `AfterTheCharmonyFall.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `Amber.cpp` (3)
- `Amber.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `ATrailOfBygoneBlood.cpp` (3)
- `ATrailOfBygoneBlood.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `BattleLog.cpp` (3)
- `BattleLog.h` (3)
- `Character.h` (4)
- `Enemy.h` (5)

## `BattleLog.h` (3)
- `string` (対象外)
- `sstream` (対象外)
- `vector` (対象外)

## `BattleSimulator.h` (3)
- `vector` (対象外)
- `Character.h` (4)
- `Enemy.h` (5)

## `BuffComment.cpp` (3)
- `sstream` (対象外)
- `BuffComment.h` (3)
- `BuffId.h` (0)

## `BuffComment.h` (3)
- `string` (対象外)
- `Status.h` (2)
- `BattleContext.h` (4)

## `CarveTheMoonWeaveTheClouds.cpp` (3)
- `CarveTheMoonWeaveTheClouds.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `Chorus.cpp` (3)
- `Chorus.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `CollapsingSky.cpp` (3)
- `CollapsingSky.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `ConcertForTwo.cpp` (3)
- `ConcertForTwo.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `Cornucopia.cpp` (3)
- `Cornucopia.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `DanceDanceDance.cpp` (3)
- `DanceDanceDance.h` (1)
- `BattleContext.h` (4)
- `ActionPoints.h` (3)

## `DartingArrow.cpp` (3)
- `DartingArrow.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `DataBank.cpp` (3)
- `DataBank.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `DayOneOfMyNewLife.cpp` (3)
- `DayOneOfMyNewLife.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `DestinysThreadsForewoven.cpp` (3)
- `DestinysThreadsForewoven.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `DoTCalc.cpp` (3)
- `DoTCalc.h` (2)
- `Table.h` (0)
- `Enemy.h` (5)

## `DreamvilleAdventure.cpp` (3)
- `DreamvilleAdventure.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `FineFruit.cpp` (3)
- `FineFruit.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `ForTomorrowsJourney.cpp` (3)
- `ForTomorrowsJourney.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `GeniusesRepose.cpp` (3)
- `GeniusesRepose.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `HeyOverHere.cpp` (3)
- `HeyOverHere.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `IndeliblePromise.cpp` (3)
- `IndeliblePromise.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `InPursuitOfTheWind.cpp` (3)
- `InPursuitOfTheWind.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `ItsShowtime.cpp` (3)
- `ItsShowtime.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `JourneyForeverPeaceful.cpp` (3)
- `JourneyForeverPeaceful.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `JsonLoader.cpp` (3)
- `JsonLoader.h` (6)
- `fstream` (対象外)
- `cstdio` (対象外)

## `LandausChoice.cpp` (3)
- `LandausChoice.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `LingeringTear.cpp` (3)
- `LingeringTear.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `MakeTheWorldClamor.cpp` (3)
- `MakeTheWorldClamor.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `Mediation.cpp` (3)
- `Mediation.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `MemoriesOfThePast.cpp` (3)
- `MemoriesOfThePast.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `MeshingCogs.cpp` (3)
- `MeshingCogs.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `Multiplication.cpp` (3)
- `Multiplication.h` (1)
- `ActionPoints.h` (3)
- `BattleContext.h` (4)

## `MutualDemise.cpp` (3)
- `MutualDemise.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `NinjaRecordSoundHunt.cpp` (3)
- `NinjaRecordSoundHunt.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `OnlySilenceRemains.cpp` (3)
- `OnlySilenceRemains.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `Passkey.cpp` (3)
- `Passkey.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `PerfectTiming.cpp` (3)
- `PerfectTiming.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `PlanetaryRendezvous.cpp` (3)
- `PlanetaryRendezvous.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `PoisedToBloom.cpp` (3)
- `PoisedToBloom.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `PostOpConversation.cpp` (3)
- `PostOpConversation.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `QuidProQuo.cpp` (3)
- `QuidProQuo.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `RaceToTheHorizon.cpp` (3)
- `RaceToTheHorizon.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `RelicSet.h` (3)
- `cstring` (対象外)
- `Relic.h` (4)
- `Character.h` (4)

## `RiverFlowsInSpring.cpp` (3)
- `RiverFlowsInSpring.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `Sagacity.cpp` (3)
- `Sagacity.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `SeeYouAtTheEnd.cpp` (3)
- `SeeYouAtTheEnd.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `ShadowedByNight.cpp` (3)
- `ShadowedByNight.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `SharedFeeling.cpp` (3)
- `SharedFeeling.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `ShatteredHome.cpp` (3)
- `ShatteredHome.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `Sneering.cpp` (3)
- `Sneering.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `Status.cpp` (3)
- `cstdio` (対象外)
- `cstdlib` (対象外)
- `Status.h` (2)

## `SubscribeForMore.cpp` (3)
- `SubscribeForMore.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `TheForeverVictual.cpp` (3)
- `TheForeverVictual.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `TheMolesWelcomeYou.cpp` (3)
- `TheMolesWelcomeYou.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `TheSeriousnessOfBreakfast.cpp` (3)
- `TheSeriousnessOfBreakfast.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `ThisIsMe.cpp` (3)
- `ThisIsMe.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `TodayIsAnotherPeacefulDay.cpp` (3)
- `TodayIsAnotherPeacefulDay.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `Types.h` (3)
- `stdint.h` (対象外)
- `stdbool.h` (対象外)
- `random` (対象外)

## `ui.h` (3)
- `vector` (対象外)
- `memory` (対象外)
- `string` (対象外)

## `UnderTheBlueSky.cpp` (3)
- `UnderTheBlueSky.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `UntoTomorrowsMorrow.cpp` (3)
- `UntoTomorrowsMorrow.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `Void.cpp` (3)
- `Void.h` (1)
- `BattleContext.h` (4) — 重複分1件を削除（この1件は保持）
- `Character.h` (4)

## `WeAreWildfire.cpp` (3)
- `WeAreWildfire.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)

## `Adversarial.cpp` (4)
- `Adversarial.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)
- `cstdio` (対象外)

## `ASecretVow.cpp` (4)
- `ASecretVow.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)

## `BattleContext.h` (4)
- `vector` (対象外)
- `Types.h` (3)
- `Character.h` (4)
- `Enemy.h` (5)

## `BeforeTheTutorialMissionStarts.cpp` (4)
- `BeforeTheTutorialMissionStarts.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)

## `BoundlessChoreo.cpp` (4)
- `BoundlessChoreo.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)

## `Character.h` (4)
- `string` (対象外)
- `vector` (対象外)
- `LightCone.h` (6)
- `Math.h` (0)

## `Defense.cpp` (4)
- `Defense.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `BattleLog.h` (3)

## `DreamsMontage.cpp` (4)
- `DreamsMontage.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)

## `EyesOfThePrey.cpp` (4)
- `EyesOfThePrey.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)

## `Fermata.cpp` (4)
- `Fermata.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)

## `FinalVictor.cpp` (4)
- `FinalVictor.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)

## `FlamesAfar.cpp` (4)
- `FlamesAfar.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)

## `GoodNightAndSleepWell.cpp` (4)
- `GoodNightAndSleepWell.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)

## `LightCone.cpp` (4)
- `LightCone.h` (6)
- `Character.h` (4)
- `Enemy.h` (5)
- `BattleContext.h` (4)

## `Loop.cpp` (4)
- `Loop.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Enemy.h` (5)
- `Character.h` (4)

## `NowhereToRun.cpp` (4)
- `NowhereToRun.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `BattleLog.h` (3)

## `PastAndFuture.cpp` (4)
- `PastAndFuture.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)
- `ActionPoints.h` (3)

## `Pioneering.cpp` (4)
- `Pioneering.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `BattleLog.h` (3)
- `Character.h` (4)

## `Relic.h` (4)
- `string` (対象外)
- `Types.h` (3)
- `Element.h` (0)
- `Status.h` (2)

## `RelicSet.cpp` (4)
- `cstdio` (対象外)
- `cstring` (対象外)
- `RelicSet.h` (3)
- `RelicJson.h` (6)

## `ReturnToDarkness.cpp` (4)
- `ReturnToDarkness.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)

## `Swordplay.cpp` (4)
- `Swordplay.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)

## `TheBirthOfTheSelf.cpp` (4)
- `TheBirthOfTheSelf.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)

## `TheDayTheCosmosFell.cpp` (4)
- `TheDayTheCosmosFell.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)

## `TheGreatCosmicEnterprise.cpp` (4)
- `TheGreatCosmicEnterprise.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)

## `WarmthShortensColdNights.cpp` (4)
- `WarmthShortensColdNights.h` (1)
- `Character.h` (4)
- `BattleContext.h` (4)
- `BattleLog.h` (3)

## `WhatIsReal.cpp` (4)
- `WhatIsReal.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `BattleLog.h` (3)

## `WoofWalkTime.cpp` (4)
- `WoofWalkTime.h` (1)
- `BattleContext.h` (4) — 重複分2件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)

## `Arrows.cpp` (5)
- `cstdio` (対象外)
- `Arrows.h` (1)
- `Character.h` (4)
- `JsonLoader.h` (6)
- `BattleContext.h` (4)

## `BattleContext.cpp` (5)
- `BattleContext.h` (4)
- `BattleSimulator.h` (3)
- `ActionPoints.h` (3)
- `JsonLoader.h` (6)
- `Blade.h` (6)

## `BattleSimulator.cpp` (5)
- `BattleSimulator.h` (3)
- `BattleContext.h` (4)
- `ActionPoints.h` (3)
- `JsonLoader.h` (6)
- `Blade.h` (6)

## `CharacterJson.h` (5)
- `string` (対象外)
- `vector` (対象外)
- `unordered_map` (対象外)
- `JsonLoader.h` (6)
- `Status.h` (2)

## `DamageCalc.h` (5)
- `vector` (対象外)
- `string` (対象外)
- `functional` (対象外)
- `variant` (対象外)
- `Status.h` (2)

## `Enemy.h` (5)
- `string` (対象外)
- `vector` (対象外)
- `Element.h` (0)
- `DoTCalc.h` (2)
- `Math.h` (0)

## `HolidayThermaeEscapade.cpp` (5)
- `HolidayThermaeEscapade.h` (1)
- `BattleContext.h` (4) — 重複分3件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)
- `DamageCalc.h` (5)

## `InTheNight.cpp` (5)
- `cstdio` (対象外)
- `InTheNight.h` (1)
- `Character.h` (4)
- `JsonLoader.h` (6)
- `BattleContext.h` (4)

## `LightConeJson.h` (5)
- `string` (対象外)
- `vector` (対象外)
- `unordered_map` (対象外)
- `JsonLoader.h` (6)
- `LightCone.h` (6)

## `ResolutionShinesAsPearlsOfSweat.cpp` (5)
- `ResolutionShinesAsPearlsOfSweat.h` (1)
- `BattleContext.h` (4) — 重複分3件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)
- `DamageCalc.h` (5)

## `SomethingIrreplaceable.cpp` (5)
- `SomethingIrreplaceable.h` (1)
- `Character.h` (4)
- `Enemy.h` (5)
- `BattleContext.h` (4)
- `cstdio` (対象外)

## `TrendOfTheUniversalMarket.cpp` (5)
- `TrendOfTheUniversalMarket.h` (1)
- `BattleContext.h` (4) — 重複分3件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)
- `DamageCalc.h` (5)

## `Bailu.h` (6)
- `vector` (対象外)
- `string` (対象外)
- `Character.h` (4)
- `Enemy.h` (5)
- `BailuTables.h` (1)
- `BailuDamageCalc.h` (2)

## `Blade.h` (6)
- `vector` (対象外)
- `string` (対象外)
- `Character.h` (4)
- `Enemy.h` (5)
- `BladeTables.h` (1)
- `BladeDamageCalc.h` (2)

## `Bronya.h` (6)
- `vector` (対象外)
- `string` (対象外)
- `Character.h` (4)
- `Enemy.h` (5)
- `BronyaTables.h` (1)
- `BronyaDamageCalc.h` (2)

## `Clara.h` (6)
- `vector` (対象外)
- `string` (対象外)
- `Character.h` (4)
- `Enemy.h` (5)
- `ClaraTables.h` (1)
- `ClaraDamageCalc.h` (2)

## `Gepard.h` (6)
- `vector` (対象外)
- `string` (対象外)
- `Character.h` (4)
- `Enemy.h` (5)
- `GepardTables.h` (1)
- `GepardDamageCalc.h` (2)

## `HiddenShadow.cpp` (6)
- `HiddenShadow.h` (1)
- `BattleContext.h` (4) — 重複分4件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)
- `DamageCalc.h` (5)
- `BattleLog.h` (3)

## `Himeko.h` (6)
- `vector` (対象外)
- `string` (対象外)
- `Character.h` (4)
- `Enemy.h` (5)
- `HimekoTables.h` (1)
- `HimekoDamageCalc.h` (2)

## `JsonLoader.h` (6)
- `string` (対象外)
- `vector` (対象外)
- `unordered_map` (対象外)
- `json.hpp` (197)
- `Types.h` (3)
- `Element.h` (0)

## `Kafka.h` (6)
- `vector` (対象外)
- `string` (対象外)
- `Character.h` (4)
- `Enemy.h` (5)
- `KafkaTables.h` (1)
- `KafkaDamageCalc.h` (2)

## `LightCone.h` (6)
- `string` (対象外)
- `vector` (対象外)
- `Types.h` (3)
- `Element.h` (0)
- `Status.h` (2)
- `Math.h` (0)

## `NightOnTheMilkyWay.cpp` (6)
- `cstdio` (対象外)
- `NightOnTheMilkyWay.h` (1)
- `Character.h` (4)
- `Enemy.h` (5)
- `DoTCalc.h` (2)
- `BattleContext.h` (4)

## `RelicJson.h` (6)
- `string` (対象外)
- `vector` (対象外)
- `unordered_map` (対象外)
- `JsonLoader.h` (6)
- `Relic.h` (4)
- `RelicSet.h` (3)

## `Seele.h` (6)
- `vector` (対象外)
- `string` (対象外)
- `Character.h` (4)
- `Enemy.h` (5)
- `SeeleTables.h` (1)
- `SeeleDamageCalc.h` (2)

## `SilverWolf.h` (6)
- `vector` (対象外)
- `string` (対象外)
- `Character.h` (4)
- `Enemy.h` (5)
- `SilverWolfTables.h` (1)
- `SilverWolfDamageCalc.h` (2)

## `SilverWolf_Enhanced.h` (6)
- `vector` (対象外)
- `string` (対象外)
- `Character.h` (4)
- `Enemy.h` (5)
- `SilverWolf_EnhancedTables.h` (1)
- `SilverWolfEnhancedDamageCalc.h` (2)

## `Tingyun.h` (6)
- `vector` (対象外)
- `string` (対象外)
- `Character.h` (4)
- `Enemy.h` (5)
- `TingyunTables.h` (1)
- `TingyunDamageCalc.h` (2)

## `Welt.h` (6)
- `vector` (対象外)
- `string` (対象外)
- `Character.h` (4)
- `Enemy.h` (5)
- `WeltTables.h` (1)
- `WeltDamageCalc.h` (2)

## `WeWillMeetAgain.cpp` (6)
- `WeWillMeetAgain.h` (1)
- `BattleContext.h` (4) — 重複分4件を削除（この1件は保持）
- `Character.h` (4)
- `Enemy.h` (5)
- `DamageCalc.h` (5)
- `BattleLog.h` (3)

## `Yanqing.h` (6)
- `vector` (対象外)
- `string` (対象外)
- `Character.h` (4)
- `Enemy.h` (5)
- `YanqingTables.h` (1)
- `YanqingDamageCalc.h` (2)

## `FuriaeArcher.cpp` (7)
- `FuriaeArcher.h` (1)
- `EnemyIdGenerator.h` (1)
- `Character.h` (4)
- `BattleLog.h` (3)
- `DamageCalc.h` (5)
- `CharacterJson.h` (5)
- `BattleContext.h` (4)

## `SilvermaneCannoneer.cpp` (7)
- `SilvermaneCannoneer.h` (1)
- `EnemyIdGenerator.h` (1)
- `Character.h` (4)
- `BattleLog.h` (3)
- `DamageCalc.h` (5)
- `CharacterJson.h` (5)
- `BattleContext.h` (4)

## `SilvermaneGunner.cpp` (7)
- `SilvermaneGunner.h` (1)
- `EnemyIdGenerator.h` (1)
- `Character.h` (4)
- `BattleLog.h` (3)
- `DamageCalc.h` (5)
- `CharacterJson.h` (5)
- `BattleContext.h` (4)

## `SilvermaneSoldier.cpp` (7)
- `SilvermaneSoldier.h` (1)
- `EnemyIdGenerator.h` (1)
- `Character.h` (4)
- `BattleLog.h` (3)
- `DamageCalc.h` (5)
- `CharacterJson.h` (5)
- `BattleContext.h` (4)

## `Test.cpp` (7)
- `Test.h` (1)
- `Character.h` (4)
- `BattleLog.h` (3)
- `DamageCalc.h` (5)
- `CharacterJson.h` (5)
- `BattleContext.h` (4)
- `EnemyIdGenerator.h` (1)

## `AutomatonBeetle.cpp` (8)
- `random` (対象外)
- `AutomatonBeetle.h` (1)
- `EnemyIdGenerator.h` (1)
- `Character.h` (4)
- `BattleLog.h` (3)
- `DamageCalc.h` (5)
- `CharacterJson.h` (5)
- `BattleContext.h` (4)

## `AutomatonHound.cpp` (8)
- `AutomatonHound.h` (1)
- `EnemyIdGenerator.h` (1)
- `Character.h` (4)
- `BattleLog.h` (3)
- `BattleSimulator.h` (3)
- `DamageCalc.h` (5)
- `CharacterJson.h` (5)
- `BattleContext.h` (4)

## `AutomatonSpider.cpp` (8)
- `AutomatonSpider.h` (1)
- `EnemyIdGenerator.h` (1)
- `Character.h` (4)
- `BattleLog.h` (3)
- `BattleSimulator.h` (3)
- `DamageCalc.h` (5)
- `CharacterJson.h` (5)
- `BattleContext.h` (4)

## `Bailu.cpp` (9)
- `cstdio` (対象外)
- `ctime` (対象外)
- `Bailu.h` (6)
- `BattleLog.h` (3)
- `DoTCalc.h` (2)
- `DamageCalc.h` (5)
- `BattleSimulator.h` (3)
- `JsonLoader.h` (6)
- `BattleContext.h` (4)

## `Blade.cpp` (9)
- `cstdio` (対象外)
- `ctime` (対象外)
- `Blade.h` (6)
- `BattleLog.h` (3)
- `DoTCalc.h` (2)
- `DamageCalc.h` (5)
- `BattleSimulator.h` (3)
- `JsonLoader.h` (6)
- `BattleContext.h` (4)

## `Gepard.cpp` (9)
- `cstdio` (対象外)
- `ctime` (対象外)
- `Gepard.h` (6)
- `BattleLog.h` (3)
- `DoTCalc.h` (2)
- `DamageCalc.h` (5)
- `BattleSimulator.h` (3)
- `JsonLoader.h` (6)
- `BattleContext.h` (4)

## `Kafka.cpp` (9)
- `cstdio` (対象外)
- `ctime` (対象外)
- `Kafka.h` (6)
- `BattleLog.h` (3)
- `DoTCalc.h` (2)
- `DamageCalc.h` (5)
- `BattleSimulator.h` (3)
- `JsonLoader.h` (6)
- `BattleContext.h` (4)

## `Seele.cpp` (9)
- `cstdio` (対象外)
- `ctime` (対象外)
- `Seele.h` (6)
- `BattleLog.h` (3)
- `DoTCalc.h` (2)
- `DamageCalc.h` (5)
- `BattleSimulator.h` (3)
- `JsonLoader.h` (6)
- `BattleContext.h` (4)

## `SilverWolf.cpp` (9)
- `cstdio` (対象外)
- `ctime` (対象外)
- `SilverWolf.h` (6)
- `BattleLog.h` (3)
- `DoTCalc.h` (2)
- `DamageCalc.h` (5)
- `BattleSimulator.h` (3)
- `JsonLoader.h` (6)
- `BattleContext.h` (4)

## `SilverWolf_Enhance.cpp` (9)
- `cstdio` (対象外)
- `ctime` (対象外)
- `SilverWolf_Enhanced.h` (6)
- `BattleLog.h` (3)
- `DoTCalc.h` (2)
- `DamageCalc.h` (5)
- `BattleSimulator.h` (3)
- `JsonLoader.h` (6)
- `BattleContext.h` (4)

## `Tingyun.cpp` (9)
- `cstdio` (対象外)
- `ctime` (対象外)
- `Tingyun.h` (6)
- `BattleLog.h` (3)
- `DoTCalc.h` (2)
- `DamageCalc.h` (5)
- `BattleSimulator.h` (3)
- `JsonLoader.h` (6)
- `BattleContext.h` (4)

## `Yanqing.cpp` (9)
- `cstdio` (対象外)
- `ctime` (対象外)
- `Yanqing.h` (6)
- `BattleLog.h` (3)
- `DoTCalc.h` (2)
- `DamageCalc.h` (5)
- `BattleSimulator.h` (3)
- `JsonLoader.h` (6)
- `BattleContext.h` (4)

## `Clara.cpp` (10)
- `cstdio` (対象外)
- `ctime` (対象外)
- `random` (対象外)
- `Clara.h` (6)
- `BattleLog.h` (3)
- `DoTCalc.h` (2)
- `DamageCalc.h` (5)
- `BattleSimulator.h` (3)
- `JsonLoader.h` (6)
- `BattleContext.h` (4)

## `Himeko.cpp` (10)
- `cstdio` (対象外)
- `ctime` (対象外)
- `random` (対象外)
- `Himeko.h` (6)
- `BattleLog.h` (3)
- `DoTCalc.h` (2)
- `DamageCalc.h` (5)
- `BattleSimulator.h` (3)
- `JsonLoader.h` (6)
- `BattleContext.h` (4)

## `Welt.cpp` (10)
- `cstdio` (対象外)
- `ctime` (対象外)
- `Welt.h` (6)
- `BattleLog.h` (3)
- `DoTCalc.h` (2)
- `ActionPoints.h` (3)
- `DamageCalc.h` (5)
- `BattleSimulator.h` (3)
- `JsonLoader.h` (6)
- `BattleContext.h` (4)

## `Bronya.cpp` (11)
- `cstdio` (対象外)
- `ctime` (対象外)
- `random` (対象外)
- `Bronya.h` (6)
- `BattleLog.h` (3)
- `DoTCalc.h` (2)
- `DamageCalc.h` (5)
- `BattleSimulator.h` (3)
- `ActionPoints.h` (3)
- `JsonLoader.h` (6)
- `BattleContext.h` (4)

## `Character.cpp` (11)
- `cstdio` (対象外)
- `algorithm` (対象外)
- `Character.h` (4)
- `Welt.h` (6)
- `Tingyun.h` (6)
- `Bailu.h` (6)
- `BattleLog.h` (3)
- `DoTCalc.h` (2)
- `JsonLoader.h` (6)
- `BattleContext.h` (4)
- `ActionPoints.h` (3)

## `Enemy.cpp` (11)
- `cstdio` (対象外)
- `stdexcept` (対象外)
- `vector` (対象外)
- `Enemy.h` (5)
- `Welt.h` (6)
- `Tingyun.h` (6)
- `Gepard.h` (6)
- `JsonLoader.h` (6)
- `BattleLog.h` (3)
- `BattleContext.h` (4)
- `ActionPoints.h` (3)

## `web_api.cpp` (11)
- `emscripten.h` (対象外)
- `string` (対象外)
- `vector` (対象外)
- `sstream` (対象外)
- `BuffComment.h` (3)
- `BattleLog.h` (3)
- `CharacterFactory.h` (2)
- `Blade.h` (6)
- `BattleSimulator.h` (3)
- `ActionPoints.h` (3)
- `BattleContext.h` (4)

## `DamageCalc.cpp` (13)
- `cstdio` (対象外)
- `stdlib.h` (対象外)
- `random` (対象外)
- `algorithm` (対象外)
- `memory` (対象外)
- `DamageCalc.h` (5)
- `Types.h` (3)
- `Character.h` (4)
- `Bailu.h` (6)
- `Himeko.h` (6)
- `Bronya.h` (6)
- `BattleContext.h` (4)
- `ThisIsMe.h` (1)

## `CharacterFactory.cpp` (94)
- `cstdio` (対象外)
- `CharacterFactory.h` (2)
- `Himeko.h` (6)
- `Seele.h` (6)
- `Clara.h` (6)
- `Bronya.h` (6)
- `Welt.h` (6)
- `Bailu.h` (6)
- `Tingyun.h` (6)
- `Gepard.h` (6)
- `AutomatonBeetle.h` (1)
- `AutomatonHound.h` (1)
- `AutomatonSpider.h` (1)
- `SilvermaneCannoneer.h` (1)
- `SilvermaneGunner.h` (1)
- `SilvermaneSoldier.h` (1)
- `Test.h` (1)
- `JsonLoader.h` (6)
- `CharacterJson.h` (5)
- `LightConeJson.h` (5)
- `RelicJson.h` (6)
- `RelicSet.h` (3)
- `InTheNight.h` (1)
- `Adversarial.h` (1)
- `DartingArrow.h` (1)
- `Swordplay.h` (1)
- `SubscribeForMore.h` (1)
- `RiverFlowsInSpring.h` (1)
- `ShadowedByNight.h` (1)
- `OnlySilenceRemains.h` (1)
- `ReturnToDarkness.h` (1)
- `FinalVictor.h` (1)
- `SeeYouAtTheEnd.h` (1)
- `RaceToTheHorizon.h` (1)
- `NightOnTheMilkyWay.h` (1)
- `DataBank.h` (1)
- `ADreamScentedInWheat.h` (1)
- `TheBirthOfTheSelf.h` (1)
- `MakeTheWorldClamor.h` (1)
- `GeniusesRepose.h` (1)
- `TheSeriousnessOfBreakfast.h` (1)
- `TodayIsAnotherPeacefulDay.h` (1)
- `TheDayTheCosmosFell.h` (1)
- `AfterTheCharmonyFall.h` (1)
- `TheGreatCosmicEnterprise.h` (1)
- `SomethingIrreplaceable.h` (1)
- `CollapsingSky.h` (1)
- `UnderTheBlueSky.h` (1)
- `NowhereToRun.h` (1)
- `IndeliblePromise.h` (1)
- `ASecretVow.h` (1)
- `WoofWalkTime.h` (1)
- `ATrailOfBygoneBlood.h` (1)
- `TheMolesWelcomeYou.h` (1)
- `FlamesAfar.h` (1)
- `NinjaRecordSoundHunt.h` (1)
- `Cornucopia.h` (1)
- `PostOpConversation.h` (1)
- `SharedFeeling.h` (1)
- `PerfectTiming.h` (1)
- `QuidProQuo.h` (1)
- `WhatIsReal.h` (1)
- `DreamsMontage.h` (1)
- `HeyOverHere.h` (1)
- `WarmthShortensColdNights.h` (1)
- `BeforeTheTutorialMissionStarts.h` (1)
- `BoundlessChoreo.h` (1)
- `EyesOfThePrey.h` (1)
- `Fermata.h` (1)
- `GoodNightAndSleepWell.h` (1)
- `HolidayThermaeEscapade.h` (1)
- `ItsShowtime.h` (1)
- `ResolutionShinesAsPearlsOfSweat.h` (1)
- `WeWillMeetAgain.h` (1)
- `Amber.h` (1)
- `ConcertForTwo.h` (1)
- `DayOneOfMyNewLife.h` (1)
- `DestinysThreadsForewoven.h` (1)
- `JourneyForeverPeaceful.h` (1)
- `LandausChoice.h` (1)
- `ThisIsMe.h` (1)
- `TrendOfTheUniversalMarket.h` (1)
- `WeAreWildfire.h` (1)
- `Chorus.h` (1)
- `MemoriesOfThePast.h` (1)
- `PlanetaryRendezvous.h` (1)
- `DanceDanceDance.h` (1)
- `PastAndFuture.h` (1)
- `DreamvilleAdventure.h` (1)
- `PoisedToBloom.h` (1)
- `ForTomorrowsJourney.h` (1)
- `TheForeverVictual.h` (1)
- `CarveTheMoonWeaveTheClouds.h` (1)
- `InPursuitOfTheWind.h` (1)
