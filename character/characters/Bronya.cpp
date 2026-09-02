#include <cstdio>
#include <ctime>

#include "Bronya.h"
#include "../../battle/BattleLog.h"
#include "../../common/DoTCalc.h"
#include "../../battle/DamageCalc.h"
#include "../../battle/BattleSimulator.h"
#include "../../loader/JsonLoader.h"
#include "../../battle/BattleContext.h"

Bronya::Bronya()
{
    //Character基底クラスのメンバを設定
    name = "Bronya";
    id   = JsonLoader::nameToId(name);
    element = ELEMENT_WIND;
    path = PATH_HARMONY;
    status.BaseAggro = getBaseAggro(path); //アグロ値の初期化

    //個別で設定する
    //軌跡レベル　上から通常　スキル　ウルト　天賦　秘技
    BasicTrajectory = 6; //1~ 7
    SkillTrajectory = 10;//1~ 12
    UltTrajectory = 10;//1~ 12
    GiftTrajectory = 10;//1~ 12

    BasicAttackHitCount = 1;

}

Bronya::~Bronya()
{
    //何もしない
}

void Bronya::useBasicAttack(Enemy& target, BattleContext& ctx, int select)
{
    
}
