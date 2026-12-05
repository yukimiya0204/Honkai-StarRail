#pragma once

//@class : lightconeTable 
//
//@class : detail
// @@
//
//@class public
// @func : Inititalize

class lightconeTable {
public:
    virtual void Inititalize(int* level) = 0;
protected:
    int* level;
};
