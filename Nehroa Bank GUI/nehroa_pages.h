#pragma once
// Navigasi antar halaman dan pembaruan tampilan data akun

#include "nehroa_globals.h"

// ── Tampilkan / sembunyikan sekumpulan kontrol ────────────────────────────────
static void vis(bool v, initializer_list<HWND> hs) {
    int sw = v ? SW_SHOW : SW_HIDE;
    for (HWND h : hs) if (h) ShowWindow(h, sw);
}

static void hideAll() {
    vis(false, {
        hw_logo, hw_tag, hw_bLogin, hw_bReg, hw_bExit,
        hl_title, hl_lRek, hl_eRek, hl_lPin, hl_ePin, hl_bOk, hl_bBack,
        hr_title, hr_lNama, hr_eNama, hr_lPin, hr_ePin,
        hr_lSaldo, hr_eSaldo, hr_bOk, hr_bBack,
        hd_hdr, hd_logout, hd_greet, hd_rek, hd_slbl, hd_saldo, hd_plbl, hd_pinj,
        hd_bCek, hd_bSetor, hd_bTarik, hd_bPinj, hd_bDiri,
        hn_title, hn_slbl, hn_sisa, hn_bAjukan, hn_bBayar, hn_bBack
    });
}

// ── Perbarui label dinamis di Dashboard ──────────────────────────────────────
static void updateDash() {
    if (!gUser) return;
    SetWindowText(hd_greet, (L"Halo, " + toW(gUser->getNama()) + L"!").c_str());
    SetWindowText(hd_rek,   (L"No. Rekening: " + toW(gUser->getRek())).c_str());
    SetWindowText(hd_saldo, toW(formatRupiah(gUser->getSaldo())).c_str());
    SetWindowText(hd_pinj,  toW(formatRupiah(gUser->getPinj())).c_str());
}

// ── Perbarui label di halaman Pinjaman ───────────────────────────────────────
static void updateLoan() {
    if (!gUser) return;
    SetWindowText(hn_sisa, toW(formatRupiah(gUser->getPinj())).c_str());
}

// ── Pindah halaman (sembunyikan semua lalu tampilkan halaman target) ──────────
static void showPage(Page p) {
    gPage = p;
    hideAll();
    switch (p) {
    case PG_WELCOME:
        vis(true, {hw_logo, hw_tag, hw_bLogin, hw_bReg, hw_bExit});
        break;

    case PG_LOGIN:
        vis(true, {hl_title, hl_lRek, hl_eRek, hl_lPin, hl_ePin, hl_bOk, hl_bBack});
        SetWindowText(hl_eRek, L"");
        SetWindowText(hl_ePin, L"");
        SetFocus(hl_eRek);
        break;

    case PG_REGISTER:
        vis(true, {hr_title, hr_lNama, hr_eNama, hr_lPin, hr_ePin,
                   hr_lSaldo, hr_eSaldo, hr_bOk, hr_bBack});
        SetWindowText(hr_eNama,  L"");
        SetWindowText(hr_ePin,   L"");
        SetWindowText(hr_eSaldo, L"");
        SetFocus(hr_eNama);
        break;

    case PG_DASHBOARD:
        updateDash();
        vis(true, {hd_hdr, hd_logout, hd_greet, hd_rek, hd_slbl, hd_saldo, hd_plbl, hd_pinj,
                   hd_bCek, hd_bSetor, hd_bTarik, hd_bPinj, hd_bDiri});
        break;

    case PG_LOAN:
        updateLoan();
        vis(true, {hn_title, hn_slbl, hn_sisa, hn_bAjukan, hn_bBayar, hn_bBack});
        break;
    }
    InvalidateRect(hMain, NULL, TRUE);
}
