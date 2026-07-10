#pragma once

#include <unordered_map>
#include <iostream>
#include <string>
#include <winsock2.h>
#include <windows.h>

inline const bool isDebug = true;
inline int icounter = 0;
inline int istep = 0;

inline const std::u8string_view varsintline        = u8"─";
inline const std::u8string_view varsintbranchright = u8"├";
inline const std::u8string_view varsintcorner      = u8"└";
inline const std::u8string_view varsintvertical    = u8"│";

inline std::unordered_map<int, int> printsequence;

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
    if (istep == 0) {
        printsequence.clear();
        icounter++;
        printsequence[0] = icounter;
    }

    istep += istepadd;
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

    istep += istepadd2;
    cleansequence();
}
