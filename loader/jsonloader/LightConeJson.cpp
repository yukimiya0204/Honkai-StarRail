#include <fstream>

#include "LightConeJson.h"


LightCone LightConeJson::loadLightCone(
    const std::string& character
){
    LightCone data;
    data.name        = "";
    data.classkey    = "";
    data.rank        = 1;
    data.level       = 80;
    data.baseStatus  = Status_zero();

    std::ifstream file(dataPath("lightcones.json"));
    if(!file.is_open()){
        printf("[JsonLoader] lightcones.json が開けない\n");
        return data;
    }

    json j;
    try { file >> j; } catch(...) { return data; }

    for(const auto& item : j["lightcones"]){

        // ownerが一致しないものはスキップ（relicsと同じ）
        if(item.value("owner", "") != character) continue;

        data.name  = item.value("name",  "");
        data.classkey = item.value("classkey",  "");
        data.rank  = item.value("rank",  1);
        data.level = item.value("level", 80);

        data.baseStatus.MaxHp   = item.value("MaxHp", 0);
        data.baseStatus.CurrentHp = data.baseStatus.MaxHp;
        data.baseStatus.Atk     = item.value("Atk",   0);
        data.baseStatus.Def     = item.value("Def",   0);

        printf("[JsonLoader] %s の光円錐 %s を読み込みました\n",
            character.c_str(), data.name.c_str());

        break;   // 1キャラ1個なのでみつかったら終了
    }

    return data;
}