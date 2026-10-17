# build_fast.ps1

$sources = @(
    "battle\ActionPoints.cpp",
    "battle\BattleContext.cpp",
    "battle\BattleLog.cpp",
    "battle\BattleSimulator.cpp",
    "battle\damage\DamageCalc.cpp",
    "battle\damage\damageCalcs\charactersCalc\abundance\Bailu\BailuDamageCalc.cpp",
    "battle\damage\damageCalcs\charactersCalc\abundance\Luocha\LuochaDamageCalc.cpp",
    "battle\damage\damageCalcs\charactersCalc\destruction\Blade\BladeDamageCalc.cpp",
    "battle\damage\damageCalcs\charactersCalc\destruction\Clara\ClaraDamageCalc.cpp",
    "battle\damage\damageCalcs\charactersCalc\destruction\Jingliu\JingliuDamageCalc.cpp",
    "battle\damage\damageCalcs\charactersCalc\erudition\Himeko\HimekoDamageCalc.cpp",
    "battle\damage\damageCalcs\charactersCalc\harmony\Bronya\BronyaDamageCalc.cpp",
    "battle\damage\damageCalcs\charactersCalc\harmony\Tingyun\TingyunDamageCalc.cpp",
    "battle\damage\damageCalcs\charactersCalc\hunt\Seele\SeeleDamageCalc.cpp",
    "battle\damage\damageCalcs\charactersCalc\hunt\Yanqing\YanqingDamageCalc.cpp",
    "battle\damage\damageCalcs\charactersCalc\nihility\Kafka\KafkaDamageCalc.cpp",
    "battle\damage\damageCalcs\charactersCalc\nihility\SilverWolf\SilverWolfDamageCalc.cpp",
    "battle\damage\damageCalcs\charactersCalc\nihility\SilverWolf_Enhanced\SilverWolfEnhancedDamageCalc.cpp",
    "battle\damage\damageCalcs\charactersCalc\nihility\Welt\WeltDamageCalc.cpp",
    "battle\damage\damageCalcs\charactersCalc\preservation\Gepard\GepardDamageCalc.cpp",
    "battle\damage\damageCalcs\DotCalc\DoTCalc.cpp",
    "battle\damage\damageCalcs\enemiesCalc\Normal\AutomatonBeetle\AutomatonBeetleDamageCalc.cpp",
    "battle\damage\damageCalcs\enemiesCalc\Normal\AutomatonHound\AutomatonHoundDamageCalc.cpp",
    "battle\damage\damageCalcs\enemiesCalc\Normal\AutomatonSpider\AutomatonSpiderDamageCalc.cpp",
    "battle\damage\damageCalcs\enemiesCalc\Normal\FuriaeArcher\FuriaeArcherDamageCalc.cpp",
    "battle\damage\damageCalcs\enemiesCalc\Normal\SilvermaneCannoneer\SilvermaneCannoneerDamageCalc.cpp",
    "battle\damage\damageCalcs\enemiesCalc\Normal\SilvermaneGunner\SilvermaneGunnerDamageCalc.cpp",
    "battle\damage\damageCalcs\enemiesCalc\Normal\SilvermaneSoldier\SilvermaneSoldierDamageCalc.cpp",
    "battle\damage\damageCalcs\enemiesCalc\Normal\Test\TestDamageCalc.cpp",
    "battle\damage\damageCalcs\lightconesCalc\HiddenShadow\HiddenShadowCalc.cpp",
    "battle\damage\damageCalcs\lightconesCalc\WeWillMeetAgain\WeWillMeetAgainCalc.cpp",
    "character\Character.cpp",
    "character\CharacterFactory.cpp",
    "character\characters\abundance\Bailu\Bailu.cpp",
    "character\characters\destruction\Blade\Blade.cpp",
    "character\characters\destruction\Clara\Clara.cpp",
    "character\characters\erudition\Himeko\Himeko.cpp",
    "character\characters\harmony\Bronya\Bronya.cpp",
    "character\characters\harmony\Tingyun\Tingyun.cpp",
    "character\characters\hunt\Seele\Seele.cpp",
    "character\characters\hunt\Yanqing\Yanqing.cpp",
    "character\characters\Jingliu\Jingliu.cpp",
    "character\characters\Luocha\Luocha.cpp",
    "character\characters\nihility\Kafka\Kafka.cpp",
    "character\characters\nihility\SilverWolf\SilverWolf.cpp",
    "character\characters\nihility\SilverWolf_Enhanced\SilverWolf_Enhance.cpp",
    "character\characters\nihility\Welt\Welt.cpp",
    "character\characters\preservation\Gepard\Gepard.cpp",
    "character\Status.cpp",
    "common\buff\BuffComment.cpp",
    "common\EnemyIdgenerator.cpp",
    "common\parameters\characterParameters\abundance\BailuTables\BailuTables.cpp",
    "common\parameters\characterParameters\abundance\LuochaTables\LuochaTables.cpp",
    "common\parameters\characterParameters\destruction\BladeTables\BladeTables.cpp",
    "common\parameters\characterParameters\destruction\ClaraTables\ClaraTables.cpp",
    "common\parameters\characterParameters\destruction\JingliuTables\JingliuTables.cpp",
    "common\parameters\characterParameters\erudition\HimekoTables\HimekoTables.cpp",
    "common\parameters\characterParameters\harmony\BronyaTables\BronyaTables.cpp",
    "common\parameters\characterParameters\harmony\TingyunTables\TingyunTables.cpp",
    "common\parameters\characterParameters\hunt\SeeleTables\SeeleTables.cpp",
    "common\parameters\characterParameters\hunt\YanqingTables\YanqingTables.cpp",
    "common\parameters\characterParameters\nihility\KafkaTables\KafkaTables.cpp",
    "common\parameters\characterParameters\nihility\SilverWolfTables\SilverWolfTables.cpp",
    "common\parameters\characterParameters\nihility\SilverWolf_EnhancedTables\SilverWolf_EnhancedTables.cpp",
    "common\parameters\characterParameters\nihility\WeltTables\WeltTables.cpp",
    "common\parameters\characterParameters\preservation\GepardTables\GepardTables.cpp",
    "common\parameters\characterParameters\TrajectoryTable.cpp",
    "enemy\enemies\FuriaeArcher\FuriaeArcher.cpp",
    "enemy\enemies\Jarilo-VI\AutomatonBeetle\AutomatonBeetle.cpp",
    "enemy\enemies\Jarilo-VI\AutomatonHound\AutomatonHound.cpp",
    "enemy\enemies\Jarilo-VI\AutomatonSpider\AutomatonSpider.cpp",
    "enemy\enemies\Jarilo-VI\SilvermaneCannoneer\SilvermaneCannoneer.cpp",
    "enemy\enemies\Jarilo-VI\SilvermaneGunner\SilvermaneGunner.cpp",
    "enemy\enemies\Jarilo-VI\SilvermaneSoldier\SilvermaneSoldier.cpp",
    "enemy\enemies\Test\Test.cpp",
    "enemy\Enemy.cpp",
    "lightcone\Lightcone.cpp",
    "lightcone\lightcones\abundance\Cornucopia.cpp",
    "lightcone\lightcones\abundance\DreamsMontage.cpp",
    "lightcone\lightcones\abundance\FineFruit.cpp",
    "lightcone\lightcones\abundance\HeyOverHere.cpp",
    "lightcone\lightcones\abundance\Multiplication.cpp",
    "lightcone\lightcones\abundance\PerfectTiming.cpp",
    "lightcone\lightcones\abundance\PostOpConversation.cpp",
    "lightcone\lightcones\abundance\QuidProQuo.cpp",
    "lightcone\lightcones\abundance\SharedFeeling.cpp",
    "lightcone\lightcones\abundance\UntoTomorrowsMorrow.cpp",
    "lightcone\lightcones\abundance\WarmthShortensColdNights.cpp",
    "lightcone\lightcones\abundance\WhatIsReal.cpp",
    "lightcone\lightcones\destruction\ASecretVow.cpp",
    "lightcone\lightcones\destruction\ATrailOfBygoneBlood.cpp",
    "lightcone\lightcones\destruction\CollapsingSky.cpp",
    "lightcone\lightcones\destruction\FlamesAfar.cpp",
    "lightcone\lightcones\destruction\IndeliblePromise.cpp",
    "lightcone\lightcones\destruction\MutualDemise.cpp",
    "lightcone\lightcones\destruction\NinjaRecordSoundHunt.cpp",
    "lightcone\lightcones\destruction\NowhereToRun.cpp",
    "lightcone\lightcones\destruction\ShatteredHome.cpp",
    "lightcone\lightcones\destruction\SomethingIrreplaceable.cpp",
    "lightcone\lightcones\destruction\TheMolesWelcomeYou.cpp",
    "lightcone\lightcones\destruction\UnderTheBlueSky.cpp",
    "lightcone\lightcones\destruction\WoofWalkTime.cpp",
    "lightcone\lightcones\erudition\ADreamScentedInWheat.cpp",
    "lightcone\lightcones\erudition\AfterTheCharmonyFall.cpp",
    "lightcone\lightcones\erudition\DataBank.cpp",
    "lightcone\lightcones\erudition\GeniusesRepose.cpp",
    "lightcone\lightcones\erudition\MakeTheWorldClamor.cpp",
    "lightcone\lightcones\erudition\NightOnTheMilkyWay.cpp",
    "lightcone\lightcones\erudition\Passkey.cpp",
    "lightcone\lightcones\erudition\Sagacity.cpp",
    "lightcone\lightcones\erudition\TheBirthOfTheSelf.cpp",
    "lightcone\lightcones\erudition\TheDayTheCosmosFell.cpp",
    "lightcone\lightcones\erudition\TheGreatCosmicEnterprise.cpp",
    "lightcone\lightcones\erudition\TheSeriousnessOfBreakfast.cpp",
    "lightcone\lightcones\erudition\TodayIsAnotherPeacefulDay.cpp",
    "lightcone\lightcones\harmony\CarveTheMoonWeaveTheClouds.cpp",
    "lightcone\lightcones\harmony\Chorus.cpp",
    "lightcone\lightcones\harmony\DanceDanceDance.cpp",
    "lightcone\lightcones\harmony\DreamvilleAdventure.cpp",
    "lightcone\lightcones\harmony\ForTomorrowsJourney.cpp",
    "lightcone\lightcones\harmony\InPursuitOfTheWind.cpp",
    "lightcone\lightcones\harmony\Mediation.cpp",
    "lightcone\lightcones\harmony\MemoriesOfThePast.cpp",
    "lightcone\lightcones\harmony\MeshingCogs.cpp",
    "lightcone\lightcones\harmony\PastAndFuture.cpp",
    "lightcone\lightcones\harmony\PlanetaryRendezvous.cpp",
    "lightcone\lightcones\harmony\PoisedToBloom.cpp",
    "lightcone\lightcones\harmony\TheForeverVictual.cpp",
    "lightcone\lightcones\hunt\Adversarial.cpp",
    "lightcone\lightcones\hunt\Arrows.cpp",
    "lightcone\lightcones\hunt\DartingArrow.cpp",
    "lightcone\lightcones\hunt\FinalVictor.cpp",
    "lightcone\lightcones\hunt\InTheNight.cpp",
    "lightcone\lightcones\hunt\OnlySilenceRemains.cpp",
    "lightcone\lightcones\hunt\RaceToTheHorizon.cpp",
    "lightcone\lightcones\hunt\ReturnToDarkness.cpp",
    "lightcone\lightcones\hunt\RiverFlowsInSpring.cpp",
    "lightcone\lightcones\hunt\SeeYouAtTheEnd.cpp",
    "lightcone\lightcones\hunt\ShadowedByNight.cpp",
    "lightcone\lightcones\hunt\SubscribeForMore.cpp",
    "lightcone\lightcones\hunt\Swordplay.cpp",
    "lightcone\lightcones\nihility\BeforeTheTutorialMissionStarts.cpp",
    "lightcone\lightcones\nihility\BoundlessChoreo.cpp",
    "lightcone\lightcones\nihility\EyesOfThePrey.cpp",
    "lightcone\lightcones\nihility\Fermata.cpp",
    "lightcone\lightcones\nihility\GoodNightAndSleepWell.cpp",
    "lightcone\lightcones\nihility\HiddenShadow.cpp",
    "lightcone\lightcones\nihility\HolidayThermaeEscapade.cpp",
    "lightcone\lightcones\nihility\ItsShowtime.cpp",
    "lightcone\lightcones\nihility\Loop.cpp",
    "lightcone\lightcones\nihility\ResolutionShinesAsPearlsOfSweat.cpp",
    "lightcone\lightcones\nihility\Void.cpp",
    "lightcone\lightcones\nihility\WeWillMeetAgain.cpp",
    "lightcone\lightcones\preservation\Amber.cpp",
    "lightcone\lightcones\preservation\ConcertForTwo.cpp",
    "lightcone\lightcones\preservation\DayOneOfMyNewLife.cpp",
    "lightcone\lightcones\preservation\Defense.cpp",
    "lightcone\lightcones\preservation\DestinysThreadsForewoven.cpp",
    "lightcone\lightcones\preservation\JourneyForeverPeaceful.cpp",
    "lightcone\lightcones\preservation\LandausChoice.cpp",
    "lightcone\lightcones\preservation\Pioneering.cpp",
    "lightcone\lightcones\preservation\ThisIsMe.cpp",
    "lightcone\lightcones\preservation\TrendOfTheUniversalMarket.cpp",
    "lightcone\lightcones\preservation\WeAreWildfire.cpp",
    "loader\JsonLoader.cpp",
    "loader\jsonloader\CharacterJson.cpp",
    "loader\jsonloader\LightconeJson.cpp",
    "loader\jsonloader\RelicJson.cpp",
    "relic\Relic.cpp",
    "relic\RelicSet.cpp",
    "web_api.cpp"
)

$lightconeStatusSources = Get-ChildItem -Path "common\parameters\lightconeStatusTables" -Recurse -Filter "*.cpp" |
    Sort-Object FullName |
    ForEach-Object { $_.FullName.Substring($PWD.Path.Length + 1) }

$sourceList = [System.Collections.Generic.List[string]]::new()
$sourceList.AddRange([string[]]$sources)
$tableInsertIndex = 0
while($tableInsertIndex -lt $sourceList.Count -and -not $sourceList[$tableInsertIndex].StartsWith("common\parameters\characterParameters\", [System.StringComparison]::OrdinalIgnoreCase)){
    $tableInsertIndex++
}
if($tableInsertIndex -ge $sourceList.Count){ throw "trajectoryTables source entries were not found" }
$sourceList.InsertRange($tableInsertIndex, [string[]]$lightconeStatusSources)
$sources = $sourceList.ToArray()

$objDir = "obj_wasm"
if(!(Test-Path $objDir)){ New-Item -ItemType Directory $objDir | Out-Null }

$objs   = @()
$rebuilt = 0
$newestHeaderTime = (Get-ChildItem -Path . -Recurse -Filter "*.h" | Measure-Object -Property LastWriteTime -Maximum).Maximum

Write-Host "差分コンパイル中..." -ForegroundColor Cyan
$start = Get-Date

foreach($src in $sources){
    # .o ファイルのパスを作成（\ を _ に置換してフラットに置く）
    $objName = $src -replace '\\','_' -replace '\.cpp$','.o'
    $objPath = "$objDir\$objName"
    $objs   += $objPath

    # .cpp が .o より新しければ再コンパイル
    $needBuild = $true
    if(Test-Path $objPath){
        $srcTime = (Get-Item $src).LastWriteTime
        $objTime = (Get-Item $objPath).LastWriteTime
        if($objTime -gt $srcTime -and $objTime -gt $newestHeaderTime){ $needBuild = $false }
    }

    if($needBuild){
        Write-Host "  コンパイル: $src" -ForegroundColor Yellow
        emcc -std=c++17 -I. -c $src -o $objPath
        if($LASTEXITCODE -ne 0){
            Write-Host "コンパイル失敗: $src" -ForegroundColor Red
            exit 1
        }
        $rebuilt++
    }
}

Write-Host "$rebuilt 個のファイルを再コンパイルしました" -ForegroundColor Cyan
Write-Host "リンク中..." -ForegroundColor Cyan

# リンク
$objStr = $objs -join " "
Invoke-Expression ("emcc $objStr -o web\index.js " +
    "-s WASM=1 " +
    "-s EXPORTED_FUNCTIONS=""['_initBattle','_getBattleState','_startBattleLoop','_doBasicAttack','_doSkill','_doSkillToUs','_doUltimate','_checkBattleResult','_malloc','_free']"" " +
    "-s EXPORTED_RUNTIME_METHODS=""['setValue','getValue','UTF8ToString','lengthBytesUTF8','stringToUTF8']"" " +
    "--preload-file loader\data " +
    "-s NO_EXIT_RUNTIME=1 " +
    "-s TEXTDECODER=2")

$end     = Get-Date
$elapsed = ($end - $start).TotalSeconds

if($LASTEXITCODE -eq 0){
    Write-Host "ビルド成功！ ($([math]::Round($elapsed,1))秒)" -ForegroundColor Green
} else {
    Write-Host "リンク失敗..." -ForegroundColor Red
}