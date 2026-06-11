#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "BankSystem.h"
#include "utils.h"
using namespace std;

class Akun : public BankSystem {
protected:
    string noRekening;
    string pin;
    long long saldo;
    string nama;
    long long pinjaman;

private:
    vector<long long> riwayatSetor;
    vector<long long> riwayatTarik;

public:
    Akun(string rek, string p, string n, long long s, long long pinj = 0) {
        noRekening = rek;
        pin        = p;
        nama       = n;
        saldo      = s;
        pinjaman   = pinj;
    }

    ~Akun() override {
        ofstream fileAcc("laporanAcc.txt");
        if (fileAcc.is_open()) {
            fileAcc << "No. Rekening : " << noRekening << "\n";
            fileAcc << "PIN          : " << pin << "\n";
            fileAcc.close();
        }

        ofstream fileTeller("laporanTeller.txt");
        if (fileTeller.is_open()) {
            fileTeller << "Laporan keuangan yang telah dilakukan oleh " << noRekening << "\n";
            fileTeller << "Penyetoran :\n";
            for (long long val : riwayatSetor) {
                fileTeller << "- " << formatRupiah(val) << "\n";
            }
            fileTeller << "\nPenarikan :\n";
            for (long long val : riwayatTarik) {
                fileTeller << "- " << formatRupiah(val) << "\n";
            }
            fileTeller.close();
        }
    }

    string getNoRekening() { return noRekening; }
    string getPin()        { return pin; }
    string getNama()       { return nama; }
    long long getSaldo()   { return saldo; }
    long long getPinjaman() { return pinjaman; }

    bool login(string inputRek, string inputPin) {
        return (noRekening == inputRek && pin == inputPin);
    }

    Akun& operator+=(long long nominal) {
        if (nominal < 50000) {
            printColored("\n [!] GAGAL: Minimal setoran adalah " + formatRupiah(50000) + "!", COLOR_RED);
            return *this;
        }
        saldo += nominal;
        riwayatSetor.push_back(nominal);
        printColored("\n [OK] SUKSES: Penyetoran dana berhasil.", COLOR_GREEN);
        return *this;
    }

    Akun& operator-=(long long nominal) {
        const long long BIAYA_ADMIN = 2500;
        if (nominal < 50000) {
            printColored("\n [!] GAGAL: Minimal penarikan adalah " + formatRupiah(50000) + "!", COLOR_RED);
            return *this;
        }

        long long totalDibutuhkan = nominal + BIAYA_ADMIN;

        if (saldo >= totalDibutuhkan) {
            saldo -= totalDibutuhkan;
            riwayatTarik.push_back(nominal);
            printColored("\n [OK] SUKSES: Penarikan tunai berhasil diproses.", COLOR_GREEN);
            cout << "  Rincian Transaksi:\n";
            cout << "  - Nominal Tarik   : " << COLOR_YELLOW << formatRupiah(nominal) << COLOR_RESET << "\n";
            cout << "  - Biaya Admin     : " << COLOR_YELLOW << formatRupiah(BIAYA_ADMIN) << COLOR_RESET << "\n";
            printColored("  -------------------------------------------------", COLOR_CYAN);
            cout << "  Total Terpotong   : " << COLOR_RED << formatRupiah(totalDibutuhkan) << COLOR_RESET << "\n";
        } else {
            string msg = "\n [!] GAGAL: Saldo tidak mencukupi! (Dibutuhkan " + formatRupiah(totalDibutuhkan) + " termasuk admin)";
            printColored(msg, COLOR_RED);
        }
        return *this;
    }

    void ajukanPinjaman(long long nominal) {
        if (nominal <= 0) {
            printColored("\n [!] GAGAL: Nominal pengajuan tidak valid!", COLOR_RED);
            return;
        }
        saldo += nominal;
        pinjaman += nominal;
        string msg = "\n [OK] SUKSES: Pinjaman sebesar " + formatRupiah(nominal) + " telah dicairkan ke rekening Anda.";
        printColored(msg, COLOR_GREEN);
    }

    void bayarPinjaman(long long nominal) {
        if (nominal <= 0) {
            printColored("\n [!] GAGAL: Nominal pembayaran tidak valid!", COLOR_RED);
            return;
        }
        if (nominal > pinjaman) {
            string msg = "\n [!] GAGAL: Pembayaran melebihi sisa pinjaman! (Sisa utang: " + formatRupiah(pinjaman) + ")";
            printColored(msg, COLOR_RED);
            return;
        }
        if (saldo >= nominal) {
            saldo -= nominal;
            pinjaman -= nominal;
            string msg = "\n [OK] SUKSES: Pembayaran pinjaman sebesar " + formatRupiah(nominal) + " berhasil diproses!";
            printColored(msg, COLOR_GREEN);
        } else {
            printColored("\n [!] GAGAL: Saldo utama Anda tidak mencukupi untuk melakukan pembayaran ini.", COLOR_RED);
        }
    }

    void cetakResi(long long nominal) {
        cout << "\n";
        printColored(" -------------------------------------------------", COLOR_CYAN);
        cout << " [RESI] Transaksi sebesar " << COLOR_YELLOW << formatRupiah(nominal) << COLOR_RESET << " berhasil.\n";
        printColored(" -------------------------------------------------", COLOR_CYAN);
    }

    void cetakResi(long long nominal, string jenisTransaksi) {
        cout << "\n";
        printColored(" -------------------------------------------------", COLOR_CYAN);
        cout << " [RESI] " << COLOR_BOLD << jenisTransaksi << COLOR_RESET << " sebesar " << COLOR_YELLOW << formatRupiah(nominal) << COLOR_RESET << " sukses.\n";
        printColored(" -------------------------------------------------", COLOR_CYAN);
    }

    void cekDataDiri() override {
        cout << "\n";
        printColored(" =================================================", COLOR_CYAN);
        printColored("               DATA DIRI NASABAH                  ", COLOR_MAGENTA);
        printColored(" =================================================", COLOR_CYAN);
        cout << "  Nama Lengkap   : " << COLOR_YELLOW << nama << COLOR_RESET << "\n";
        cout << "  No. Rekening   : " << COLOR_YELLOW << noRekening << COLOR_RESET << "\n";
        cout << "  Saldo Utama    : " << COLOR_GREEN  << formatRupiah(saldo) << COLOR_RESET << "\n";
        cout << "  Total Pinjaman : " << COLOR_RED    << formatRupiah(pinjaman) << COLOR_RESET << "\n";
        printColored(" =================================================", COLOR_CYAN);
    }

    void simpanKeFile() {
        vector<string> baris;
        ifstream fileIn("akun.txt");
        string line;
        bool found = false;

        while (getline(fileIn, line)) {
            string token = line.substr(0, line.find('|'));
            if (token == noRekening) {
                baris.push_back(noRekening + "|" + pin + "|" + nama + "|" + to_string(saldo) + "|" + to_string(pinjaman));
                found = true;
            } else {
                baris.push_back(line);
            }
        }
        fileIn.close();

        if (!found) {
            baris.push_back(noRekening + "|" + pin + "|" + nama + "|" + to_string(saldo) + "|" + to_string(pinjaman));
        }

        ofstream fileOut("akun.txt");
        for (const auto& b : baris) {
            fileOut << b << "\n";
        }
        fileOut.close();
    }
};
