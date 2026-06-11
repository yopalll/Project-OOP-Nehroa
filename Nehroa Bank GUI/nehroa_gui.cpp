// Bank Nehroa — GUI Win32
// Compile: g++ -o nehroa_gui.exe nehroa_gui.cpp -luser32 -lgdi32 -lcomctl32 -mwindows
//
// Struktur file:
//   akun.h             — logika bisnis (Akun, TxResult, loadAkun, regAkun)
//   nehroa_globals.h   — variabel global, warna, enum halaman, ID kontrol
//   nehroa_controls.h  — pembuatan kontrol UI (mkBtn, mkEdit, createControls)
//   nehroa_pages.h     — navigasi halaman (showPage, updateDash, updateLoan)
//   nehroa_handlers.h  — input popup + handler transaksi (doLogin, doSetor, ...)
//   nehroa_gui.cpp     — WndProc + WinMain  ← file ini

#include "nehroa_controls.h"    // sudah menarik nehroa_globals.h → akun.h
#include "nehroa_handlers.h"    // sudah menarik nehroa_pages.h

// ── WndProc — router semua pesan utama ────────────────────────────────────────
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {

    case WM_CREATE:
        hMain = hwnd;
        createControls();       // buat semua kontrol (tersembunyi)
        showPage(PG_WELCOME);   // tampilkan halaman awal
        break;

    // ── Klik tombol ──────────────────────────────────────────────────────────
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        // Welcome
        case BW_LOGIN:   showPage(PG_LOGIN);    break;
        case BW_REG:     showPage(PG_REGISTER); break;
        case BW_EXIT:    DestroyWindow(hwnd);   break;
        // Login
        case BL_OK:      doLogin();             break;
        case BL_BACK:    showPage(PG_WELCOME);  break;
        // Register
        case BR_OK:      doRegister();          break;
        case BR_BACK:    showPage(PG_WELCOME);  break;
        // Dashboard
        case BD_CEK:
            MessageBox(hwnd,
                (L"Saldo Anda saat ini:\n\n  " + toW(formatRupiah(gUser->getSaldo()))).c_str(),
                L"Cek Saldo", MB_OK|MB_ICONINFORMATION);
            break;
        case BD_SETOR:   doSetor();             break;
        case BD_TARIK:   doTarik();             break;
        case BD_PINJ:    showPage(PG_LOAN);     break;
        case BD_DIRI:
            if (gUser) {
                wstring info =
                    L"Nama Lengkap   : " + toW(gUser->getNama())              + L"\n"
                    L"No. Rekening   : " + toW(gUser->getRek())               + L"\n"
                    L"Saldo Utama    : " + toW(formatRupiah(gUser->getSaldo()))+ L"\n"
                    L"Total Pinjaman : " + toW(formatRupiah(gUser->getPinj()));
                MessageBox(hwnd, info.c_str(), L"Data Diri Nasabah", MB_OK|MB_ICONINFORMATION);
            }
            break;
        case BD_LOGOUT:
            if (MessageBox(hwnd, L"Yakin ingin logout?\nLaporan akan disimpan otomatis.",
                           L"Logout", MB_YESNO|MB_ICONQUESTION) == IDYES) {
                delete gUser; gUser = nullptr;
                showPage(PG_WELCOME);
            }
            break;
        // Loan
        case BN_AJUKAN:  doAjukan();                break;
        case BN_BAYAR:   doBayar();                 break;
        case BN_BACK:    showPage(PG_DASHBOARD);    break;
        }
        break;

    // ── Dark theme — warnai latar & teks kontrol ─────────────────────────────
    case WM_CTLCOLORSTATIC: {
        HDC   hdc = (HDC)wp;
        HWND  h   = (HWND)lp;
        SetBkColor(hdc, C_BG);
        if      (h==hd_saldo || h==hn_sisa)     SetTextColor(hdc, C_GREEN);
        else if (h==hd_pinj)                    SetTextColor(hdc, C_RED);
        else if (h==hw_logo  || h==hd_hdr   ||
                 h==hl_title || h==hr_title  ||
                 h==hn_title)                   SetTextColor(hdc, C_GOLD);
        else if (h==hw_tag   || h==hd_slbl  ||
                 h==hd_plbl  || h==hn_slbl)     SetTextColor(hdc, C_MUTED);
        else                                    SetTextColor(hdc, C_TEXT);
        return (LRESULT)hBbg;
    }
    case WM_CTLCOLOREDIT: {
        HDC hdc = (HDC)wp;
        SetTextColor(hdc, C_TEXT);
        SetBkColor(hdc, C_EDIT);
        return (LRESULT)hBedit;
    }
    case WM_ERASEBKGND: {
        RECT r; GetClientRect(hwnd, &r);
        FillRect((HDC)wp, &r, hBbg);
        return 1;
    }

    // ── Bersihkan resource saat ditutup ──────────────────────────────────────
    case WM_DESTROY:
        delete gUser;
        DeleteObject(hFnorm);  DeleteObject(hFbig);
        DeleteObject(hFtitle); DeleteObject(hFsaldo);
        DeleteObject(hBbg);    DeleteObject(hBedit);
        PostQuitMessage(0);
        break;
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

// ── WinMain — titik masuk program ────────────────────────────────────────────
int WINAPI WinMain(HINSTANCE hI, HINSTANCE, LPSTR, int nShow) {
    hInst = hI;

    // Set working directory ke lokasi .exe agar akun.txt berada di tempat yang benar
    wchar_t path[MAX_PATH] = {};
    GetModuleFileName(NULL, path, MAX_PATH);
    if (wchar_t* sep = wcsrchr(path, L'\\')) { *sep = 0; SetCurrentDirectory(path); }

    // Buat resource GDI
    hFnorm  = CreateFont(-14,0,0,0,FW_NORMAL,  0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,L"Segoe UI");
    hFbig   = CreateFont(-16,0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,L"Segoe UI");
    hFtitle = CreateFont(-24,0,0,0,FW_BOLD,    0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,L"Segoe UI");
    hFsaldo = CreateFont(-28,0,0,0,FW_BOLD,    0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,L"Segoe UI");
    hBbg    = CreateSolidBrush(C_BG);
    hBedit  = CreateSolidBrush(C_EDIT);

    // Daftarkan kelas jendela input popup
    WNDCLASSEX wi = {sizeof(wi)};
    wi.lpfnWndProc   = InputProc;
    wi.hInstance     = hInst;
    wi.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wi.lpszClassName = L"_NehrInput";
    wi.hCursor       = LoadCursor(NULL, IDC_ARROW);
    RegisterClassEx(&wi);

    // Daftarkan kelas jendela utama
    WNDCLASSEX wc = {sizeof(wc)};
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInst;
    wc.hbrBackground = hBbg;
    wc.lpszClassName = L"NehroBankMain";
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon         = LoadIcon(NULL, IDI_APPLICATION);
    RegisterClassEx(&wc);

    // Hitung ukuran jendela agar area klien tepat 460×480
    RECT rc = {0, 0, 460, 480};
    AdjustWindowRect(&rc, WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX, FALSE);

    hMain = CreateWindowEx(0, L"NehroBankMain", L"Bank Nehroa",
        WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT,
        rc.right - rc.left, rc.bottom - rc.top,
        NULL, NULL, hInst, NULL);

    ShowWindow(hMain, nShow);
    UpdateWindow(hMain);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}
