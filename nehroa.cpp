#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

const string COLOR_RESET   = "\033[0m";
const string COLOR_BOLD    = "\033[1m";
const string COLOR_GREEN   = "\033[1;32m"; 
const string COLOR_RED     = "\033[1;31m"; 
const string COLOR_YELLOW  = "\033[1;33m"; 
const string COLOR_CYAN    = "\033[1;36m"; 
const string COLOR_MAGENTA = "\033[1;35m"; 

void printColored(string message, string color, bool newLine = true) {
    cout << color << message << COLOR_RESET;
    if (newLine) cout << endl;
}

string formatRupiah(long long nominal) {
    if (nominal == 0) return "Rp 0";
    string s = to_string(nominal);
    string hasil = "";
    int count = 0;
    for (int i = s.length() - 1; i >= 0; i--) {
        hasil = s[i] + hasil;
        count++;
        if (count % 3 == 0 && i != 0) {
            hasil = "." + hasil;
        }
    }
    return "Rp " + hasil;
}

class BankSystem {
public:
    virtual void cekDataDiri() = 0;
    virtual ~BankSystem() {}
};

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

void registerAkun() {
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

Akun* loadAkun(string inputRek, string inputPin) {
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

void menuATM(Akun* user) {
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
                break;
            case 2: {
                cout << "\n Masukkan nominal setor: Rp ";
                cin >> nominal;
                long long sebelum = user->getSaldo();
                *user += nominal;
                if (user->getSaldo() > sebelum) {
                    user->simpanKeFile(); 
                }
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