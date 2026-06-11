#pragma once
// Logika bisnis murni — tidak ada dependensi Win32

#include <string>
#include <vector>
#include <fstream>
using namespace std;

// ── Format angka ke Rupiah ────────────────────────────────────────────────────
inline string formatRupiah(long long n) {
    if (!n) return "Rp 0";
    string s = to_string(n), r;
    int c = 0;
    for (int i = (int)s.size()-1; i >= 0; i--) {
        r = s[i] + r;
        if (++c % 3 == 0 && i) r = "." + r;
    }
    return "Rp " + r;
}

// ── Hasil transaksi ───────────────────────────────────────────────────────────
struct TxResult { bool ok; string msg; };

// ── Abstract interface (polimorfisme) ─────────────────────────────────────────
class BankSystem {
public:
    virtual void cekDataDiri() = 0;
    virtual ~BankSystem() {}
};

// ── Kelas Akun ────────────────────────────────────────────────────────────────
class Akun : public BankSystem {
protected:
    string rek, pin, nama;
    long long saldo, pinj;
private:
    vector<long long> rS, rT;   // riwayat setor / tarik
public:
    Akun(string r, string p, string n, long long s, long long pj = 0)
        : rek(r), pin(p), nama(n), saldo(s), pinj(pj) {}

    ~Akun() override {
        // Cetak laporan saat akun dihapus (logout / keluar)
        ofstream fa("laporanAcc.txt");
        if (fa) { fa << "No. Rekening : " << rek << "\nPIN          : " << pin << "\n"; }

        ofstream ft("laporanTeller.txt");
        if (ft) {
            ft << "Laporan keuangan: " << rek << "\nPenyetoran:\n";
            for (auto v : rS) ft << "- " << formatRupiah(v) << "\n";
            ft << "\nPenarikan:\n";
            for (auto v : rT) ft << "- " << formatRupiah(v) << "\n";
        }
    }

    string    getRek()   const { return rek; }
    string    getNama()  const { return nama; }
    long long getSaldo() const { return saldo; }
    long long getPinj()  const { return pinj; }

    void cekDataDiri() override {}   // implementasi di GUI

    TxResult setor(long long n) {
        if (n < 50000) return {false, "Minimal setoran adalah " + formatRupiah(50000) + "!"};
        saldo += n;
        rS.push_back(n);
        return {true, "Setoran " + formatRupiah(n) + " berhasil!"};
    }

    TxResult tarik(long long n) {
        const long long ADM = 2500;
        if (n < 50000) return {false, "Minimal penarikan adalah " + formatRupiah(50000) + "!"};
        long long tot = n + ADM;
        if (saldo < tot)
            return {false, "Saldo tidak cukup! Butuh " + formatRupiah(tot)
                         + " (termasuk admin " + formatRupiah(ADM) + ")"};
        saldo -= tot;
        rT.push_back(n);
        return {true, "Penarikan "    + formatRupiah(n)   + " berhasil!\n"
                      "Biaya admin  : " + formatRupiah(ADM) + "\n"
                      "Total dipotong: " + formatRupiah(tot)};
    }

    TxResult ajukanPinj(long long n) {
        if (n <= 0) return {false, "Nominal tidak valid!"};
        saldo += n; pinj += n;
        return {true, "Pinjaman " + formatRupiah(n) + " dicairkan ke rekening Anda!"};
    }

    TxResult bayarPinj(long long n) {
        if (n <= 0) return {false, "Nominal tidak valid!"};
        if (n > pinj) return {false, "Melebihi sisa pinjaman! (Sisa: " + formatRupiah(pinj) + ")"};
        if (saldo < n) return {false, "Saldo tidak cukup untuk pembayaran ini!"};
        saldo -= n; pinj -= n;
        return {true, "Pembayaran pinjaman " + formatRupiah(n) + " berhasil!"};
    }

    // Simpan perubahan ke akun.txt
    void simpan() {
        vector<string> lines;
        ifstream fi("akun.txt");
        string l; bool found = false;
        while (getline(fi, l)) {
            string t = l.substr(0, l.find('|'));
            if (t == rek) {
                lines.push_back(rek+"|"+pin+"|"+nama+"|"+to_string(saldo)+"|"+to_string(pinj));
                found = true;
            } else lines.push_back(l);
        }
        fi.close();
        if (!found)
            lines.push_back(rek+"|"+pin+"|"+nama+"|"+to_string(saldo)+"|"+to_string(pinj));
        ofstream fo("akun.txt");
        for (auto& x : lines) fo << x << "\n";
    }
};

// ── Free functions untuk file akun.txt ───────────────────────────────────────
static Akun* loadAkun(const string& r, const string& p) {
    ifstream f("akun.txt"); if (!f) return nullptr;
    string line;
    while (getline(f, line)) {
        vector<string> tok; string tmp;
        for (char c : line) {
            if (c == '|') { tok.push_back(tmp); tmp.clear(); }
            else tmp += c;
        }
        tok.push_back(tmp);
        if ((tok.size() == 4 || tok.size() == 5) && tok[0] == r && tok[1] == p) {
            long long s  = (long long)stod(tok[3]);
            long long pj = tok.size() == 5 ? (long long)stod(tok[4]) : 0;
            return new Akun(tok[0], tok[1], tok[2], s, pj);
        }
    }
    return nullptr;
}

static string regAkun(const string& nama, const string& pin, long long s) {
    int n = 0; ifstream f("akun.txt"); string tmp;
    while (getline(f, tmp)) n++;
    string rek = to_string(100000 + n + 1);
    ofstream fo("akun.txt", ios::app); if (!fo) return "";
    fo << rek << "|" << pin << "|" << nama << "|" << s << "|0\n";
    return rek;
}
