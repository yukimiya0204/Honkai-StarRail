#pragma once


struct Math {
    template<typename T1, typename T2>
    auto add(T1 a, T2 b) const {
        return a + b;
    }

    template<typename T1, typename T2>
    auto sub(T1 a, T2 b) const {
        return a - b;
    }

    template<typename T1, typename T2>
    auto mul(T1 a, T2 b) const {
        return a * b;
    }

};