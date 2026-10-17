#pragma once

#include <string>
#include <vector>
#include <unordered_map>   // ← 追加

#include "..\JsonLoader.h"
#include "..\..\lightcone\Lightcone.h"

class lightconeJson : public JsonLoader{
public:
    //光円錐を読み込む
    static lightcone loadlightcone(const std::string& Character);
    static lightcone loadlightconeByKey(const std::string& key);
};