#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/remembrance/theFlowerRemembersTables/TheFlowerRemembersTables.h"
//@class : TheFlowerRemembers :
//
//@class : detail
// @@
//
//@class public

class TheFlowerRemembers : public Lightcone {
public:
    TheFlowerRemembers(int rank);
private:
    TheFlowerRemembersTables mTable;
};