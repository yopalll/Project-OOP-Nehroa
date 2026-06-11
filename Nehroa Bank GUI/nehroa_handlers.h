#pragma once
// Input popup, login/register, dan semua handler transaksi

#include "nehroa_pages.h"

// ═══════════════════════════════════════════════════════════════════════════════
// INPUT POPUP — jendela modal kecil untuk memasukkan nominal
// ═══════════════════════════════════════════════════════════════════════════════

static LRESULT CALLBACK InputProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    static HWND hLbl, hEdt, hOk, hCan;
    switch (msg) {
    case WM_CREATE: {
        auto* cs = (CREATESTRUCT*)lp;
        const wchar_t* prompt = (const wchar_t*)cs->lpCreateParams;
        hLbl = CreateWindow(L"STATIC", prompt,
            WS_CHILD|WS_VISIBLE|SS_LEFT, 12,10,296,44, hwnd,NULL,hInst,NULL);
        hEdt = CreateWindowEx(WS_EX_CLIENTEDGE, L"EDIT", L"",
            WS_CHILD|WS_VISIBLE|ES_AUTOHSCROLL,
            12,58,296,28, hwnd,(HMENU)(UINT_PTR)IP_EDT,hInst,NULL);
        hOk  = CreateWindow(L"BUTTON", L"OK",
            WS_CHILD|WS_VISIBLE|BS_DEFPUSHBUTTON,
            12, 98,138,30, hwnd,(HMENU)(UINT_PTR)IP_OK,    hInst,NULL);
        hCan = CreateWindow(L"BUTTON", L"Batal",
            WS_CHILD|WS_VISIBLE,
            170,98,138,30, hwnd,(HMENU)(UINT_PTR)IP_CANCEL,hInst,NULL);
        if (hFnorm) {
            SendMessage(hLbl, WM_SETFONT, (WPARAM)hFnorm, TRUE);
            SendMessage(hEdt, WM_SETFONT, (WPARAM)hFnorm, TRUE);
            SendMessage(hOk,  WM_SETFONT, (WPARAM)hFnorm, TRUE);
            SendMessage(hCan, WM_SETFONT, (WPARAM)hFnorm, TRUE);
        }
        SetFocus(hEdt);
        break;
    }
    case WM_COMMAND:
        if (LOWORD(wp) == IP_OK) {
            wchar_t buf[256] = {};
            GetWindowText(hEdt, buf, 256);
            // Bersihkan pemisah ribuan dan prefix "Rp"
            wstring v = buf;
            v.erase(remove(v.begin(), v.end(), L'.'), v.end());
            v.erase(remove(v.begin(), v.end(), L','), v.end());
            v.erase(remove(v.begin(), v.end(), L' '), v.end());
            if (v.size() >= 2 && v[0] == L'R' && v[1] == L'p') v = v.substr(2);
            gInputResult = v;
            gInputOk = true;
            DestroyWindow(hwnd);
        } else if (LOWORD(wp) == IP_CANCEL) {
            gInputOk = false;
            DestroyWindow(hwnd);
        }
        break;
    case WM_CLOSE:
        gInputOk = false;
        DestroyWindow(hwnd);
        break;
    case WM_DESTROY:
        hInputDlg = NULL;
        break;
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

// Tampilkan popup dan tunggu input nominal; return false jika dibatalkan
static bool showInput(const wchar_t* title, const wchar_t* prompt, long long& out) {
    gInputOk = false;
    gInputResult.clear();

    RECT r; GetWindowRect(hMain, &r);
    int cx = (r.left + r.right)  / 2 - 160;
    int cy = (r.top  + r.bottom) / 2 - 75;

    hInputDlg = CreateWindowEx(WS_EX_DLGMODALFRAME|WS_EX_TOPMOST,
        L"_NehrInput", title,
        WS_POPUP|WS_CAPTION|WS_SYSMENU,
        cx, cy, 320, 148, hMain, NULL, hInst, (LPVOID)prompt);

    if (!hInputDlg) return false;
    ShowWindow(hInputDlg, SW_SHOW);
    UpdateWindow(hInputDlg);
    EnableWindow(hMain, FALSE);

    MSG msg;
    while (hInputDlg) {
        BOOL ret = GetMessage(&msg, NULL, 0, 0);
        if (ret <= 0) { if (ret == 0) PostQuitMessage(0); break; }
        if (!IsDialogMessage(hInputDlg, &msg)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    EnableWindow(hMain, TRUE);
    SetForegroundWindow(hMain);
    if (!gInputOk) return false;

    try   { out = stoll(gInputResult); return out > 0; }
    catch (...) {
        MessageBox(hMain, L"Masukkan angka yang valid!", L"Input Tidak Valid",
                   MB_OK|MB_ICONWARNING);
        return false;
    }
}

// ═══════════════════════════════════════════════════════════════════════════════
// HANDLER AKSI — dipanggil dari WndProc saat tombol diklik
// ═══════════════════════════════════════════════════════════════════════════════

static void doLogin() {
    wchar_t r[64]={}, p[64]={};
    GetWindowText(hl_eRek, r, 64);
    GetWindowText(hl_ePin, p, 64);
    if (!r[0] || !p[0]) {
        MessageBox(hMain, L"Isi Nomor Rekening dan PIN!", L"Peringatan",
                   MB_OK|MB_ICONWARNING);
        return;
    }
    Akun* u = loadAkun(toN(r), toN(p));
    if (u) {
        delete gUser; gUser = u;
        showPage(PG_DASHBOARD);
    } else {
        MessageBox(hMain, L"Nomor Rekening atau PIN salah!", L"Login Gagal",
                   MB_OK|MB_ICONERROR);
    }
}

static void doRegister() {
    wchar_t n[128]={}, p[32]={}, s[32]={};
    GetWindowText(hr_eNama,  n, 128);
    GetWindowText(hr_ePin,   p,  32);
    GetWindowText(hr_eSaldo, s,  32);
    if (!n[0] || !p[0] || !s[0]) {
        MessageBox(hMain, L"Semua field harus diisi!", L"Peringatan",
                   MB_OK|MB_ICONWARNING);
        return;
    }
    if (wcslen(p) != 6) {
        MessageBox(hMain, L"PIN harus tepat 6 digit!", L"Peringatan",
                   MB_OK|MB_ICONWARNING);
        return;
    }
    long long sal = 0;
    try { sal = stoll(toN(s)); }
    catch (...) {
        MessageBox(hMain, L"Saldo awal tidak valid!", L"Peringatan",
                   MB_OK|MB_ICONWARNING);
        return;
    }
    string rek = regAkun(toN(n), toN(p), sal);
    if (!rek.empty()) {
        wstring msg = L"Akun berhasil dibuat!\n\nNomor Rekening Anda:\n\n  "
                    + toW(rek) + L"\n\nSimpan nomor ini untuk login.";
        MessageBox(hMain, msg.c_str(), L"Registrasi Berhasil!", MB_OK|MB_ICONINFORMATION);
        showPage(PG_WELCOME);
    } else {
        MessageBox(hMain, L"Gagal membuat akun!", L"Error", MB_OK|MB_ICONERROR);
    }
}

static void doSetor() {
    long long n = 0;
    if (!showInput(L"Setor Tunai", L"Masukkan nominal setoran\n(Minimal Rp 50.000):", n)) return;
    TxResult r = gUser->setor(n);
    if (r.ok) { gUser->simpan(); updateDash(); }
    MessageBox(hMain, toW(r.msg).c_str(),
               r.ok ? L"Berhasil!" : L"Gagal", MB_OK | (r.ok ? MB_ICONINFORMATION : MB_ICONWARNING));
}

static void doTarik() {
    long long n = 0;
    if (!showInput(L"Tarik Tunai",
            L"Masukkan nominal penarikan\n(Minimal Rp 50.000, biaya admin Rp 2.500):", n)) return;
    TxResult r = gUser->tarik(n);
    if (r.ok) { gUser->simpan(); updateDash(); }
    MessageBox(hMain, toW(r.msg).c_str(),
               r.ok ? L"Berhasil!" : L"Gagal", MB_OK | (r.ok ? MB_ICONINFORMATION : MB_ICONWARNING));
}

static void doAjukan() {
    long long n = 0;
    if (!showInput(L"Ajukan Pinjaman", L"Masukkan nominal pinjaman:", n)) return;
    TxResult r = gUser->ajukanPinj(n);
    if (r.ok) { gUser->simpan(); updateDash(); updateLoan(); }
    MessageBox(hMain, toW(r.msg).c_str(),
               r.ok ? L"Berhasil!" : L"Gagal", MB_OK | (r.ok ? MB_ICONINFORMATION : MB_ICONWARNING));
}

static void doBayar() {
    if (gUser->getPinj() <= 0) {
        MessageBox(hMain, L"Tidak ada pinjaman aktif.", L"Info",
                   MB_OK|MB_ICONINFORMATION);
        return;
    }
    wstring pr = L"Sisa pinjaman: " + toW(formatRupiah(gUser->getPinj()))
               + L"\nMasukkan nominal pembayaran:";
    long long n = 0;
    if (!showInput(L"Bayar Pinjaman", pr.c_str(), n)) return;
    TxResult r = gUser->bayarPinj(n);
    if (r.ok) { gUser->simpan(); updateDash(); updateLoan(); }
    MessageBox(hMain, toW(r.msg).c_str(),
               r.ok ? L"Berhasil!" : L"Gagal", MB_OK | (r.ok ? MB_ICONINFORMATION : MB_ICONWARNING));
}
