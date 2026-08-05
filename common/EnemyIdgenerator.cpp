#include "EnemyIdGenerator.h"

static Unit_ID current_enemyId = 0;

Unit_ID get_next_enemyId() {
    return current_enemyId++;
}