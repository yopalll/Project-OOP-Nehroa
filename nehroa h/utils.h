#pragma once
#include <iostream>
#include <string>
#include <limits>
#include "colors.h"
using namespace std;

inline void printColored(string message, string color, bool newLine = true) {
    cout << color << message << COLOR_RESET;
    if (newLine) cout << "\n";
}

inline void tekanUntukLanjut() {
    cout << "\nTekan enter saja untuk lanjut...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string lanjut;
    getline(cin, lanjut);
}

inline string formatRupiah(long long nominal) {
    if (nominal == 0) return "Rp 0";
    string s = to_string(nominal);
    string hasil = "";
    int count = 0;
    for (int i = (int)s.length() - 1; i >= 0; i--) {
        hasil = s[i] + hasil;
        count++;
        if (count % 3 == 0 && i != 0) {
            hasil = "." + hasil;
        }
    }
    return "Rp " + hasil;
}
