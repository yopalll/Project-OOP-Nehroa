#pragma once
// Semua variabel global Win32, konstanta warna, enum halaman, dan ID kontrol

#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string>
#include <algorithm>
#include "akun.h"
using namespace std;

// ── Konversi string ───────────────────────────────────────────────────────────
inline wstring toW(const string& s) { return wstring(s.begin(), s.end()); }
inline string  toN(const wstring& w) { return string(w.begin(), w.end()); }

// ── Resource GDI ─────────────────────────────────────────────────────────────
HINSTANCE hInst;
HWND      hMain;
Akun*     gUser   = nullptr;
HFONT     hFnorm, hFbig, hFtitle, hFsaldo;
HBRUSH    hBbg, hBedit;

// ── Palet warna (dark banking theme) ─────────────────────────────────────────
static const COLORREF C_BG    = RGB(10,  22,  40);
static const COLORREF C_TEXT  = RGB(232, 240, 254);
static const COLORREF C_GOLD  = RGB(212, 175, 55);
static const COLORREF C_GREEN = RGB(0,   200, 83);
static const COLORREF C_RED   = RGB(255, 82,  82);
static const COLORREF C_MUTED = RGB(91,  122, 176);
static const COLORREF C_EDIT  = RGB(13,  31,  60);

// ── Enum halaman ──────────────────────────────────────────────────────────────
enum Page { PG_WELCOME, PG_LOGIN, PG_REGISTER, PG_DASHBOARD, PG_LOAN };
Page gPage = PG_WELCOME;

// ── ID kontrol ────────────────────────────────────────────────────────────────
enum {
    // Welcome
    BW_LOGIN=101, BW_REG=102, BW_EXIT=103,
    // Login
    BL_REK=201, BL_PIN=202, BL_OK=203, BL_BACK=204,
    // Register
    BR_NAMA=301, BR_PIN=302, BR_SALDO=303, BR_OK=304, BR_BACK=305,
    // Dashboard
    BD_CEK=401, BD_SETOR=402, BD_TARIK=403, BD_PINJ=404, BD_DIRI=405, BD_LOGOUT=406,
    // Loan
    BN_AJUKAN=501, BN_BAYAR=502, BN_BACK=503,
    // Input popup
    IP_EDT=601, IP_OK=602, IP_CANCEL=603
};

// ── Handle kontrol — Welcome ──────────────────────────────────────────────────
HWND hw_logo, hw_tag, hw_bLogin, hw_bReg, hw_bExit;

// ── Handle kontrol — Login ────────────────────────────────────────────────────
HWND hl_title, hl_lRek, hl_eRek, hl_lPin, hl_ePin, hl_bOk, hl_bBack;

// ── Handle kontrol — Register ─────────────────────────────────────────────────
HWND hr_title, hr_lNama, hr_eNama, hr_lPin, hr_ePin, hr_lSaldo, hr_eSaldo, hr_bOk, hr_bBack;

// ── Handle kontrol — Dashboard ────────────────────────────────────────────────
HWND hd_hdr, hd_logout, hd_greet, hd_rek, hd_slbl, hd_saldo, hd_plbl, hd_pinj;
HWND hd_bCek, hd_bSetor, hd_bTarik, hd_bPinj, hd_bDiri;

// ── Handle kontrol — Loan ─────────────────────────────────────────────────────
HWND hn_title, hn_slbl, hn_sisa, hn_bAjukan, hn_bBayar, hn_bBack;

// ── State input popup ─────────────────────────────────────────────────────────
HWND    hInputDlg  = NULL;
wstring gInputResult;
bool    gInputOk   = false;
