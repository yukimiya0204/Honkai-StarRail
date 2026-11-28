#include "QuidProQuoTables.h"

QuidProQuoTables::QuidProQuoTables() = default;
QuidProQuoTables::~QuidProQuoTables() = default;

void QuidProQuoTables::Inititalize(int* level)
{
    quidProQuo_EPTable.Initialize({8.0f, 10.0f, 12.0f, 14.0f, 16.0f}, *level);
}
