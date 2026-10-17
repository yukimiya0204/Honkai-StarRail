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
void Lightcone::onFirstBasiclightcone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
            party[i]->lightcone->onAttack(ctx, targetEnemies, select, party[i]->id);
            party[i]->lightcone->onBasicAttack(ctx, targetEnemies, select, party[i]->id);
        }
    }
}

//-------------------------------
//first skill attack  
//-------------------------------
void Lightcone::onFirstSkilllightcone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
            party[i]->lightcone->onAttack(ctx, targetEnemies, select, party[i]->id);
            party[i]->lightcone->onSkill(ctx, targetEnemies, select, party[i]->id);
        }
    }

    
}

//-------------------------------
//first skill buff
//-------------------------------
void Lightcone::onFirstSkillBufflightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath) 
    {
        onWarmerSkillToCharacter(ctx, targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onSkillToCharacter(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

//-------------------------------
//first skill shield
//-------------------------------
void Lightcone::onFirstSkillShieldlightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
            party[i]->lightcone->onSkillToCharacter(ctx, targetCharacters, select, party[i]->id);
            party[i]->lightcone->onShield(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

//-------------------------------
//first skill heal
//-------------------------------
void Lightcone::onFirstSkillHeallightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
            party[i]->lightcone->onSkillToCharacter(ctx, targetCharacters, select, party[i]->id);
            party[i]->lightcone->onHeal(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

//-------------------------------
//first ultimate attack
//-------------------------------
void Lightcone::onFirstUltimatelightcone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
            party[i]->lightcone->onUltimate(ctx, targetEnemies, select, party[i]->id);
            party[i]->lightcone->onAttack(ctx, targetEnemies, select, party[i]->id);
        } 
    }
}

//-------------------------------
//first ultimate buff
//-------------------------------
void Lightcone::onFirstUltimateBufflightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath) 
    {
        onWarmerUltimateToCharacter(ctx, targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onUltimateToCharacter(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

//-------------------------------
//fisrt ultimate shield 
//-------------------------------
void Lightcone::onFirstUltimateShieldlightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
            party[i]->lightcone->onUltimateToCharacter(ctx, targetCharacters, select, party[i]->id);
            party[i]->lightcone->onShield(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

//-------------------------------
//first ultimate heal
//-------------------------------
void Lightcone::onFirstUltimateHeallightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
            party[i]->lightcone->onUltimateToCharacter(ctx, targetCharacters, select, party[i]->id);
            party[i]->lightcone->onHeal(ctx, targetCharacters, select, party[i]->id);
        }
    }

}

//-------------------------------
//first follow up attack
//-------------------------------
void Lightcone::onFirstFollowUpAttacklightcone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
            party[i]->lightcone->onFollowUpAttack(ctx, targetEnemies, select, party[i]->id);
            party[i]->lightcone->onAttack(ctx, targetEnemies, select, party[i]->id);
        } 
    }
}

//-------------------------------
//あとはai
//-------------------------------
void Lightcone::onLastBasiclightcone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
            party[i]->lightcone->onBasicAttackEnd(ctx, targetEnemies, select, party[i]->id);
            party[i]->lightcone->onAttackEnd(ctx, targetEnemies, select, party[i]->id);
            for(auto enemy : targetEnemies)
            {
                if(enemy->isFirstToughnessBreak())      party[i]->lightcone->onBreakEff(ctx, targetEnemies, select, party[i]->id);
                if(!enemy->isAlive())                   party[i]->lightcone->onKill(ctx, targetEnemies, select, party[i]->id);
            }
            if(character->isCritOnAttack)               party[i]->lightcone->onCriticalHitOnAttack(ctx, targetEnemies, select, party[i]->id);
        }
    }
}

void Lightcone::onLastSkilllightcone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
            party[i]->lightcone->onSkillEnd(ctx, targetEnemies, select, party[i]->id);
            party[i]->lightcone->onAttackEnd(ctx, targetEnemies, select, party[i]->id);
            for(Enemy* enemy : targetEnemies)
            {
                if(enemy->isFirstToughnessBreak()) party[i]->lightcone->onBreakEff(ctx, targetEnemies, select, party[i]->id);
                if(!enemy->isAlive()) party[i]->lightcone->onKill(ctx, targetEnemies, select, party[i]->id);
            }
            if(character->isCritOnAttack) party[i]->lightcone->onCriticalHitOnAttack(ctx, targetEnemies, select, party[i]->id);
        }
    }
}

void Lightcone::onLastSkillBufflightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
            party[i]->lightcone->onSkillToCharacterEnd(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

void Lightcone::onLastSkillShieldlightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
            party[i]->lightcone->onSkillToCharacterEnd(ctx, targetCharacters, select, party[i]->id);
            party[i]->lightcone->onShieldEnd(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

void Lightcone::onLastSkillHeallightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
            party[i]->lightcone->onSkillToCharacterEnd(ctx, targetCharacters, select, party[i]->id);
            party[i]->lightcone->onHealEnd(ctx, targetCharacters, select, party[i]->id);
        }
    }

}

void Lightcone::onLastUltimatelightcone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
            party[i]->lightcone->onUltimateEnd(ctx, targetEnemies, select, party[i]->id);
            party[i]->lightcone->onAttackEnd(ctx, targetEnemies, select, party[i]->id);
            for(Enemy* enemy : targetEnemies)
            {
                if(enemy->isFirstToughnessBreak()) party[i]->lightcone->onBreakEff(ctx, targetEnemies, select, party[i]->id);
                if(!enemy->isAlive()) party[i]->lightcone->onKill(ctx, targetEnemies, select, party[i]->id);
            }
            if(character->isCritOnAttack) party[i]->lightcone->onCriticalHitOnAttack(ctx, targetEnemies, select, party[i]->id);
        }
    }
}

void Lightcone::onLastUltimateBufflightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    std::vector<Character*>& party = ctx.getParty();

    if(character->isSamePath)
    {
        onWarmerUltimateToCharacterEnd(ctx, targetCharacters, select, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onUltimateToCharacterEnd(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

void Lightcone::onLastUltimateShieldlightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
            party[i]->lightcone->onUltimateToCharacterEnd(ctx, targetCharacters, select, party[i]->id);
            party[i]->lightcone->onShieldEnd(ctx, targetCharacters, select, party[i]->id);
        }
    }
}

void Lightcone::onLastUltimateHeallightcone(BattleContext& ctx, std::vector<Character*>& targetCharacters, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
            party[i]->lightcone->onUltimateToCharacterEnd(ctx, targetCharacters, select, party[i]->id);
            party[i]->lightcone->onHealEnd(ctx, targetCharacters, select, party[i]->id);
        }
    }

}

void Lightcone::onLastFollowUpAttacklightcone(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);  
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
            party[i]->lightcone->onFollowUpAttack(ctx, targetEnemies, select, party[i]->id);
            party[i]->lightcone->onAttack(ctx, targetEnemies, select, party[i]->id);
            for(Enemy* enemy : targetEnemies)
            {
                if(enemy->isFirstToughnessBreak()) party[i]->lightcone->onBreakEff(ctx, targetEnemies, select, party[i]->id);
                if(!enemy->isAlive()) party[i]->lightcone->onKill(ctx, targetEnemies, select, party[i]->id);
            }
        }
    }
}

void Lightcone::onCriticalHitlightcone(BattleContext& ctx, Enemy* enemy, bool isCrit, CharacterID characterId)
{
    if(!isCrit) return;
    Character* character = ctx.getCharacterBylightcone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath)
    {
        onWarmerCriticalHit(ctx, enemy, characterId);
    }
    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onCriticalHit(ctx, enemy, party[i]->id);
        }
    }
}

void Lightcone::onFirstInspectEnemylightcone(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(character->isSamePath)
    {
        onWarmerInspectEnemy(ctx, enemy, characterId);
    }
}

void Lightcone::onLastInspectEnemylightcone(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(character->isSamePath)
    {
        onWarmerInspectEnemy(ctx, enemy, characterId);
    }
}

void Lightcone::onHitlightcone(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath)
    {
        onWarmerHit(ctx, enemy, characterId);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onHit(ctx, enemy, party[i]->id);
        }
    }
}

void Lightcone::onDeathlightcone(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    std::vector<Character*>& party = ctx.getParty();
    if(character->isSamePath)
    {
        onWarmerDeath(ctx, enemy, characterId);
    }

    for(int i = 0; i < party.size(); ++i)
    {
        if(party[i] != character && party[i]->isSamePath)
        {
            party[i]->lightcone->onDeath(ctx, enemy, party[i]->id);
        }
    }
}

