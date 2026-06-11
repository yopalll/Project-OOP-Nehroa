#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include "Akun.h"
#include "utils.h"
using namespace std;

inline void registerAkun() {
    string nama, pin;
    long long saldoAwal;

    cout << "\n";
    printColored(" =================================================", COLOR_CYAN);
    printColored("              REGISTRASI AKUN BARU                ", COLOR_MAGENTA);
    printColored(" =================================================", COLOR_CYAN);
    cout << "  Nama Lengkap       : ";
    cin.ignore();
    getline(cin, nama);
    cout << "  Buat PIN (6 digit) : ";
    cin >> pin;
    cout << "  Saldo Awal (Rp)    : ";
    cin >> saldoAwal;
    printColored(" -------------------------------------------------", COLOR_CYAN);

    int jumlahAkun = 0;
    ifstream cek("akun.txt");
    string tmp;
    while (getline(cek, tmp)) {
        jumlahAkun++;
    }
    cek.close();

    string noRek = to_string(100000 + jumlahAkun + 1);

    ofstream file("akun.txt", ios::app);
    if (file.is_open()) {
        file << noRek << "|" << pin << "|" << nama << "|" << saldoAwal << "|0\n";
        file.close();
        printColored("  [OK] Registrasi Akun Berhasil!", COLOR_GREEN);
        cout << "  [i] Nomor Rekening Anda : " << COLOR_YELLOW << noRek << COLOR_RESET << "\n";
        printColored("  Gunakan nomor rekening di atas untuk masuk ke sistem.", COLOR_CYAN);
        printColored(" =================================================", COLOR_CYAN);
    } else {
        printColored("  [!] Gagal terhubung ke sistem penyimpanan!", COLOR_RED);
        printColored(" =================================================", COLOR_CYAN);
    }
}

inline Akun* loadAkun(string inputRek, string inputPin) {
    ifstream file("akun.txt");
    if (!file.is_open()) {
        printColored("\n [!] Database akun tidak ditemukan. Silakan registrasi terlebih dahulu.", COLOR_RED);
        return nullptr;
    }

    string baris;
    while (getline(file, baris)) {
        vector<string> token;
        string tmp = "";
        for (char c : baris) {
            if (c == '|') {
                token.push_back(tmp);
                tmp = "";
            } else {
                tmp += c;
            }
        }
        token.push_back(tmp);

        if ((token.size() == 4 || token.size() == 5) && token[0] == inputRek && token[1] == inputPin) {
            file.close();
            long long s = static_cast<long long>(stod(token[3]));
            long long p = (token.size() == 5) ? static_cast<long long>(stod(token[4])) : 0;
            return new Akun(token[0], token[1], token[2], s, p);
        }
    }
    file.close();
    return nullptr;
}
