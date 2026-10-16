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
void LightCone::onFirstBasicLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    if(character->isSamePath)
    {
        onWarmerAttack(ctx, targetEnemies, select, characterId);
        onWarmerBasicAttack(ctx, targetEnemies, select, characterId);
    }
    //キャラの処理
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onAttack(ctx, targetEnemies, select, party[i]->id);
            party[i]->lightCone->onBasicAttack(ctx, targetEnemies, select, party[i]->id);
        }
    }
}

//-------------------------------
//first skill attack  
//-------------------------------
void LightCone::onFirstSkillLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath) 
    {
        onWarmerAttack(ctx, targetEnemies, select, characterId);
        onWarmerSkill(ctx, targetEnemies, select, characterId);  
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onAttack(ctx, targetEnemies, select, party[i]->id);
            party[i]->lightCone->onSkill(ctx, targetEnemies, select, party[i]->id);
        }
    }

    
}

//-------------------------------
//first skill buff
//-------------------------------
void LightCone::onFirstSkillBuffLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath) 
    {
        onWarmerSkillToCharacter(ctx, targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onSkillToCharacter(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

//-------------------------------
//first skill shield
//-------------------------------
void LightCone::onFirstSkillShieldLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath) 
    {
        onWarmerSkillToCharacter(ctx, targetCharacters, select, characterId);
        onWarmerShield(ctx, targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onSkillToCharacter(ctx, targetCharacters, select, party[i]->id);
            party[i]->lightCone->onShield(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

//-------------------------------
//first skill heal
//-------------------------------
void LightCone::onFirstSkillHealLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath) 
    {
        onWarmerSkillToCharacter(ctx, targetCharacters, select, characterId);
        onWarmerHeal(ctx, targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onSkillToCharacter(ctx, targetCharacters, select, party[i]->id);
            party[i]->lightCone->onHeal(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

//-------------------------------
//first ultimate attack
//-------------------------------
void LightCone::onFirstUltimateLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    if(character->isSamePath)
    {
        onWarmerUltimate(ctx, targetEnemies, select, characterId);
        onWarmerAttack(ctx, targetEnemies, select, characterId);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onUltimate(ctx, targetEnemies, select, party[i]->id);
            party[i]->lightCone->onAttack(ctx, targetEnemies, select, party[i]->id);
        } 
    }
}

//-------------------------------
//first ultimate buff
//-------------------------------
void LightCone::onFirstUltimateBuffLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath) 
    {
        onWarmerUltimateToCharacter(ctx, targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onUltimateToCharacter(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

//-------------------------------
//fisrt ultimate shield 
//-------------------------------
void LightCone::onFirstUltimateShieldLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath) 
    {
        onWarmerUltimateToCharacter(ctx, targetCharacters, select, characterId);
        onWarmerShield(ctx, targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onUltimateToCharacter(ctx, targetCharacters, select, party[i]->id);
            party[i]->lightCone->onShield(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

//-------------------------------
//first ultimate heal
//-------------------------------
void LightCone::onFirstUltimateHealLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath)
    {
        onWarmerUltimateToCharacter(ctx, targetCharacters, select, characterId);
        onWarmerHeal(ctx, targetCharacters, select, characterId);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onUltimateToCharacter(ctx, targetCharacters, select, party[i]->id);
            party[i]->lightCone->onHeal(ctx, targetCharacters, select, party[i]->id);
        }
    }

}

//-------------------------------
//first follow up attack
//-------------------------------
void LightCone::onFirstFollowUpAttackLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();
    if(character->isSamePath)
    {
        onWarmerFollowUpAttack(ctx, targetEnemies, select, characterId);
        onWarmerAttack(ctx, targetEnemies, select, characterId);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onFollowUpAttack(ctx, targetEnemies, select, party[i]->id);
            party[i]->lightCone->onAttack(ctx, targetEnemies, select, party[i]->id);
        } 
    }
}

//-------------------------------
//あとはai
//-------------------------------
void LightCone::onLastBasicLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    if(character->isSamePath)
    {
        onWarmerAttackEnd(ctx, targetEnemies, select, characterId);
        onWarmerBasicAttackEnd(ctx, targetEnemies, select, characterId);
        for(Enemy* enemy : targetEnemies)
        {
            if(enemy->isFirstToughnessBreak()) onWarmerBreakEff(ctx, targetEnemies, select, characterId);
            if(!enemy->isAlive()) onWarmerKill(ctx, targetEnemies, select, characterId);
        }
    }

    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath && party[i] != character)
        {
            party[i]->lightCone->onBasicAttackEnd(ctx, targetEnemies, select, party[i]->id);
            party[i]->lightCone->onAttackEnd(ctx, targetEnemies, select, party[i]->id);
            for(auto enemy : targetEnemies)
            {
                if(enemy->isFirstToughnessBreak())      party[i]->lightCone->onBreakEff(ctx, targetEnemies, select, party[i]->id);
                if(!enemy->isAlive())                   party[i]->lightCone->onKill(ctx, targetEnemies, select, party[i]->id);
            }
            if(character->isCritOnAttack)               party[i]->lightCone->onCriticalHitOnAttack(ctx, targetEnemies, select, party[i]->id);
        }
    }
}

void LightCone::onLastSkillLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    if(character->isSamePath)
    {
        onWarmerSkillEnd(ctx, targetEnemies, select, characterId);
        onWarmerAttackEnd(ctx, targetEnemies, select, characterId);
        for(Enemy* enemy : targetEnemies)
        {
            if(enemy->isFirstToughnessBreak()) onWarmerBreakEff(ctx, targetEnemies, select, characterId);
            if(!enemy->isAlive()) onWarmerKill(ctx, targetEnemies, select, characterId);
        }
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onSkillEnd(ctx, targetEnemies, select, party[i]->id);
            party[i]->lightCone->onAttackEnd(ctx, targetEnemies, select, party[i]->id);
            for(Enemy* enemy : targetEnemies)
            {
                if(enemy->isFirstToughnessBreak()) party[i]->lightCone->onBreakEff(ctx, targetEnemies, select, party[i]->id);
                if(!enemy->isAlive()) party[i]->lightCone->onKill(ctx, targetEnemies, select, party[i]->id);
            }
            if(character->isCritOnAttack) party[i]->lightCone->onCriticalHitOnAttack(ctx, targetEnemies, select, party[i]->id);
        }
    }
}

void LightCone::onLastSkillBuffLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    if(character->isSamePath)
    {
        onWarmerSkillToCharacterEnd(ctx, targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onSkillToCharacterEnd(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

void LightCone::onLastSkillShieldLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    if(character->isSamePath)
    {
        onWarmerSkillToCharacterEnd(ctx, targetCharacters, select, characterId);
        onWarmerShieldEnd(ctx, targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onSkillToCharacterEnd(ctx, targetCharacters, select, party[i]->id);
            party[i]->lightCone->onShieldEnd(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

void LightCone::onLastSkillHealLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)  
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    if(character->isSamePath)
    {
        onWarmerSkillToCharacterEnd(ctx, targetCharacters, select, characterId);
        onWarmerHealEnd(ctx, targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onSkillToCharacterEnd(ctx, targetCharacters, select, party[i]->id);
            party[i]->lightCone->onHealEnd(ctx, targetCharacters, select, party[i]->id);
        }
    }

}

void LightCone::onLastUltimateLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();

    if(character->isSamePath)
    {
        onWarmerUltimateEnd(ctx, targetEnemies, select, characterId);
        onWarmerAttackEnd(ctx, targetEnemies, select, characterId);
        for(Enemy* enemy : targetEnemies)
        {
            if(enemy->isFirstToughnessBreak()) onWarmerBreakEff(ctx, targetEnemies, select, characterId);
            if(!enemy->isAlive()) onWarmerKill(ctx, targetEnemies, select, characterId);
        }
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onUltimateEnd(ctx, targetEnemies, select, party[i]->id);
            party[i]->lightCone->onAttackEnd(ctx, targetEnemies, select, party[i]->id);
            for(Enemy* enemy : targetEnemies)
            {
                if(enemy->isFirstToughnessBreak()) party[i]->lightCone->onBreakEff(ctx, targetEnemies, select, party[i]->id);
                if(!enemy->isAlive()) party[i]->lightCone->onKill(ctx, targetEnemies, select, party[i]->id);
            }
            if(character->isCritOnAttack) party[i]->lightCone->onCriticalHitOnAttack(ctx, targetEnemies, select, party[i]->id);
        }
    }
}

void LightCone::onLastUltimateBuffLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();

    if(character->isSamePath)
    {
        onWarmerUltimateToCharacterEnd(ctx, targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onUltimateToCharacterEnd(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

void LightCone::onLastUltimateShieldLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();

    if(character->isSamePath)
    {
        onWarmerUltimateToCharacterEnd(ctx, targetCharacters, select, characterId);
        onWarmerShieldEnd(ctx, targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onUltimateToCharacterEnd(ctx, targetCharacters, select, party[i]->id);
            party[i]->lightCone->onShieldEnd(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

void LightCone::onLastUltimateHealLightCone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();

    if(character->isSamePath)
    {
        onWarmerUltimateToCharacterEnd(ctx, targetCharacters, select, characterId);
        onWarmerHealEnd(ctx, targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onUltimateToCharacterEnd(ctx, targetCharacters, select, party[i]->id);
            party[i]->lightCone->onHealEnd(ctx, targetCharacters, select, party[i]->id);
        }
    }

}

void LightCone::onLastFollowUpAttackLightCone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);  
    std::vector<Character*>& party = ctx.getParty();
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    if(character->isSamePath)
    {
        onWarmerFollowUpAttack(ctx, targetEnemies, select, characterId);
        onWarmerAttack(ctx, targetEnemies, select, characterId);
        for(Enemy* enemy : targetEnemies)
        {
            if(enemy->isFirstToughnessBreak()) onWarmerBreakEff(ctx, targetEnemies, select, characterId);
            if(!enemy->isAlive()) onWarmerKill(ctx, targetEnemies, select, characterId);
        }
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onFollowUpAttack(ctx, targetEnemies, select, party[i]->id);
            party[i]->lightCone->onAttack(ctx, targetEnemies, select, party[i]->id);
            for(Enemy* enemy : targetEnemies)
            {
                if(enemy->isFirstToughnessBreak()) party[i]->lightCone->onBreakEff(ctx, targetEnemies, select, party[i]->id);
                if(!enemy->isAlive()) party[i]->lightCone->onKill(ctx, targetEnemies, select, party[i]->id);
            }
        }
    }
}

void LightCone::onCriticalHitLightCone(BattleContext& ctx, Enemy* enemy, bool isCrit, CharacterID characterId)
{
    if(!isCrit) return;
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath)
    {
        onWarmerCriticalHit(ctx, enemy, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onCriticalHit(ctx, enemy, party[i]->id);
        }
    }
}

void LightCone::onFirstInspectEnemyLightCone(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(character->isSamePath)
    {
        onWarmerInspectEnemy(ctx, enemy, characterId);
    }
}

void LightCone::onLastInspectEnemyLightCone(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(character->isSamePath)
    {
        onWarmerInspectEnemy(ctx, enemy, characterId);
    }
}

void LightCone::onHitLightCone(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath)
    {
        onWarmerHit(ctx, enemy, characterId);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onHit(ctx, enemy, party[i]->id);
        }
    }
}

void LightCone::onDeathLightCone(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath)
    {
        onWarmerDeath(ctx, enemy, characterId);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightCone->onDeath(ctx, enemy, party[i]->id);
        }
    }
}


