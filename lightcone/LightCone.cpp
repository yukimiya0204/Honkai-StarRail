#include "Lightcone.h"
#include "..\character\Character.h"
#include "..\enemy\Enemy.h"
#include "..\battle\BattleContext.h"




Lightcone::Lightcone()
    :id(0)
    ,name("")
    ,classkey("")
    ,rank(1)
    ,level(80)
    ,path(PATH_THEHUNT)
{
    baseStatus = Status_zero();
}

Lightcone::~Lightcone(){}


void Lightcone::print() const{
     printf("=== 光円錐: %s ===\n", name.c_str());
    printf("重畳数  : %d\n", rank);
    printf("レベル  : %d\n", level);
    Status_print(&baseStatus);
}

//-------------------------------
//first basic attack 
//-------------------------------
void Lightcone::onFirstBasiclightcone(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();
    if(character->isSamePath)
    {
        onWarmerAttack(targetEnemies, select, characterId);
        onWarmerBasicAttack(targetEnemies, select, characterId);
    }
    //キャラの処理
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onAttack(targetEnemies, select, party[i]->id);
            party[i]->lightcone->onBasicAttack(targetEnemies, select, party[i]->id);
        }
    }
}

//-------------------------------
//first skill attack  
//-------------------------------
void Lightcone::onFirstSkilllightcone(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    if(character->isSamePath) 
    {
        onWarmerAttack(targetEnemies, select, characterId);
        onWarmerSkill(targetEnemies, select, characterId);  
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onAttack(targetEnemies, select, party[i]->id);
            party[i]->lightcone->onSkill(targetEnemies, select, party[i]->id);
        }
    }

    
}

//-------------------------------
//first skill buff
//-------------------------------
void Lightcone::onFirstSkillBufflightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    if(character->isSamePath) 
    {
        onWarmerSkillToCharacter(targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onSkillToCharacter(targetCharacters, select, party[i]->id);
        }
    }
}

//-------------------------------
//first skill shield
//-------------------------------
void Lightcone::onFirstSkillShieldlightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    if(character->isSamePath) 
    {
        onWarmerSkillToCharacter(targetCharacters, select, characterId);
        onWarmerShield(targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onSkillToCharacter(targetCharacters, select, party[i]->id);
            party[i]->lightcone->onShield(targetCharacters, select, party[i]->id);
        }
    }
}

//-------------------------------
//first skill heal
//-------------------------------
void Lightcone::onFirstSkillHeallightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    if(character->isSamePath) 
    {
        onWarmerSkillToCharacter(targetCharacters, select, characterId);
        onWarmerHeal(targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onSkillToCharacter(targetCharacters, select, party[i]->id);
            party[i]->lightcone->onHeal(targetCharacters, select, party[i]->id);
        }
    }
}

//-------------------------------
//first ultimate attack
//-------------------------------
void Lightcone::onFirstUltimatelightcone(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();
    if(character->isSamePath)
    {
        onWarmerUltimate(targetEnemies, select, characterId);
        onWarmerAttack(targetEnemies, select, characterId);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onUltimate(targetEnemies, select, party[i]->id);
            party[i]->lightcone->onAttack(targetEnemies, select, party[i]->id);
        } 
    }
}

//-------------------------------
//first ultimate buff
//-------------------------------
void Lightcone::onFirstUltimateBufflightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    if(character->isSamePath) 
    {
        onWarmerUltimateToCharacter(targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onUltimateToCharacter(targetCharacters, select, party[i]->id);
        }
    }
}

//-------------------------------
//fisrt ultimate shield 
//-------------------------------
void Lightcone::onFirstUltimateShieldlightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    if(character->isSamePath) 
    {
        onWarmerUltimateToCharacter(targetCharacters, select, characterId);
        onWarmerShield(targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onUltimateToCharacter(targetCharacters, select, party[i]->id);
            party[i]->lightcone->onShield(targetCharacters, select, party[i]->id);
        }
    }
}

//-------------------------------
//first ultimate heal
//-------------------------------
void Lightcone::onFirstUltimateHeallightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    if(character->isSamePath)
    {
        onWarmerUltimateToCharacter(targetCharacters, select, characterId);
        onWarmerHeal(targetCharacters, select, characterId);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onUltimateToCharacter(targetCharacters, select, party[i]->id);
            party[i]->lightcone->onHeal(targetCharacters, select, party[i]->id);
        }
    }

}

//-------------------------------
//first follow up attack
//-------------------------------
void Lightcone::onFirstFollowUpAttacklightcone(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();
    if(character->isSamePath)
    {
        onWarmerFollowUpAttack(targetEnemies, select, characterId);
        onWarmerAttack(targetEnemies, select, characterId);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onFollowUpAttack(targetEnemies, select, party[i]->id);
            party[i]->lightcone->onAttack(targetEnemies, select, party[i]->id);
        } 
    }
}

//-------------------------------
//あとはai
//-------------------------------
void Lightcone::onLastBasiclightcone(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();

    if(character->isSamePath)
    {
        onWarmerAttackEnd(targetEnemies, select, characterId);
        onWarmerBasicAttackEnd(targetEnemies, select, characterId);
        for(Enemy* enemy : targetEnemies)
        {
            if(enemy->isFirstToughnessBreak()) onWarmerBreakEff(targetEnemies, select, characterId);
            if(!enemy->isAlive()) onWarmerKill(targetEnemies, select, characterId);
        }
    }

    for(int i = 0; i < party.size(); i++)
    {
        if(party[i]->isSamePath && party[i] != character)
        {
            party[i]->lightcone->onBasicAttackEnd(targetEnemies, select, party[i]->id);
            party[i]->lightcone->onAttackEnd(targetEnemies, select, party[i]->id);
            for(auto enemy : targetEnemies)
            {
                if(enemy->isFirstToughnessBreak())      party[i]->lightcone->onBreakEff(targetEnemies, select, party[i]->id);
                if(!enemy->isAlive())                   party[i]->lightcone->onKill(targetEnemies, select, party[i]->id);
            }
            if(character->isCritOnAttack)               party[i]->lightcone->onCriticalHitOnAttack(targetEnemies, select, party[i]->id);
        }
    }
}

void Lightcone::onLastSkilllightcone(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();

    if(character->isSamePath)
    {
        onWarmerSkillEnd(targetEnemies, select, characterId);
        onWarmerAttackEnd(targetEnemies, select, characterId);
        for(Enemy* enemy : targetEnemies)
        {
            if(enemy->isFirstToughnessBreak()) onWarmerBreakEff(targetEnemies, select, characterId);
            if(!enemy->isAlive()) onWarmerKill(targetEnemies, select, characterId);
        }
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onSkillEnd(targetEnemies, select, party[i]->id);
            party[i]->lightcone->onAttackEnd(targetEnemies, select, party[i]->id);
            for(Enemy* enemy : targetEnemies)
            {
                if(enemy->isFirstToughnessBreak()) party[i]->lightcone->onBreakEff(targetEnemies, select, party[i]->id);
                if(!enemy->isAlive()) party[i]->lightcone->onKill(targetEnemies, select, party[i]->id);
            }
            if(character->isCritOnAttack) party[i]->lightcone->onCriticalHitOnAttack(targetEnemies, select, party[i]->id);
        }
    }
}

void Lightcone::onLastSkillBufflightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();

    if(character->isSamePath)
    {
        onWarmerSkillToCharacterEnd(targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onSkillToCharacterEnd(targetCharacters, select, party[i]->id);
        }
    }
}

void Lightcone::onLastSkillShieldlightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();

    if(character->isSamePath)
    {
        onWarmerSkillToCharacterEnd(targetCharacters, select, characterId);
        onWarmerShieldEnd(targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onSkillToCharacterEnd(targetCharacters, select, party[i]->id);
            party[i]->lightcone->onShieldEnd(targetCharacters, select, party[i]->id);
        }
    }
}

void Lightcone::onLastSkillHeallightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();

    if(character->isSamePath)
    {
        onWarmerSkillToCharacterEnd(targetCharacters, select, characterId);
        onWarmerHealEnd(targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onSkillToCharacterEnd(targetCharacters, select, party[i]->id);
            party[i]->lightcone->onHealEnd(targetCharacters, select, party[i]->id);
        }
    }

}

void Lightcone::onLastUltimatelightcone(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();

    if(character->isSamePath)
    {
        onWarmerUltimateEnd(targetEnemies, select, characterId);
        onWarmerAttackEnd(targetEnemies, select, characterId);
        for(Enemy* enemy : targetEnemies)
        {
            if(enemy->isFirstToughnessBreak()) onWarmerBreakEff(targetEnemies, select, characterId);
            if(!enemy->isAlive()) onWarmerKill(targetEnemies, select, characterId);
        }
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onUltimateEnd(targetEnemies, select, party[i]->id);
            party[i]->lightcone->onAttackEnd(targetEnemies, select, party[i]->id);
            for(Enemy* enemy : targetEnemies)
            {
                if(enemy->isFirstToughnessBreak()) party[i]->lightcone->onBreakEff(targetEnemies, select, party[i]->id);
                if(!enemy->isAlive()) party[i]->lightcone->onKill(targetEnemies, select, party[i]->id);
            }
            if(character->isCritOnAttack) party[i]->lightcone->onCriticalHitOnAttack(targetEnemies, select, party[i]->id);
        }
    }
}

void Lightcone::onLastUltimateBufflightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();

    if(character->isSamePath)
    {
        onWarmerUltimateToCharacterEnd(targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onUltimateToCharacterEnd(targetCharacters, select, party[i]->id);
        }
    }
}

void Lightcone::onLastUltimateShieldlightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();

    if(character->isSamePath)
    {
        onWarmerUltimateToCharacterEnd(targetCharacters, select, characterId);
        onWarmerShieldEnd(targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onUltimateToCharacterEnd(targetCharacters, select, party[i]->id);
            party[i]->lightcone->onShieldEnd(targetCharacters, select, party[i]->id);
        }
    }
}

void Lightcone::onLastUltimateHeallightcone(std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();

    if(character->isSamePath)
    {
        onWarmerUltimateToCharacterEnd(targetCharacters, select, characterId);
        onWarmerHealEnd(targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onUltimateToCharacterEnd(targetCharacters, select, party[i]->id);
            party[i]->lightcone->onHealEnd(targetCharacters, select, party[i]->id);
        }
    }

}

void Lightcone::onLastFollowUpAttacklightcone(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);  
    std::vector<Character*>& party = g_ctx->getParty();
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();

    if(character->isSamePath)
    {
        onWarmerFollowUpAttack(targetEnemies, select, characterId);
        onWarmerAttack(targetEnemies, select, characterId);
        for(Enemy* enemy : targetEnemies)
        {
            if(enemy->isFirstToughnessBreak()) onWarmerBreakEff(targetEnemies, select, characterId);
            if(!enemy->isAlive()) onWarmerKill(targetEnemies, select, characterId);
        }
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onFollowUpAttack(targetEnemies, select, party[i]->id);
            party[i]->lightcone->onAttack(targetEnemies, select, party[i]->id);
            for(Enemy* enemy : targetEnemies)
            {
                if(enemy->isFirstToughnessBreak()) party[i]->lightcone->onBreakEff(targetEnemies, select, party[i]->id);
                if(!enemy->isAlive()) party[i]->lightcone->onKill(targetEnemies, select, party[i]->id);
            }
        }
    }
}

void Lightcone::onCriticalHitlightcone(Enemy* enemy, bool isCrit, CharacterID characterId)
{
    if(!isCrit) return;
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    if(character->isSamePath)
    {
        onWarmerCriticalHit(enemy, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onCriticalHit(enemy, party[i]->id);
        }
    }
}

void Lightcone::onFirstInspectEnemylightcone(Enemy* enemy, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    if(character->isSamePath)
    {
        onWarmerInspectEnemy(enemy, characterId);
    }
}

void Lightcone::onLastInspectEnemylightcone(Enemy* enemy, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    if(character->isSamePath)
    {
        onWarmerInspectEnemy(enemy, characterId);
    }
}

void Lightcone::onHitlightcone(Enemy* enemy, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    if(character->isSamePath)
    {
        onWarmerHit(enemy, characterId);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onHit(enemy, party[i]->id);
        }
    }
}

void Lightcone::onDeathlightcone(Enemy* enemy, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*>& party = g_ctx->getParty();
    if(character->isSamePath)
    {
        onWarmerDeath(enemy, characterId);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onDeath(enemy, party[i]->id);
        }
    }
}

