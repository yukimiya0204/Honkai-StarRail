#include "LandausChoice.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

LandausChoice::LandausChoice(int rank)
{
    id = lightcone_ID_Landau_s_Choice;
    name = "Landau's Choice";
    classkey = "LandausChoice";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_PRESERVATION;
}




void LandausChoice::onEquip(BattleContext& ctx, CharacterID characterId) 
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry migrationBuff = {};
    migrationBuff.sourceId = character->id;
    migrationBuff.uniqueId = -1;
    migrationBuff.either = BUFF;
    migrationBuff.buffId = BUFFID_LANDAUS_CHOICE_MIGRATION_UP;
    migrationBuff.type = BUFF_DMG_MIGRATION_UP;
    migrationBuff.isChar = true;
    migrationBuff.value = mTable.getAggroAndMigrationBoostTables();
    migrationBuff.duration = -1;
    migrationBuff.stack = -1;
    migrationBuff.ableCount = -1;
    migrationBuff.durationType = DURATION_TYPE_FOREVER;

    character->addBuff(migrationBuff);

    BuffEntry aggroBuff = migrationBuff;
    aggroBuff.buffId = BUFFID_LANDAUS_CHOICE_AGGRO_UP;
    aggroBuff.type = BUFF_AGGRO_UP;
    aggroBuff.value = mTable.getAggroAndMigrationBoostTables();

    character->addBuff(aggroBuff);
}