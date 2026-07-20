#include "AutomatonSpider.h"
#include "../../character/Character.h"
#include "../../battle/DamageCalc.h"
#include "../../loader/jsonloader/CharacterJson.h"

AutomatonSpider::AutomatonSpider()
{
    name = "AutomatonSpider";
    id = 1;
    selection = 2;
    RamPercent = 5.0f;
    
    status = CharacterJson::loadEnemyStatus(name);

    CharacterJson::loadEnemyWeakness(name, weakList,weakCount);
}

AutomatonSpider::~AutomatonSpider()
{
}

void AutomatonSpider::act(std::vector<Character*>& party, std::vector<Enemy*>& enemies){

    int select = rand() % selection;

    if(select == Ram){
        Damage d;
        int idx = rand() % party.size();
        Character* target = party[idx];

        printf("[%s] %s に攻撃！\n",
        name.c_str(), target->name.c_str());

        int dmg = d.Damage_calc(
        d.BaseDmg_calc(status.Atk, 1.0f, 0),
        d.DamageCalc_critMultiplier(status.CritRate, status.CritDmg),
        d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Ult_DMG_Boost),
        d.WeakMultiplier(status.Weaken),
        d.DamageCalc_defMultiplier(target->status.Level,
        status.Level, target->status.RealDef, 0.0f, status.def_Ignore),
        //次は属性耐性係数から
        d.AttributeRes_calc(target->status.Fire_RES_Boost, status.Fire_RES_PEN),
        d.DMGTaken_calc(status.Fire_DMG_Taken, status.Ult_DMG_Taken),
        d.DMG_Mitigation_Multiplier(target->buffs),
        1.0f,
        &target->status
        );

        target->takeDamage(dmg, ELEMENT_PHYSICAL);
        if(target->path == target->lightCone->path){
                target->lightCone->onHit(target, enemies);   // ← LightConeに追加
        }
    }
    
    Damage d;
    int idx = rand() % party.size();
    Character* target = party[idx];

    printf("[%s] %s に攻撃！\n",
        name.c_str(), target->name.c_str());

    int dmg = d.Damage_calc(
       d.BaseDmg_calc(status.Atk, 1.0f, 0),
       d.DamageCalc_critMultiplier(status.CritRate, status.CritDmg),
       d.DamageCoefficient_calc(status.Fire_DMG_Boost, status.Ult_DMG_Boost),
       d.WeakMultiplier(status.Weaken),
       d.DamageCalc_defMultiplier(target->status.Level,
       status.Level, target->status.RealDef, 0.0f, status.def_Ignore),
       //次は属性耐性係数から
       d.AttributeRes_calc(target->status.Fire_RES_Boost, status.Fire_RES_PEN),
       d.DMGTaken_calc(status.Fire_DMG_Taken, status.Ult_DMG_Taken),
       d.DMG_Mitigation_Multiplier(target->buffs),
       1.0f,
       &target->status
    );

    target->(dmg,);
    if(target->path == target->lightCone->path){
            target->lightCone->onHit(target, enemies);   // ← LightConeに追加
        }

}
