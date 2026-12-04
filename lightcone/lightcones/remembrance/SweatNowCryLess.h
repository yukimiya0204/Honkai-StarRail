#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/remembrance/sweatNowCryLessTables/SweatNowCryLessTables.h"
//@class : SweatNowCryLess :
//
//@class : detail
// @@
//
//@class public

class SweatNowCryLess : public Lightcone {
public:
    SweatNowCryLess(int rank);
private:
  SweatNowCryLessTables mTable;
};