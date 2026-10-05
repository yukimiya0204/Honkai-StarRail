#include "LightCone.h"
#include "..\character\Character.h"
#include "..\enemy\Enemy.h"
#include "..\battle\BattleContext.h"




LightCone::LightCone()
    :id(0)
    ,name("")
    ,classkey("")
    ,rank(1)
    ,level(80)
    ,path(PATH_THEHUNT)
{
    baseStatus = Status_zero();
}

LightCone::~LightCone(){}


void LightCone::print() const{
     printf("=== 光円錐: %s ===\n", name.c_str());
    printf("重畳数  : %d\n", rank);
    printf("レベル  : %d\n", level);
    Status_print(&baseStatus);
}

//-------------------------------
//first basic attack 
//-------------------------------
void LightCone::onFirstBasicLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    if(character->isSamePath)
    {
        onWarmerAttack(ctx, targetEnemies, select);
        onWarmerBasicAttack(ctx, targetEnemies, select);
    }
    //キャラの処理
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onAttack(ctx, targetEnemies, select);
            party[i]->lightCone->onBasicAttack(ctx, targetEnemies, select);
        }
    }
}

//-------------------------------
//first skill attack  
//-------------------------------
void LightCone::onFirstSkillLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath) 
    {
        onWarmerAttack(ctx, targetEnemies, select);
        onWarmerSkill(ctx, targetEnemies, select);  
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onAttack(ctx, targetEnemies, select);
            party[i]->lightCone->onSkill(ctx, targetEnemies, select);
        }
    }

    
}

//-------------------------------
//first skill buff
//-------------------------------
void LightCone::onFirstSkillBuffLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath) 
    {
        onWarmerSkillToCharacter(ctx, targetCharacters, select);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onSkillToCharacter(ctx, targetCharacters, select);
        }
    }
}

//-------------------------------
//first skill shield
//-------------------------------
void LightCone::onFirstSkillShieldLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath) 
    {
        onWarmerSkillToCharacter(ctx, targetCharacters, select);
        onWarmerShield(ctx, targetCharacters, select);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onSkillToCharacter(ctx, targetCharacters, select);
            party[i]->lightCone->onShield(ctx, targetCharacters, select);
        }
    }
}

//-------------------------------
//first skill heal
//-------------------------------
void LightCone::onFirstSkillHealLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath) 
    {
        onWarmerSkillToCharacter(ctx, targetCharacters, select);
        onWarmerHeal(ctx, targetCharacters, select);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onSkillToCharacter(ctx, targetCharacters, select);
            party[i]->lightCone->onHeal(ctx, targetCharacters, select);
        }
    }
}

//-------------------------------
//first ultimate attack
//-------------------------------
void LightCone::onFirstUltimateLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    if(character->isSamePath)
    {
        onWarmerUltimate(ctx, targetEnemies, select);
        onWarmerAttack(ctx, targetEnemies, select);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onUltimate(ctx, targetEnemies, select);
            party[i]->lightCone->onAttack(ctx, targetEnemies, select);
        } 
    }
}

//-------------------------------
//first ultimate buff
//-------------------------------
void LightCone::onFirstUltimateBuffLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath) 
    {
        onWarmerUltimateToCharacter(ctx, targetCharacters, select);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onUltimateToCharacter(ctx, targetCharacters, select);
        }
    }
}

//-------------------------------
//fisrt ultimate shield 
//-------------------------------
void LightCone::onFirstUltimateShieldLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath) 
    {
        onWarmerUltimateToCharacter(ctx, targetCharacters, select);
        onWarmerShield(ctx, targetCharacters, select);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onUltimateToCharacter(ctx, targetCharacters, select);
            party[i]->lightCone->onShield(ctx, targetCharacters, select);
        }
    }
}

//-------------------------------
//first ultimate heal
//-------------------------------
void LightCone::onFirstUltimateHealLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath)
    {
        onWarmerUltimateToCharacter(ctx, targetCharacters, select);
        onWarmerHeal(ctx, targetCharacters, select);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onUltimateToCharacter(ctx, targetCharacters, select);
            party[i]->lightCone->onHeal(ctx, targetCharacters, select);
        }
    }

}

//-------------------------------
//first follow up attack
//-------------------------------
void LightCone::onFirstFollowUpAttackLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    if(character->isSamePath)
    {
        onWarmerFollowUpAttack(ctx, targetEnemies, select);
        onWarmerAttack(ctx, targetEnemies, select);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onFollowUpAttack(ctx, targetEnemies, select);
            party[i]->lightCone->onAttack(ctx, targetEnemies, select);
        } 
    }
}

//-------------------------------
//あとはai
//-------------------------------
void LightCone::onLastBasicLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    if(character->isSamePath)
    {
        onWarmerAttackEnd(ctx, targetEnemies, select);
        onWarmerBasicAttackEnd(ctx, targetEnemies, select);
        for(Enemy* enemy : targetEnemies)
        {
            if(enemy->isFirstToughnessBreak()) onWarmerBreakEff(ctx, targetEnemies, select);
            if(!enemy->isAlive()) onWarmerKill(ctx, targetEnemies, select);
        }
    }

    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath && party[i] != character)
        {
            party[i]->lightCone->onBasicAttackEnd(ctx, targetEnemies, select);
            party[i]->lightCone->onAttackEnd(ctx, targetEnemies, select);
            for(auto enemy : targetEnemies)
            {
                if(enemy->isFirstToughnessBreak())      party[i]->lightCone->onBreakEff(ctx, targetEnemies, select);
                if(!enemy->isAlive())                   party[i]->lightCone->onKill(ctx, targetEnemies, select);
            }
            if(character->isCritOnAttack)               party[i]->lightCone->onCriticalHitOnAttack(ctx, targetEnemies, select);
        }
    }
}

void LightCone::onLastSkillLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    if(character->isSamePath)
    {
        onWarmerSkillEnd(ctx, targetEnemies, select);
        onWarmerAttackEnd(ctx, targetEnemies, select);
        for(Enemy* enemy : targetEnemies)
        {
            if(enemy->isFirstToughnessBreak()) onWarmerBreakEff(ctx, targetEnemies, select);
            if(!enemy->isAlive()) onWarmerKill(ctx, targetEnemies, select);
        }
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onSkillEnd(ctx, targetEnemies, select);
            party[i]->lightCone->onAttackEnd(ctx, targetEnemies, select);
            for(Enemy* enemy : targetEnemies)
            {
                if(enemy->isFirstToughnessBreak()) party[i]->lightCone->onBreakEff(ctx, targetEnemies, select);
                if(!enemy->isAlive()) party[i]->lightCone->onKill(ctx, targetEnemies, select);
            }
            if(character->isCritOnAttack) party[i]->lightCone->onCriticalHitOnAttack(ctx, targetEnemies, select);
        }
    }
}

void LightCone::onLastSkillBuffLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    if(character->isSamePath)
    {
        onWarmerSkillToCharacterEnd(ctx, targetCharacters, select);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onSkillToCharacterEnd(ctx, targetCharacters, select);
        }
    }
}

void LightCone::onLastSkillShieldLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    if(character->isSamePath)
    {
        onWarmerSkillToCharacterEnd(ctx, targetCharacters, select);
        onWarmerShieldEnd(ctx, targetCharacters, select);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onSkillToCharacterEnd(ctx, targetCharacters, select);
            party[i]->lightCone->onShieldEnd(ctx, targetCharacters, select);
        }
    }
}

void LightCone::onLastSkillHealLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select)  
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    if(character->isSamePath)
    {
        onWarmerSkillToCharacterEnd(ctx, targetCharacters, select);
        onWarmerHealEnd(ctx, targetCharacters, select);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onSkillToCharacterEnd(ctx, targetCharacters, select);
            party[i]->lightCone->onHealEnd(ctx, targetCharacters, select);
        }
    }

}

void LightCone::onLastUltimateLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();

    if(character->isSamePath)
    {
        onWarmerUltimateEnd(ctx, targetEnemies, select);
        onWarmerAttackEnd(ctx, targetEnemies, select);
        for(Enemy* enemy : targetEnemies)
        {
            if(enemy->isFirstToughnessBreak()) onWarmerBreakEff(ctx, targetEnemies, select);
            if(!enemy->isAlive()) onWarmerKill(ctx, targetEnemies, select);
        }
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onUltimateEnd(ctx, targetEnemies, select);
            party[i]->lightCone->onAttackEnd(ctx, targetEnemies, select);
            for(Enemy* enemy : targetEnemies)
            {
                if(enemy->isFirstToughnessBreak()) party[i]->lightCone->onBreakEff(ctx, targetEnemies, select);
                if(!enemy->isAlive()) party[i]->lightCone->onKill(ctx, targetEnemies, select);
            }
            if(character->isCritOnAttack) party[i]->lightCone->onCriticalHitOnAttack(ctx, targetEnemies, select);
        }
    }
}

void LightCone::onLastUltimateBuffLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();

    if(character->isSamePath)
    {
        onWarmerUltimateToCharacterEnd(ctx, targetCharacters, select);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onUltimateToCharacterEnd(ctx, targetCharacters, select);
        }
    }
}

void LightCone::onLastUltimateShieldLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();

    if(character->isSamePath)
    {
        onWarmerUltimateToCharacterEnd(ctx, targetCharacters, select);
        onWarmerShieldEnd(ctx, targetCharacters, select);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onUltimateToCharacterEnd(ctx, targetCharacters, select);
            party[i]->lightCone->onShieldEnd(ctx, targetCharacters, select);
        }
    }
}

void LightCone::onLastUltimateHealLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();

    if(character->isSamePath)
    {
        onWarmerUltimateToCharacterEnd(ctx, targetCharacters, select);
        onWarmerHealEnd(ctx, targetCharacters, select);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onUltimateToCharacterEnd(ctx, targetCharacters, select);
            party[i]->lightCone->onHealEnd(ctx, targetCharacters, select);
        }
    }

}

void LightCone::onLastFollowUpAttackLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);  
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    if(character->isSamePath)
    {
        onWarmerFollowUpAttack(ctx, targetEnemies, select);
        onWarmerAttack(ctx, targetEnemies, select);
        for(Enemy* enemy : targetEnemies)
        {
            if(enemy->isFirstToughnessBreak()) onWarmerBreakEff(ctx, targetEnemies, select);
            if(!enemy->isAlive()) onWarmerKill(ctx, targetEnemies, select);
        }
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onFollowUpAttack(ctx, targetEnemies, select);
            party[i]->lightCone->onAttack(ctx, targetEnemies, select);
            for(Enemy* enemy : targetEnemies)
            {
                if(enemy->isFirstToughnessBreak()) party[i]->lightCone->onBreakEff(ctx, targetEnemies, select);
                if(!enemy->isAlive()) party[i]->lightCone->onKill(ctx, targetEnemies, select);
            }
        }
    }
}

void LightCone::onCriticalHitLightCone(BattleContext& ctx, Enemy* enemy, bool isCrit)
{
    if(!isCrit) return;
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath)
    {
        onWarmerCriticalHit(ctx, enemy);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onCriticalHit(ctx, enemy);
        }
    }
}

void LightCone::onFirstInspectEnemyLightCone(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(character->isSamePath)
    {
        onWarmerInspectEnemy(ctx, enemy);
    }
}

void LightCone::onLastInspectEnemyLightCone(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(character->isSamePath)
    {
        onWarmerInspectEnemy(ctx, enemy);
    }
}

void LightCone::onHitLightCone(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath)
    {
        onWarmerHit(ctx, enemy);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onHit(ctx, enemy);
        }
    }
}

void LightCone::onDeathLightCone(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath)
    {
        onWarmerDeath(ctx, enemy);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onDeath(ctx, enemy);
        }
    }
}


