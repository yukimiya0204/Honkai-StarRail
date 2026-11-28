#include <fstream>

#include "LightconeJson.h"

Lightcone LightconeJson::loadlightcone(
    const std::string& character
){
    Lightcone data;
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
    try {
        file >> j;
    } catch(...) {
        return data;
    }

    for(const auto& item : j["lightcones"]){
        if(item.value("owner", "") != character) continue;

        data.name        = item.value("name", "");
        data.classkey    = item.value("classkey", "");
        data.rank        = item.value("rank", 1);
        data.level       = item.value("level", 80);

        data.baseStatus.hp        = item.value("Hp", 0);
        data.baseStatus.CurrentHp = data.baseStatus.MaxHp;
        data.baseStatus.Atk       = item.value("Atk", 0);
        data.baseStatus.Def       = item.value("Def", 0);

        printf("[JsonLoader] %s の光円錐 %s を読み込みました\n",
            character.c_str(), data.name.c_str());
        break;
    }

    return data;
}

Lightcone LightconeJson::loadlightconeByKey(const std::string& key) {
    Lightcone data;
    data.name        = "";
    data.classkey    = "";
    data.rank        = 1;
    data.level       = 80;
    data.baseStatus  = Status_zero();

    if (key.empty()) return data;

    std::ifstream file(dataPath("lightcones.json"));
    if(!file.is_open()){
        printf("[JsonLoader] lightcones.json が開けない\n");
        return data;
    }

    json j;
    try {
        file >> j;
    } catch(...) {
        return data;
    }

    for(const auto& item : j["lightcones"]){
        const std::string itemName = item.value("name", "");
        const std::string itemClasskey = item.value("classkey", "");
        if (key != itemName && key != itemClasskey) continue;

        data.name        = itemName;
        data.classkey    = itemClasskey;
        data.rank        = item.value("rank", 1);
        data.level       = item.value("level", 80);

        data.baseStatus.hp        = item.value("Hp", 0);
        data.baseStatus.CurrentHp = data.baseStatus.MaxHp;
        data.baseStatus.Atk       = item.value("Atk", 0);
        data.baseStatus.Def       = item.value("Def", 0);

        printf("[JsonLoader] key=%s の光円錐 %s を読み込みました\n",
            key.c_str(), data.name.c_str());
        break;
    }

    return data;
}
