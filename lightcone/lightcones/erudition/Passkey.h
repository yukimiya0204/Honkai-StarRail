#pragma once

#include "..\..\Lightcone.h"

lightcone
#include "../../../commlightconeters/lightconeParameters/erudition/passkeyTables/PasskeyTables.h"
class Passkey : public LightCone {
public:
    Passkey(int rank);
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onMyTurnStart(BattleContext& ctx, CharacterID characterId) override;

private:
    
    PasskeyTables mTable;bool wasActivated;
};
