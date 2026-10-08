#include "LandausChoice.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

LandausChoice::LandausChoice(int rank)
{
    id = LIGHTCONE_ID_Landau_s_Choice;
    name = "Landau's Choice";
    classkey = "LandausChoice";
    this->rank = rank;
    path = PATH_PRESERVATION;
}

float LandausChoice::getAggroAndMigrationBoost() const
{
    const float table[] = {0.16f, 0.18f, 0.20f, 0.22f, 0.24f};
    return table[rank - 1];
}


void LandausChoice::onEquip(BattleContext& ctx) 
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry migrationBuff = {};
    migrationBuff.sourceId = character->id;
    migrationBuff.uniqueId = -1;
    migrationBuff.either = BUFF;
    migrationBuff.buffId = BUFFID_LANDAUS_CHOICE_MIGRATION_UP;
    migrationBuff.type = BUFF_DMG_MIGRATION_UP;
    migrationBuff.isChar = true;
    migrationBuff.value = getAggroAndMigrationBoost();
    migrationBuff.duration = -1;
    migrationBuff.stack = -1;
    migrationBuff.ableCount = -1;
    migrationBuff.durationType = DURATION_TYPE_FOREVER;

    character->addBuff(migrationBuff);

    BuffEntry aggroBuff = migrationBuff;
    aggroBuff.buffId = BUFFID_LANDAUS_CHOICE_AGGRO_UP;
    aggroBuff.type = BUFF_AGGRO_UP;
    aggroBuff.value = getAggroAndMigrationBoost();

    character->addBuff(aggroBuff);
}