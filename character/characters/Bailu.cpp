#include <cstdio>
#include <ctime>

#include "Bailu.h"
#include "../../battle/BattleLog.h"
#include "../../common/DoTCalc.h"
#include "../../battle/DamageCalc.h"
#include "../../battle/BattleSimulator.h"
#include "../../loader/JsonLoader.h"
#include "../../battle/BattleContext.h"

Bailu::Bailu()
{
    //Character基底クラスのメンバを設定
    name = "Bailu";
    id   = JsonLoader::nameToId(name);
    element = ELEMENT_LIGHTNING;
    path = PATH_ABUNDANCE;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化

    //個別で設定する
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    BasicTrajectory = 6; //1~ 7
    SkillTrajectory = 10;//1~ 12
    UltTrajectory = 10;//1~ 12
    GiftTrajectory = 10;//1~ 12

    BasicAttackHitCount = 1;
    SkillHitCount       = 4;

}
