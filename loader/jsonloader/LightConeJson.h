#pragma once

#include <string>
#include <vector>
#include <unordered_map>   // ← 追加

#include "..\JsonLoader.h"
#include "..\..\lightcone\Lightcone.h"
//@class : LightconeJson :
//
//@class : detail
// @@
//
//@class public
// @func : loadlightcone
// @func : loadlightconeByKey

class LightconeJson : public JsonLoader{
public:
    //光円錐を読み込む
    static Lightcone loadlightcone(co//@class : LightconeJson :
//
//@class : detail
// @@
//
//@class public

nst std::string& Character);
    static Lightcone loadlightconeByKey(const std::string& key);
};