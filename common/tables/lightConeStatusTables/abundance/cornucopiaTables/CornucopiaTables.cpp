#include "CornucopiaTables.h"

CornucopiaTables::CornucopiaTables() = default;
CornucopiaTables::~CornucopiaTables() = default;

void CornucopiaTables::Inititalize(int* level)
{
    Cornucopia_HealingBoostTable.Initialize({0.12f, 0.15f, 0.18f, 0.21f, 0.24f}, *level);
}
