#pragma once
#include <iostream>
#include "Akun.h"
#include "utils.h"
using namespace std;

inline void menuATM(Akun* user) {
    BankSystem* poly = user;
    int pilihan;

    do {
        cout << "\n";
        printColored(" =================================================", COLOR_CYAN);
        printColored("               MENU BANK NEHROA               ", COLOR_MAGENTA);
        printColored(" =================================================", COLOR_CYAN);
        cout << "  [" << COLOR_YELLOW << "1" << COLOR_RESET << "] Cek Saldo Terkini\n";
        cout << "  [" << COLOR_YELLOW << "2" << COLOR_RESET << "] Setor Tunai (Minimal " << COLOR_GREEN << formatRupiah(50000) << COLOR_RESET << ")\n";
        cout << "  [" << COLOR_YELLOW << "3" << COLOR_RESET << "] Tarik Tunai (Ada Biaya Admin)\n";
        cout << "  [" << COLOR_YELLOW << "4" << COLOR_RESET << "] Layanan Pinjaman Bank\n";
        cout << "  [" << COLOR_YELLOW << "5" << COLOR_RESET << "] Informasi Data Diri\n";
        cout << "  [" << COLOR_YELLOW << "6" << COLOR_RESET << "] Keluar Masuk (Logout)\n";
        printColored(" -------------------------------------------------", COLOR_CYAN);
        cout << "  Pilih Menu (1-6) : ";
        cin >> pilihan;

        long long nominal;
        switch (pilihan) {
            case 1:
                cout << "\n";
                printColored(" [INFO] Saldo Anda saat ini: " + formatRupiah(user->getSaldo()), COLOR_GREEN);
                tekanUntukLanjut();
                break;
            case 2: {
                cout << "\n Masukkan nominal setor: Rp ";
                cin >> nominal;
                long long sebelum = user->getSaldo();
                *user += nominal;
                if (user->getSaldo() > sebelum) {
                    user->simpanKeFile();
                }
                tekanUntukLanjut();
                break;
            }
            case 3: {
                cout << "\n Masukkan nominal tarik: Rp ";
                cin >> nominal;
                long long sebelum = user->getSaldo();
                *user -= nominal;
                if (user->getSaldo() < sebelum) {
                    user->simpanKeFile();
                }
                tekanUntukLanjut();
                break;
            }
            case 4: {
                int pilPinjaman;
                cout << "\n";
                printColored(" =================================================", COLOR_CYAN);
                printColored("            MENU LAYANAN PINJAMAN BANK            ", COLOR_MAGENTA);
                printColored(" =================================================", COLOR_CYAN);
                cout << "  Sanggutan Utang Anda : " << COLOR_RED << formatRupiah(user->getPinjaman()) << COLOR_RESET << "\n";
                printColored(" -------------------------------------------------", COLOR_CYAN);
                cout << "  [" << COLOR_YELLOW << "1" << COLOR_RESET << "] Ajukan Pinjaman Baru\n";
                cout << "  [" << COLOR_YELLOW << "2" << COLOR_RESET << "] Bayar / Cicil Pinjaman\n";
                cout << "  [" << COLOR_YELLOW << "3" << COLOR_RESET << "] Kembali ke Menu Utama\n";
                printColored(" -------------------------------------------------", COLOR_CYAN);
                cout << "  Pilihan Anda : ";
                cin >> pilPinjaman;

                if (pilPinjaman == 1) {
                    cout << "  Masukkan nominal pengajuan pinjaman: Rp ";
                    cin >> nominal;
                    user->ajukanPinjaman(nominal);
                    user->simpanKeFile();
                } else if (pilPinjaman == 2) {
                    if (user->getPinjaman() <= 0) {
                        cout << "\n";
                        printColored(" [INFO] Anda tidak memiliki tanggungan pinjaman aktif.", COLOR_GREEN);
                    } else {
                        cout << "  Masukkan nominal pembayaran utang: Rp ";
                        cin >> nominal;
                        user->bayarPinjaman(nominal);
                        user->simpanKeFile();
                    }
                }
                break;
            }
            case 5:
                poly->cekDataDiri();
                tekanUntukLanjut();
                break;
            case 6:
                cout << "\n";
                printColored(" [INFO] Logout berhasil. Terima kasih.", COLOR_GREEN);
                cout << " Memproses pencetakan laporan fisik...\n";
                break;
            default:
                cout << "\n";
                printColored(" [!] Pilihan menu tidak valid!", COLOR_RED);
        }
    } while (pilihan != 6);
}
