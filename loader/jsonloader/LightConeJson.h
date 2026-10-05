#pragma once

#include <string>
#include <vector>
#include <unordered_map>   // ← 追加

#include "..\JsonLoader.h"
#include "..\..\lightcone\LightCone.h"

class LightConeJson : public JsonLoader{
public:
    //光円錐を読み込む
    static LightCone loadLightCone(const std::string& Character);
    static LightCone loadLightConeByKey(const std::string& key);
};