#pragma once

#include <unordered_map>
#include <iostream>
#include <string>

inline const bool isDebug = true;
inline int icounter = 0;
inline int istep = 0;

inline const std::u8string_view varsintline        = u8"─";
inline const std::u8string_view varsintbranchright = u8"├";
inline const std::u8string_view varsintcorner      = u8"└";
inline const std::u8string_view varsintvertical    = u8"│";

inline std::unordered_map<int, int> printsequence;

enum StepProto {
    StepToZero = -100,
};

template <typename T>
inline std::string stringprep(const T& val) {
    return std::to_string(val);
}

inline void cleansequence() {
    std::erase_if(printsequence, [](const auto& item) { 
        return item.first > istep; 
    });
}

inline void printshift(const int& shift) {
    istep+=shift;
    if (istep == 0) {
        printsequence.clear();
        printsequence[0] = icounter;
    }
    cleansequence();
}

inline void print(const std::string& str, const int& istepadd = 0, const int& istepadd2 = 0) {
    if (istep == 0 || istepadd == -99) {
        printsequence.clear();
        icounter++;
        printsequence[0] = icounter;
    }

    if (istepadd == StepToZero) istep = 0; else istep += istepadd;
    if (istep != 0) printsequence[istep]++;

    if (istep > 0) {
        for (int i = 0; i < istep; ++i) {
            std::cout << reinterpret_cast<const char*>(varsintvertical.data()) << "  ";
        }
    }

    if (istep == 0) {
        std::cout << reinterpret_cast<const char*>(varsintbranchright.data());
    } else {
        std::cout << reinterpret_cast<const char*>(varsintbranchright.data()) 
                  << reinterpret_cast<const char*>(varsintline.data());
    }

    std::cout << " " << printsequence[istep] << ": " << str << '\n';

    if (istepadd2 == StepToZero) istep = 0; else istep += istepadd2;
    cleansequence();
}

inline void printd(const std::string& str, const int& istepadd = 0, const int& istepadd2 = 0) {
    print(str, istepadd, istepadd2);
}
