#pragma once

template<typename T1, typename T2>
struct Math {
    
    T1* (T1* a, T1* b) const {
        return a + b;
    }

    T1* sub(T1* a, T1* b) const {
        return a - b;
    }

    T1* mul(T1* a, T1* b) const {
        return a * b;
    }

    T1* div(T1* a, T1* b) const{
        return a / b;
    }

    T1* remainder(T1* a, T1* b) const{
        return a % b;
    }

    void clamp(T1* a, T2* threshold){
        clampZero(a);
        clampOver(a, threshold);
    }

    void clampZero(T1* a) const {
        if(a < 0) a = 0;
    }

    void clampOver(T1* a, T2* b) const {
        if(a > b) a = b;
    }


};