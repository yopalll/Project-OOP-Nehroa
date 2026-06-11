#pragma once
// Pembuatan semua kontrol UI (tombol, label, input field)

#include "nehroa_globals.h"

// ── Helper pembuatan font dan pengaturan font ─────────────────────────────────
static HFONT mkFont(int sz, int weight, const wchar_t* face) {
    return CreateFont(-sz,0,0,0,weight,0,0,0,DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,
        DEFAULT_PITCH|FF_SWISS, face);
}

static void setFont(HFONT f, initializer_list<HWND> hs) {
    for (HWND h : hs) if (h) SendMessage(h, WM_SETFONT, (WPARAM)f, TRUE);
}

// ── Shortcut pembuatan kontrol (parent = hMain) ───────────────────────────────
static HWND mkStatic(const wchar_t* t, int x, int y, int w, int h) {
    return CreateWindow(L"STATIC", t, WS_CHILD|SS_LEFT,
        x, y, w, h, hMain, NULL, hInst, NULL);
}

static HWND mkEdit(int id, int x, int y, int w, int h, DWORD ex = 0) {
    return CreateWindowEx(WS_EX_CLIENTEDGE, L"EDIT", L"",
        WS_CHILD|WS_TABSTOP|ES_AUTOHSCROLL|ex,
        x, y, w, h, hMain, (HMENU)(UINT_PTR)id, hInst, NULL);
}

static HWND mkBtn(const wchar_t* t, int id, int x, int y, int w, int h) {
    return CreateWindow(L"BUTTON", t, WS_CHILD|WS_TABSTOP|BS_PUSHBUTTON,
        x, y, w, h, hMain, (HMENU)(UINT_PTR)id, hInst, NULL);
}

// ── Buat semua kontrol sekaligus (dipanggil satu kali di WM_CREATE) ──────────
static void createControls() {

    // ── Welcome ────────────────────────────────────────────────────────────
    hw_logo  = mkStatic(L"BANK  NEHROA",                      50,110,360,46);
    hw_tag   = mkStatic(L"TERPERCAYA  •  AMAN  •  BERSAMA", 50,162,360,22);
    hw_bLogin= mkBtn(L"MASUK KE SISTEM  (LOGIN)", BW_LOGIN,   50,240,360,46);
    hw_bReg  = mkBtn(L"REGISTRASI AKUN BARU",     BW_REG,     50,296,360,46);
    hw_bExit = mkBtn(L"KELUAR APLIKASI",           BW_EXIT,    50,352,360,46);
    setFont(hFtitle, {hw_logo});
    setFont(hFnorm,  {hw_tag, hw_bLogin, hw_bReg, hw_bExit});

    // ── Login ──────────────────────────────────────────────────────────────
    hl_title = mkStatic(L"LOGIN NASABAH",   140, 55,200,28);
    hl_lRek  = mkStatic(L"Nomor Rekening",   50,105,360,18);
    hl_eRek  = mkEdit(BL_REK,               50,126,360,34);
    hl_lPin  = mkStatic(L"PIN",              50,172,360,18);
    hl_ePin  = mkEdit(BL_PIN,               50,193,360,34, ES_PASSWORD);
    hl_bOk   = mkBtn(L"MASUK  →", BL_OK,   50,250,360,46);
    hl_bBack = mkBtn(L"←  Kembali", BL_BACK, 10, 10,110,30);
    setFont(hFbig,  {hl_title, hl_bOk});
    setFont(hFnorm, {hl_lRek, hl_eRek, hl_lPin, hl_ePin, hl_bBack});

    // ── Register ───────────────────────────────────────────────────────────
    hr_title  = mkStatic(L"REGISTRASI AKUN",  125, 55,220,28);
    hr_lNama  = mkStatic(L"Nama Lengkap",       50,105,360,18);
    hr_eNama  = mkEdit(BR_NAMA,                50,126,360,34);
    hr_lPin   = mkStatic(L"PIN (6 digit)",      50,170,360,18);
    hr_ePin   = mkEdit(BR_PIN,                 50,191,360,34, ES_PASSWORD);
    hr_lSaldo = mkStatic(L"Saldo Awal (Rp)",   50,235,360,18);
    hr_eSaldo = mkEdit(BR_SALDO,               50,256,360,34);
    hr_bOk    = mkBtn(L"DAFTAR SEKARANG", BR_OK,   50,312,360,46);
    hr_bBack  = mkBtn(L"←  Kembali", BR_BACK,  10, 10,110,30);
    setFont(hFbig,  {hr_title, hr_bOk});
    setFont(hFnorm, {hr_lNama, hr_eNama, hr_lPin, hr_ePin,
                     hr_lSaldo, hr_eSaldo, hr_bBack});

    // ── Dashboard ──────────────────────────────────────────────────────────
    hd_hdr    = mkStatic(L"BANK NEHROA",    16, 12,240,28);
    hd_logout = mkBtn(L"LOGOUT", BD_LOGOUT, 340,  8,100,28);
    hd_greet  = mkStatic(L"",               16, 52,428,24);
    hd_rek    = mkStatic(L"",               16, 78,428,20);
    hd_slbl   = mkStatic(L"SALDO UTAMA",    16,114,428,18);
    hd_saldo  = mkStatic(L"Rp 0",           16,135,428,42);
    hd_plbl   = mkStatic(L"TOTAL PINJAMAN", 16,185,428,18);
    hd_pinj   = mkStatic(L"Rp 0",           16,206,428,26);
    // Grid tombol 2 kolom
    hd_bCek   = mkBtn(L"CEK SALDO",   BD_CEK,    16,248,208,58);
    hd_bSetor = mkBtn(L"SETOR TUNAI", BD_SETOR,  236,248,208,58);
    hd_bTarik = mkBtn(L"TARIK TUNAI", BD_TARIK,   16,316,208,58);
    hd_bPinj  = mkBtn(L"PINJAMAN",    BD_PINJ,   236,316,208,58);
    hd_bDiri  = mkBtn(L"DATA DIRI",   BD_DIRI,    16,384,428,58);
    setFont(hFtitle, {hd_hdr});
    setFont(hFsaldo, {hd_saldo});
    setFont(hFbig,   {hd_greet, hd_pinj,
                      hd_bCek, hd_bSetor, hd_bTarik, hd_bPinj, hd_bDiri});
    setFont(hFnorm,  {hd_logout, hd_rek, hd_slbl, hd_plbl});

    // ── Loan ───────────────────────────────────────────────────────────────
    hn_title   = mkStatic(L"LAYANAN PINJAMAN",          140, 14,230,28);
    hn_bBack   = mkBtn(L"←  Dashboard", BN_BACK,    10, 10,120,30);
    hn_slbl    = mkStatic(L"SISA TANGGUNGAN PINJAMAN",   16, 62,428,18);
    hn_sisa    = mkStatic(L"Rp 0",                       16, 84,428,42);
    hn_bAjukan = mkBtn(L"AJUKAN PINJAMAN BARU",   BN_AJUKAN, 16,150,428,52);
    hn_bBayar  = mkBtn(L"BAYAR / CICIL PINJAMAN", BN_BAYAR,  16,212,428,52);
    setFont(hFbig,   {hn_title, hn_bAjukan, hn_bBayar});
    setFont(hFsaldo, {hn_sisa});
    setFont(hFnorm,  {hn_bBack, hn_slbl});
}
