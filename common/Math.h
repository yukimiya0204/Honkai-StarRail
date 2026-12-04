#pragma once
//@class : Math :
//
//@class : detail
// @@
//
//@class public
// @func : add
// @func : sub
// @func : mul
// @func : div
// @func : remainder
// @func : clamp
// @func : clampZero
// @func : clampOver

struct Math {
    template<typename T1, typename T2>
    T1* add(T1* a, T1* b) const {
        return a + b;
    }

    template<typename T1, typename T2>
    T1* sub(T1* a, T1* b) const {
        return a - b;
    }

    template<typename T1, typename T2>
    T1* mul(T1* a, T1* b) const {
        return a * b;
    }

    template<typename T1, typename T2>
    T1* div(T1* a, T1* b) const{
        return a / b;
    }

    template<typename T1, typename T2>
    T1* remainder(T1* a, T1* b) const{
        return a % b;
    }

    template<typename T1, typename T2>
    void clamp(T1* a, T2* threshold){
        clampZero(a);
        clampOver(a, threshold);
    }

    template<typename T1>
    void clampZero(T1* a) const {
        if(a < 0) a = 0;
    }

    template<typename T1, typename T2>
    void clampOver(T1* a, T2* b) const {
        if(a > b) a = b;
    }


};