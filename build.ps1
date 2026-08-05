# C:\c\game\practice\rail\build.ps1

$sources = @(
    "web_api.cpp",
    "battle\BattleSimulator.cpp",
    "battle\ActionPoints.cpp",
    "battle\BattleContext.cpp",
    "battle\DamageCalc.cpp",
    "battle\BattleLog.cpp",
    "character\Character.cpp",
    "character\CharacterFactory.cpp",
    "character\characters\Himeko.cpp",
    "character\characters\Seele.cpp",
    "character\Status.cpp",
    "enemy\Enemy.cpp",
    "enemy\enemies\Jarilo-VI\AutomatonBeetle.cpp",
    "enemy\enemies\Jarilo-VI\AutomatonSpider.cpp",
    "enemy\enemies\Jarilo-VI\AutomatonHound.cpp",
    "enemy\enemies\Jarilo-VI\SilvermaneSoldier.cpp",
    "enemy\enemies\Jarilo-VI\SilvermaneGunner.cpp",
    "loader\JsonLoader.cpp",
    "loader\jsonloader\RelicJson.cpp",
    "loader\jsonloader\CharacterJson.cpp",
    "loader\jsonloader\LightConeJson.cpp",
    "relic\Relic.cpp",
    "relic\RelicSet.cpp",
    "lightcone\LightCone.cpp",
    "lightcone\lightcones\erudition\NightOnTheMilkyWay.cpp",
    "lightcone\lightcones\destruction\SomethingIrreplaceable.cpp",
    "lightcone\lightcones\hunt\InTheNight.cpp",
    "common\BuffComent.cpp",
    "common\Table.cpp",
    "common\DoTCalc.cpp"
)

$exported = @(
    "_initBattle",
    "_getBattleState",
    "_doBasicAttack",
    "_doSkill",
    "_doUltimate",
    "_checkBattleResult",
    "_malloc",
    "_free"
)

$exportedRuntime = @(
    "setValue",
    "getValue",
    "UTF8ToString",
    "lengthBytesUTF8",
    "stringToUTF8"
)

$exportedStr        = "['" + ($exported -join "','") + "']"
$exportedRuntimeStr = "['" + ($exportedRuntime -join "','") + "']"
$sourcesStr         = $sources -join " "

$cmd = "emcc -std=c++17 $sourcesStr -I. -o web\index.js " +
       "-s WASM=1 " +
       "-s EXPORTED_FUNCTIONS=""$exportedStr"" " +
       "-s EXPORTED_RUNTIME_METHODS=""$exportedRuntimeStr"" " +
       "--preload-file loader\data " +
       "-s NO_EXIT_RUNTIME=1 " +
       "-s TEXTDECODER=2"

Write-Host "ビルド開始..." -ForegroundColor Cyan
$start = Get-Date

Invoke-Expression $cmd

$end      = Get-Date
$elapsed  = ($end - $start).TotalSeconds
if($LASTEXITCODE -eq 0){
    Write-Host "ビルド成功！ ($([math]::Round($elapsed,1))秒)" -ForegroundColor Green
} else {
    Write-Host "ビルド失敗..." -ForegroundColor Red
}