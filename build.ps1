# build_fast.ps1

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
    "character\characters\Clara.cpp",
    "character\characters\Bronya.cpp",
    "character\characters\Welt.cpp",
    "character\characters\Bailu.cpp",
    "character\characters\Tingyun.cpp",
    "character\characters\Gepard.cpp",
    "character\Status.cpp",
    "enemy\Enemy.cpp",
    "enemy\enemies\Jarilo-VI\AutomatonBeetle.cpp",
    "enemy\enemies\Jarilo-VI\AutomatonSpider.cpp",
    "enemy\enemies\Jarilo-VI\AutomatonHound.cpp",
    "enemy\enemies\Jarilo-VI\SilvermaneSoldier.cpp",
    "enemy\enemies\Jarilo-VI\SilvermaneGunner.cpp",
    "enemy\enemies\Jarilo-VI\SilvermaneCannoneer.cpp",
    "enemy\enemies\Test.cpp",
    "loader\JsonLoader.cpp",
    "loader\jsonloader\RelicJson.cpp",
    "loader\jsonloader\CharacterJson.cpp",
    "loader\jsonloader\LightConeJson.cpp",
    "relic\Relic.cpp",
    "relic\RelicSet.cpp",
    "lightcone\LightCone.cpp",
    "lightcone\lightcones\erudition\NightOnTheMilkyWay.cpp",
    "lightcone\lightcones\erudition\DataBank.cpp",
    "lightcone\lightcones\destruction\SomethingIrreplaceable.cpp",
    "lightcone\lightcones\destruction\CollapsingSky.cpp",
    "lightcone\lightcones\abundance\Cornucopia.cpp",
    "lightcone\lightcones\hunt\InTheNight.cpp",
    "lightcone\lightcones\hunt\Adversarial.cpp",
    "lightcone\lightcones\hunt\DartingArrow.cpp",
    "lightcone\lightcones\preservation\Amber.cpp",
    "lightcone\lightcones\harmony\Chorus.cpp",
    "common\BuffComment.cpp",
    "common\Table.cpp",
    "common\DoTCalc.cpp",
    "common\EnemyIdgenerator.cpp"
)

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