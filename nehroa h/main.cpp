#include <iostream>
#include "auth.h"
#include "menu.h"
using namespace std;

int main() {
    int pilihan;
    do {
        cout << "\n";
        printColored(" =================================================", COLOR_CYAN);
        printColored("           SELAMAT DATANG DI BANK NEHROA          ", COLOR_MAGENTA);
        printColored(" =================================================", COLOR_CYAN);
        cout << "  [" << COLOR_YELLOW << "1" << COLOR_RESET << "] Registrasi Akun Baru\n";
        cout << "  [" << COLOR_YELLOW << "2" << COLOR_RESET << "] Masuk ke Sistem (Login)\n";
        cout << "  [" << COLOR_YELLOW << "3" << COLOR_RESET << "] Keluar Aplikasi\n";
        printColored(" -------------------------------------------------", COLOR_CYAN);
        cout << "  Masukkan Pilihan Anda (1-3) : ";
        cin >> pilihan;

        if (pilihan == 1) {
            registerAkun();
        } else if (pilihan == 2) {
            string inputRek, inputPin;
            cout << "\n";
            printColored(" =================================================", COLOR_CYAN);
            printColored("                 LOGIN NASABAH                    ", COLOR_MAGENTA);
            printColored(" =================================================", COLOR_CYAN);
            cout << "  No. Rekening : ";
            cin >> inputRek;
            cout << "  PIN Anda     : ";
            cin >> inputPin;
            printColored(" -------------------------------------------------", COLOR_CYAN);

            Akun* user = loadAkun(inputRek, inputPin);
            if (user != nullptr) {
                printColored("  [OK] Akses diterima. Selamat datang kembali!", COLOR_GREEN);
                menuATM(user);
                delete user;
            } else {
                printColored("  [!] Nomor Rekening atau PIN Anda salah!", COLOR_RED);
                printColored(" =================================================", COLOR_CYAN);
            }
        } else if (pilihan == 3) {
            cout << "\n";
            printColored(" =================================================", COLOR_CYAN);
            printColored("   Terima kasih telah menggunakan Bank Nehroa.   ", COLOR_MAGENTA);
            printColored(" =================================================", COLOR_CYAN);
        } else {
            cout << "\n";
            printColored(" [!] Pilihan tidak tersedia!", COLOR_RED);
        }
    } while (pilihan != 3);

    return 0;
}
