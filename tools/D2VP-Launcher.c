/* D2VP-Launcher.c - pure C Win32 GUI launcher (no Python, no runtime).
 *
 * Build: see tools/build-launcher.sh (windres + mingw, static runtime).
 *
 * Features:
 *   - animated banner (the Diablo II Resurrected GIF, 111 frames embedded as
 *     BMP resources, cycled with a Win32 timer - no image library needed),
 *   - tick -w (windowed), -nointro (skip intro videos), -3dfx (Glide3xVK),
 *   - starting act -act1 .. -act5 (retail "act" arg, default 1),
 *   - shows the current Battle.net realm (parses the REG_MULTI_SZ blob),
 *   - buttons: Use d2vp.vts-tech.org / Restore Battle.net (HKCU only),
 *   - Play D2VP: launches d2vp.exe with the chosen options.
 *
 * Imports only ADVAPI32/GDI32/KERNEL32/msvcrt/USER32 (static runtime) - no
 * DLLs beyond Windows itself, no VC++ redist, no PATH.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>   /* ShellExecuteA - links, comes with shell32.dll */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Build tag, injected by tools/build-launcher.sh from D2VP/d2_boot.h's
 * D2VP_ROUND so the launcher always shows the same round as the client. */
#ifndef D2VP_BUILD_TAG
#define D2VP_BUILD_TAG "D2VP-Rdev"
#endif

#define REALM_HOST  "d2vp.vts-tech.org"
#define REALM_NAME  "D2VP Private Server"
#define GATE_KEY    "Software\\Battle.net\\Configuration"
#define D2_KEY      "Software\\Blizzard Entertainment\\Diablo II"
#define GATE_VALUE  "Override Battle.net gateways"
#define RETAIL_VALUE "Diablo II Battle.net gateways"
#define BNETIP_VALUE "BNETIP"

#define FRAME_BASE   1000
#define FRAME_COUNT  111
#define FRAME_W      320
#define FRAME_H      240
#define TIMER_ID     1
#define TIMER_MS     80   /* ~12.5 fps; the GIF's own timing is approximated */

/* Dark theme: black panel + buttons, white text/labels. */
#define CLR_BG       RGB(0, 0, 0)
#define CLR_FG       RGB(255, 255, 255)

#define ID_WINDOWED   101
#define ID_NOINTRO    102
#define ID_3DFX       103
#define ID_SKIPTOBNET 104
#define ID_ACT1       105
#define ID_ACT2       106
#define ID_ACT3       107
#define ID_ACT4       108
#define ID_ACT5       109
#define ID_SETREALM   110
#define ID_RESTORE    111
#define ID_LAUNCH     112
#define ID_OPTIONS    113

static HWND g_hWnd;
static HWND g_hBanner;
static HWND g_hRealmText;
static char g_szRealm[512];
static HBITMAP g_hFrames[FRAME_COUNT];
static int g_nFrame = 0;

/* Resolution DWORD = stop index (EscMenu.cpp UI_SLIDER_LoadAndApplyResolution):
 * 0=640x480, 1=800x600 (default), 2=1280x720, 3=1344x700, 4=1366x768, 5=1920x1080. */
static const char *g_aResolutions[] = {
    "640x480", "800x600", "1280x720", "1344x700", "1366x768", "1920x1080",
};
#define RES_COUNT ((int)(sizeof(g_aResolutions) / sizeof(g_aResolutions[0])))

/* ---------------- registry helpers (HKCU only) -------------------------- */

static BOOL read_multi_sz(const char *path, const char *value, char *out, DWORD outSize) {
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, path, 0, KEY_READ, &hKey) != ERROR_SUCCESS) return FALSE;
    DWORD dwType = 0, dwSize = outSize;
    LSTATUS st = RegQueryValueExA(hKey, value, NULL, &dwType, (LPBYTE)out, &dwSize);
    RegCloseKey(hKey);
    if (st != ERROR_SUCCESS || dwType != REG_MULTI_SZ) return FALSE;
    out[outSize - 1] = '\0';
    return TRUE;
}

/* Blob: version, selected-index, then <dns> <zone> <name> per gateway,
 * each NUL-terminated, list ends with a double NUL. */
static BOOL write_realm_blob(void) {
    HKEY hKey;
    if (RegCreateKeyExA(HKEY_CURRENT_USER, GATE_KEY, 0, NULL, 0, KEY_SET_VALUE,
                        NULL, &hKey, NULL) != ERROR_SUCCESS) return FALSE;
    const char *parts[] = { "1009", "01", REALM_HOST, "0", REALM_NAME };
    char blob[256]; DWORD n = 0;
    for (int i = 0; i < 5; i++) {
        DWORD len = (DWORD)strlen(parts[i]) + 1;
        if (n + len >= sizeof(blob)) { RegCloseKey(hKey); return FALSE; }
        memcpy(blob + n, parts[i], len); n += len;
    }
    blob[n++] = '\0'; /* double NUL terminator */
    LSTATUS st = RegSetValueExA(hKey, GATE_VALUE, 0, REG_MULTI_SZ, (LPBYTE)blob, n);
    RegCloseKey(hKey);
    return st == ERROR_SUCCESS;
}

static BOOL write_bnetip(void) {
    HKEY hKey;
    if (RegCreateKeyExA(HKEY_CURRENT_USER, D2_KEY, 0, NULL, 0, KEY_SET_VALUE,
                        NULL, &hKey, NULL) != ERROR_SUCCESS) return FALSE;
    LSTATUS st = RegSetValueExA(hKey, BNETIP_VALUE, 0, REG_SZ,
                                (LPBYTE)REALM_HOST, (DWORD)strlen(REALM_HOST) + 1);
    RegCloseKey(hKey);
    return st == ERROR_SUCCESS;
}

static void delete_value(const char *path, const char *value) {
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, path, 0, KEY_SET_VALUE, &hKey) == ERROR_SUCCESS) {
        RegDeleteValueA(hKey, value);
        RegCloseKey(hKey);
    }
}

/* HKCU\Software\Blizzard Entertainment\Diablo II "Resolution" (REG_DWORD).
 * Missing -> 1 (800x600), matching the client's own fallback. */
static int read_resolution(void) {
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, D2_KEY, 0, KEY_READ, &hKey) != ERROR_SUCCESS) return 1;
    DWORD dwValue = 1, dwType = 0, dwSize = sizeof(dwValue);
    LSTATUS st = RegQueryValueExA(hKey, "Resolution", NULL, &dwType, (LPBYTE)&dwValue, &dwSize);
    RegCloseKey(hKey);
    if (st != ERROR_SUCCESS || dwType != REG_DWORD) return 1;
    if (dwValue >= RES_COUNT) return RES_COUNT - 1;   /* clamp, like the client */
    return (int)dwValue;
}

static void write_resolution(int nIndex) {
    HKEY hKey;
    if (RegCreateKeyExA(HKEY_CURRENT_USER, D2_KEY, 0, NULL, 0, KEY_SET_VALUE,
                        NULL, &hKey, NULL) != ERROR_SUCCESS) return;
    DWORD dwValue = (DWORD)nIndex;
    RegSetValueExA(hKey, "Resolution", 0, REG_DWORD, (LPBYTE)&dwValue, sizeof(dwValue));
    RegCloseKey(hKey);
}

/* HKCU\Software\Blizzard Entertainment\Diablo II "Perspective" (REG_DWORD).
 * 0 = retail stretched, 1 = true widescreen perspective. Missing -> 0. */
static int read_perspective(void) {
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, D2_KEY, 0, KEY_READ, &hKey) != ERROR_SUCCESS) return 0;
    DWORD dwValue = 0, dwType = 0, dwSize = sizeof(dwValue);
    LSTATUS st = RegQueryValueExA(hKey, "Perspective", NULL, &dwType, (LPBYTE)&dwValue, &dwSize);
    RegCloseKey(hKey);
    if (st != ERROR_SUCCESS || dwType != REG_DWORD) return 0;
    return dwValue ? 1 : 0;
}

static void write_perspective(int nOn) {
    HKEY hKey;
    if (RegCreateKeyExA(HKEY_CURRENT_USER, D2_KEY, 0, NULL, 0, KEY_SET_VALUE,
                        NULL, &hKey, NULL) != ERROR_SUCCESS) return;
    DWORD dwValue = nOn ? 1u : 0u;
    RegSetValueExA(hKey, "Perspective", 0, REG_DWORD, (LPBYTE)&dwValue, sizeof(dwValue));
    RegCloseKey(hKey);
}

/* "Realm: <host>  (D2VP private realm)" / "(retail Battle.net)" / "none set". */
static void refresh_realm(void) {
    char buf[512];
    if (read_multi_sz(GATE_KEY, GATE_VALUE, buf, sizeof(buf))) {
        char host[256] = REALM_HOST;
        char *p = buf; int idx = 0;   /* entries: version, index, <dns> <zone> <name> */
        while (*p) {
            if (idx == 2) { _snprintf(host, sizeof(host), "%s", p); break; }
            p += strlen(p) + 1; idx++;
        }
        _snprintf(g_szRealm, sizeof(g_szRealm), "Realm: %s  (D2VP private realm)", host);
    } else if (read_multi_sz(GATE_KEY, RETAIL_VALUE, buf, sizeof(buf))) {
        char host[256] = "retail gateways";
        char *p = buf; int idx = 0;
        while (*p) {
            if (idx == 2) { _snprintf(host, sizeof(host), "%s", p); break; }
            p += strlen(p) + 1; idx++;
        }
        _snprintf(g_szRealm, sizeof(g_szRealm), "Realm: %s  (retail Battle.net)", host);
    } else {
        _snprintf(g_szRealm, sizeof(g_szRealm), "Realm: none set (retail defaults on next launch)");
    }
    SetWindowTextA(g_hRealmText, g_szRealm);
}

/* ---------------- banner animation --------------------------------------- */

static void load_frames(void) {
    for (int i = 0; i < FRAME_COUNT; i++) {
        HRSRC hRes = FindResourceA(NULL, MAKEINTRESOURCEA(FRAME_BASE + i), MAKEINTRESOURCEA(10));
        if (!hRes) continue;
        HGLOBAL hMem = LoadResource(NULL, hRes);
        if (!hMem) continue;
        DWORD nSize = SizeofResource(NULL, hRes);
        const void *pData = LockResource(hMem);
        /* LoadImage() from memory: the BMP resource is a plain DIB. */
        g_hFrames[i] = (HBITMAP)LoadImageA(NULL, (LPCSTR)pData, IMAGE_BITMAP,
                                           0, 0, LR_CREATEDIBSECTION);
        if (!g_hFrames[i]) {
            /* Fallback: write to a temp file and load (some BMPs lack the
             * BITMAPFILEHEADER; LoadImage accepts a bare DIB via the
             * LR_CREATEDIBSECTION path only with a file header, so retry). */
            char szTmp[MAX_PATH], szFile[MAX_PATH];
            GetTempPathA(MAX_PATH, szTmp);
            _snprintf(szFile, sizeof(szFile), "%sd2vp-f%03d.bmp", szTmp, i);
            HANDLE h = CreateFileA(szFile, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, NULL);
            if (h != INVALID_HANDLE_VALUE) {
                DWORD wr = 0;
                WriteFile(h, pData, nSize, &wr, NULL);
                CloseHandle(h);
                g_hFrames[i] = (HBITMAP)LoadImageA(NULL, szFile, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
                DeleteFileA(szFile);
            }
        }
    }
}

static void show_frame(void) {
    if (!g_hFrames[g_nFrame]) return;
    HDC hdc = GetDC(g_hBanner);
    HDC hdcMem = CreateCompatibleDC(hdc);
    HBITMAP hOld = (HBITMAP)SelectObject(hdcMem, g_hFrames[g_nFrame]);
    BitBlt(hdc, 0, 0, FRAME_W, FRAME_H, hdcMem, 0, 0, SRCCOPY);
    SelectObject(hdcMem, hOld);
    DeleteDC(hdcMem);
    ReleaseDC(g_hBanner, hdc);
    g_nFrame = (g_nFrame + 1) % FRAME_COUNT;
}

/* ---------------- layout ------------------------------------------------ */

#define ID_LINK_SITE   400
#define ID_LINK_REPO   401

static HFONT g_hFont, g_hBold, g_hLink;
static HBRUSH g_hBrushBg;   /* black background brush */
static COLORREF g_rgbLink = RGB(120, 170, 255);

static HWND mk_label(HWND parent, const char *text, int x, int y, int w, int h, HFONT f) {
    HWND hwnd = CreateWindowExA(0, "STATIC", text, WS_CHILD | WS_VISIBLE,
                                x, y, w, h, parent, NULL, NULL, NULL);
    SendMessageA(hwnd, WM_SETFONT, (WPARAM)f, TRUE);
    return hwnd;
}

/* Centered label (SS_CENTER within its rect). */
static HWND mk_label_c(HWND parent, const char *text, int x, int y, int w, int h, HFONT f) {
    HWND hwnd = CreateWindowExA(0, "STATIC", text,
                                WS_CHILD | WS_VISIBLE | SS_CENTER,
                                x, y, w, h, parent, NULL, NULL, NULL);
    SendMessageA(hwnd, WM_SETFONT, (WPARAM)f, TRUE);
    return hwnd;
}

/* Open a link with the shell default handler.
 * cmd.exe /c start "" <url> - "start" is what resolves a URL to the browser
 * (bare "cmd /c <url>" only flashes a console and does nothing).
 * CREATE_NO_WINDOW keeps the console from flashing. */
static void open_link(int id) {
    const char *url = NULL;
    if (id == ID_LINK_SITE)      url = "https://www.vts-tech.org";
    else if (id == ID_LINK_REPO) url = "https://github.com/VTSTech/D2VP-QoL";
    if (!url) return;
    char cmd[512];
    _snprintf(cmd, sizeof(cmd), "cmd.exe /c start \"\" %s", url);
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si)); si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));
    if (CreateProcessA(NULL, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW,
                       NULL, NULL, &si, &pi)) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}

/* Clickable link label: SS_NOTIFY + SS_CENTER, underlined blue font.
 * WM_LBUTTONDOWN on the parent opens g_szLinkUrl with ShellExecuteA. */
static HWND mk_link(HWND parent, const char *text, int x, int y, int w, int h,
                    int id, const char *url) {
    HWND hwnd = CreateWindowExA(0, "STATIC", text,
                                WS_CHILD | WS_VISIBLE | SS_NOTIFY | SS_CENTER,
                                x, y, w, h, parent, (HMENU)(INT_PTR)id, NULL, NULL);
    SendMessageA(hwnd, WM_SETFONT, (WPARAM)g_hLink, TRUE);
    (void)url;
    return hwnd;
}

static HWND mk_check(HWND parent, const char *text, int x, int y, int w, int h, int id) {
    HWND hwnd = CreateWindowExA(0, "BUTTON", text,
                                WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
                                x, y, w, h, parent, (HMENU)(INT_PTR)id, NULL, NULL);
    SendMessageA(hwnd, WM_SETFONT, (WPARAM)g_hFont, TRUE);
    return hwnd;
}

/* Checkbox at an explicit position/size (used for the act row). */
static HWND mk_check_at(HWND parent, const char *text, int x, int y, int w, int h, int id) {
    return mk_check(parent, text, x, y, w, h, id);
}

static HWND mk_button(HWND parent, const char *text, int x, int y, int w, int h, int id) {
    HWND hwnd = CreateWindowExA(0, "BUTTON", text,
                                WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                                x, y, w, h, parent, (HMENU)(INT_PTR)id, NULL, NULL);
    SendMessageA(hwnd, WM_SETFONT, (WPARAM)g_hFont, TRUE);
    return hwnd;
}

/* ---------------- d2vp.ini access (line-based, comments preserved) -------- */

typedef struct { const char *szKey; const char *szLabel; } VPFeature;

static const VPFeature g_aFeatures[] = {
    { "alt_toggle",         "Show Items Toggle" },
    { "portable_save",      "Portable Saves" },
    { "auto_gold",          "Auto Gold Pickup" },
    { "globe_persistent",   "Persistent Globe Text" },
    { "item_ilvl",          "Item Level Tooltips" },
    { "shared_stash",       "Shared Stash" },
    { "gamble_refresh",     "Gamble Refresh" },
    { "no_panel_shift",     "No Panel World Shift" },
    { "mana_burn_fix",      "Mana Burn Fix" },
    { "shift_compare",      "Shift Item Compare" },
    { "ctrl_click_xfer",    "Ctrl Click Transfer" },
    { "extended_stats",     "Extended Stats" },
    { "unlock_fps",         "Unlock FPS" },
    { "unlock_fps_interp",  "FPS Interpolation" },
    { "automap_clock",      "Automap Clock" },
    { "transparent_hud",    "Transparent HUD" },
    { "camera_zoom",        "Camera Zoom" },
    { "palette_37",         "Palette 37 Tints" },
};
#define FEATURE_COUNT ((int)(sizeof(g_aFeatures) / sizeof(g_aFeatures[0])))
#define ID_OPT_BASE   200   /* checkbox ids: ID_OPT_BASE + index */
#define ID_FONT_EDIT  300
#define ID_OPT_CLOSE  301
#define ID_RES_COMBO  302
#define ID_PERSPECTIVE 303


static char g_szIniPath[MAX_PATH];

static void build_ini_path(void) {
    char dir[MAX_PATH];
    DWORD n = GetModuleFileNameA(NULL, dir, MAX_PATH);
    if (!n || n >= MAX_PATH) { g_szIniPath[0] = '\0'; return; }
    char *slash = strrchr(dir, '\\');
    if (slash) slash[1] = '\0';
    _snprintf(g_szIniPath, sizeof(g_szIniPath), "%sd2vp.ini", dir);
}

static int ini_get_int(const char *section, const char *key, int nDefault) {
    FILE *f = fopen(g_szIniPath, "r");
    if (!f) return nDefault;
    char line[512], cur[64] = "";
    int nValue = nDefault;
    size_t nKeyLen = strlen(key);
    while (fgets(line, sizeof(line), f)) {
        char *p = line;
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '[') {
            char *e = strchr(p, ']');
            if (e) {
                size_t nName = (size_t)(e - (p + 1));
                if (nName >= sizeof(cur)) nName = sizeof(cur) - 1;
                memcpy(cur, p + 1, nName);
                cur[nName] = '\0';
            }
            continue;
        }
        if (strcmp(cur, section) != 0) continue;
        if (strncmp(p, key, nKeyLen) == 0 && p[nKeyLen] == '=') {
            nValue = atoi(p + nKeyLen + 1);
            break;
        }
    }
    fclose(f);
    return nValue;
}

/* Set key=value in [section], preserving every other line (comments intact).
 * Appends the key (or the whole section) when missing. */
static void ini_set_int(const char *section, const char *key, int nValue) {
    FILE *f = fopen(g_szIniPath, "r");
    char *buf = NULL; size_t nLen = 0;
    if (f) {
        fseek(f, 0, SEEK_END); long nSize = ftell(f); fseek(f, 0, SEEK_SET);
        if (nSize > 0) {
            buf = (char *)malloc((size_t)nSize + 1);
            if (buf) { nLen = fread(buf, 1, (size_t)nSize, f); buf[nLen] = '\0'; }
        }
        fclose(f);
    }

    char szNew[64];
    _snprintf(szNew, sizeof(szNew), "%s=%d\r\n", key, nValue);
    size_t nNewLen = strlen(szNew);
    size_t nKeyLen = strlen(key);

    /* Worst case: the original plus the new line plus a section header. */
    char *out = (char *)malloc(nLen + nNewLen + 64);
    if (!out) { free(buf); return; }
    size_t o = 0;
    char cur[64] = "";
    int bDone = 0;
    char *p = buf;

    while (p && *p) {
        char *eol = strstr(p, "\n");
        size_t nLine = eol ? (size_t)(eol - p) + 1 : strlen(p);
        char line[512];
        size_t nCopy = nLine < sizeof(line) - 1 ? nLine : sizeof(line) - 1;
        memcpy(line, p, nCopy); line[nCopy] = '\0';

        char *q = line;
        while (*q == ' ' || *q == '\t') q++;

        if (*q == '[') {
            /* Leaving the target section without finding the key: insert now. */
            if (!bDone && o > 0 && strcmp(cur, section) == 0) {
                memcpy(out + o, szNew, nNewLen); o += nNewLen;
                bDone = 1;
            }
            char *e = strchr(q, ']');
            if (e) {
                size_t nName = (size_t)(e - (q + 1));
                if (nName >= sizeof(cur)) nName = sizeof(cur) - 1;
                memcpy(cur, q + 1, nName);
                cur[nName] = '\0';
            }
        } else if (!bDone && strcmp(cur, section) == 0 &&
                   strncmp(q, key, nKeyLen) == 0 && q[nKeyLen] == '=') {
            memcpy(out + o, szNew, nNewLen); o += nNewLen;
            bDone = 1;
            p = eol ? eol + 1 : p + nLine;
            continue;
        }
        memcpy(out + o, line, nCopy); o += nCopy;
        p = eol ? eol + 1 : p + nLine;
    }

    if (!bDone) {
        if (o > 0 && out[o - 1] != '\n') out[o++] = '\n';
        if (strcmp(cur, section) != 0) {
            o += (size_t)_snprintf(out + o, 32, "[%s]\r\n", section);
        }
        memcpy(out + o, szNew, nNewLen); o += nNewLen;
    }

    f = fopen(g_szIniPath, "w");
    if (f) { fwrite(out, 1, o, f); fclose(f); }
    free(out); free(buf);
}

/* ---------------- Vanilla+QoL options panel ----------------------------- */

static HWND g_hOptions;

static LRESULT CALLBACK OptionsProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        g_hOptions = hWnd;
        int y = 12;
        mk_label(hWnd, "Vanilla+QoL Options", 10, y, 300, 24, g_hBold); y += 26;
        mk_label(hWnd, "d2vp.ini - hot-reloaded by the game", 10, y, 440, 18, g_hFont); y += 26;

        /* Two columns of nine. */
        for (int i = 0; i < FEATURE_COUNT; i++) {
            int col = i / 9;
            int row = i % 9;
            mk_check(hWnd, g_aFeatures[i].szLabel,
                     10 + col * 225, y + row * 24, 215, 20, ID_OPT_BASE + i);
        }
        y += 9 * 24 + 8;

        mk_label(hWnd, "Menu label font (0 = auto, 1-13)", 10, y, 300, 20, g_hFont);
        HWND hEdit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "3",
                                     WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_NUMBER,
                                     320, y, 60, 22, hWnd, (HMENU)(INT_PTR)ID_FONT_EDIT, NULL, NULL);
        SendMessageA(hEdit, WM_SETFONT, (WPARAM)g_hFont, TRUE);
        y += 30;

        mk_button(hWnd, "Close", 160, y, 130, 28, ID_OPT_CLOSE);

        /* Load current values. */
        for (int i = 0; i < FEATURE_COUNT; i++) {
            int nOn = ini_get_int("features", g_aFeatures[i].szKey, 0);
            SendMessageA(GetDlgItem(hWnd, ID_OPT_BASE + i), BM_SETCHECK,
                         nOn ? BST_CHECKED : BST_UNCHECKED, 0);
        }
        char szFont[16];
        _snprintf(szFont, sizeof(szFont), "%d", ini_get_int("ui", "label_font", 3));
        SetWindowTextA(GetDlgItem(hWnd, ID_FONT_EDIT), szFont);
        return 0;
    }
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id == ID_OPT_CLOSE) {
            /* Persist the font field; checkboxes write on toggle. */
            char szFont[16];
            GetWindowTextA(GetDlgItem(hWnd, ID_FONT_EDIT), szFont, sizeof(szFont));
            ini_set_int("ui", "label_font", atoi(szFont));
            DestroyWindow(hWnd);
            g_hOptions = NULL;
            return 0;
        }
        if (id >= ID_OPT_BASE && id < ID_OPT_BASE + FEATURE_COUNT) {
            int idx = id - ID_OPT_BASE;
            int nOn = SendMessageA((HWND)lParam, BM_GETCHECK, 0, 0) == BST_CHECKED;
            ini_set_int("features", g_aFeatures[idx].szKey, nOn ? 1 : 0);
            return 0;
        }
        return 0;
    }
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORBTN:
        SetTextColor((HDC)wParam, CLR_FG);
        SetBkColor((HDC)wParam, CLR_BG);
        return (LRESULT)g_hBrushBg;
    case WM_DRAWITEM: {
        DRAWITEMSTRUCT *p = (DRAWITEMSTRUCT *)lParam;
        HDC hdc = p->hDC;
        RECT rc = p->rcItem;
        HBRUSH hBg = CreateSolidBrush(CLR_BG);
        FillRect(hdc, &rc, hBg);
        DeleteObject(hBg);
        HPEN hPen = CreatePen(PS_SOLID, 1, CLR_FG);
        HGDIOBJ hOldPen = SelectObject(hdc, hPen);
        HGDIOBJ hOldBr = SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);
        SelectObject(hdc, hOldPen);
        SelectObject(hdc, hOldBr);
        DeleteObject(hPen);
        char text[128];
        GetWindowTextA(p->hwndItem, text, sizeof(text));
        HFONT hOldFont = (HFONT)SelectObject(hdc, g_hFont);
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, CLR_FG);
        DrawTextA(hdc, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        SelectObject(hdc, hOldFont);
        return TRUE;
    }
    case WM_CLOSE:
        DestroyWindow(hWnd);
        g_hOptions = NULL;
        return 0;
    }
    return DefWindowProcA(hWnd, msg, wParam, lParam);
}

static void open_options(void) {
    if (g_hOptions) {
        SetForegroundWindow(g_hOptions);
        return;
    }
    build_ini_path();
    HWND hWnd = CreateWindowExA(0, "D2VPOptions", "Vanilla+QoL Options",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
        CW_USEDEFAULT, CW_USEDEFAULT, 470, 400, g_hWnd, NULL, NULL, NULL);
    if (hWnd) ShowWindow(hWnd, SW_SHOW);
}

/* ---------------- game discovery + launch ------------------------------- */

static BOOL file_exists(const char *path) {
    DWORD a = GetFileAttributesA(path);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

static BOOL find_game(char *out, DWORD outSize) {
    char dir[MAX_PATH];
    DWORD n = GetModuleFileNameA(NULL, dir, MAX_PATH);
    if (!n || n >= MAX_PATH) return FALSE;
    char *slash = strrchr(dir, '\\');
    if (slash) slash[1] = '\0';
    const char *names[] = { "d2vp.exe", "d2.exe", "Game.exe" };
    for (int i = 0; i < 3; i++) {
        _snprintf(out, outSize, "%s%s", dir, names[i]);
        if (file_exists(out)) return TRUE;
    }
    return FALSE;
}

static void do_launch(void) {
    char game[MAX_PATH];
    if (!find_game(game, sizeof(game))) {
        MessageBoxA(g_hWnd,
            "d2vp.exe was not found next to the launcher.\n"
            "Put D2VP-Launcher.exe in your Diablo II folder.",
            "D2VP Launcher", MB_OK | MB_ICONERROR);
        return;
    }
    char args[256] = "";
    if (SendMessageA(GetDlgItem(g_hWnd, ID_WINDOWED), BM_GETCHECK, 0, 0)) strcat(args, " -w");
    if (SendMessageA(GetDlgItem(g_hWnd, ID_NOINTRO),  BM_GETCHECK, 0, 0)) strcat(args, " -nointro");
    if (SendMessageA(GetDlgItem(g_hWnd, ID_3DFX),     BM_GETCHECK, 0, 0)) strcat(args, " -3dfx");
    if (SendMessageA(GetDlgItem(g_hWnd, ID_SKIPTOBNET), BM_GETCHECK, 0, 0)) strcat(args, " -skiptobnet");
    /* Acts are checkboxes: pass -act N for each one ticked, nothing if none
     * are (the client's own default act applies). */
    for (int id = ID_ACT1; id <= ID_ACT5; id++) {
        if (SendMessageA(GetDlgItem(g_hWnd, id), BM_GETCHECK, 0, 0)) {
            char a[24];
            _snprintf(a, sizeof(a), " -act %d", id - ID_ACT1 + 1);
            strcat(args, a);
        }
    }

    char cmd[MAX_PATH + 300];
    _snprintf(cmd, sizeof(cmd), "\"%s\"%s", game, args);
    STARTUPINFOA si; PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si)); si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));
    if (!CreateProcessA(game, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        MessageBoxA(g_hWnd, "Could not start the game.", "D2VP Launcher", MB_OK | MB_ICONERROR);
        return;
    }
    CloseHandle(pi.hProcess); CloseHandle(pi.hThread);
    DestroyWindow(g_hWnd);
}

/* ---------------- window procedure -------------------------------------- */

static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        g_hWnd = hWnd;
        g_hBrushBg = CreateSolidBrush(CLR_BG);
        g_hFont  = CreateFontA(-12, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                               DEFAULT_PITCH, "Segoe UI");
        g_hBold  = CreateFontA(-16, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET,
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                               DEFAULT_PITCH, "Segoe UI");
        /* Underlined font for the link labels (bUnderline=TRUE, bStrikeOut=FALSE). */
        g_hLink  = CreateFontA(-12, 0, 0, 0, FW_NORMAL, 0, TRUE, FALSE,
                               DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                               CLEARTYPE_QUALITY, DEFAULT_PITCH, "Segoe UI");

        /* Banner (320x240) centered at the top, then the form below it. */
        g_hBanner = CreateWindowExA(0, "STATIC", NULL, WS_CHILD | WS_VISIBLE | SS_BITMAP,
                                    (470 - FRAME_W) / 2, 12, FRAME_W, FRAME_H,
                                    hWnd, NULL, NULL, NULL);
        load_frames();
        show_frame();
        SetTimer(hWnd, TIMER_ID, TIMER_MS, NULL);

        int y = 12 + FRAME_H + 14;   /* space below the banner */
        mk_label(hWnd, "D2VP Launcher", 10, y, 300, 24, g_hBold);
        y += 32;
        mk_label(hWnd, "Options", 10, y, 300, 20, g_hBold); y += 28;
        mk_check(hWnd, "Windowed  (-w)",                10, y, 300, 20, ID_WINDOWED); y += 24;
        mk_check(hWnd, "Skip intro videos  (-nointro)", 10, y, 300, 20, ID_NOINTRO);  y += 24;
        mk_check(hWnd, "Glide3xVK renderer  (-3dfx)",    10, y, 300, 20, ID_3DFX);     y += 24;
        mk_check(hWnd, "Skip to Battle.net  (-skiptobnet)", 10, y, 320, 20, ID_SKIPTOBNET); y += 24;
        mk_check(hWnd, "Perspective (tilted camera angle)", 10, y, 320, 20, ID_PERSPECTIVE); y += 26;
        SendMessageA(GetDlgItem(hWnd, ID_NOINTRO),  BM_SETCHECK, BST_CHECKED, 0);
        SendMessageA(GetDlgItem(hWnd, ID_3DFX),     BM_SETCHECK, BST_CHECKED, 0);
        SendMessageA(GetDlgItem(hWnd, ID_PERSPECTIVE), BM_SETCHECK,
                     read_perspective() ? BST_CHECKED : BST_UNCHECKED, 0);

        mk_label(hWnd, "Start in", 10, y, 80, 20, g_hFont);
        mk_check_at(hWnd, "Act 1", 90,  y, 60, 20, ID_ACT1);
        mk_check_at(hWnd, "Act 2", 150, y, 60, 20, ID_ACT2);
        mk_check_at(hWnd, "Act 3", 210, y, 60, 20, ID_ACT3);
        mk_check_at(hWnd, "Act 4", 270, y, 60, 20, ID_ACT4);
        mk_check_at(hWnd, "Act 5", 330, y, 60, 20, ID_ACT5);
        y += 30;

        mk_label(hWnd, "Resolution", 10, y, 90, 20, g_hFont);
        HWND hCombo = CreateWindowExA(0, "COMBOBOX", NULL,
                                      WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST,
                                      100, y, 140, 200, hWnd, (HMENU)(INT_PTR)ID_RES_COMBO, NULL, NULL);
        SendMessageA(hCombo, WM_SETFONT, (WPARAM)g_hFont, TRUE);
        for (int i = 0; i < RES_COUNT; i++) {
            SendMessageA(hCombo, CB_ADDSTRING, 0, (LPARAM)g_aResolutions[i]);
        }
        SendMessageA(hCombo, CB_SETCURSEL, (WPARAM)read_resolution(), 0);
        y += 30;

        mk_label(hWnd, "Battle.net realm", 10, y, 300, 20, g_hBold); y += 26;
        g_hRealmText = mk_label(hWnd, "", 10, y, 440, 20, g_hFont); y += 28;
        /* Buttons centered: total width 170+10+140 = 320, form 450 -> x = 65. */
        mk_button(hWnd, "Use d2vp.vts-tech.org", 65, y, 170, 26, ID_SETREALM);
        mk_button(hWnd, "Restore Battle.net",    245, y, 140, 26, ID_RESTORE); y += 34;
        mk_button(hWnd, "Vanilla+QoL Options",   65, y, 320, 28, ID_OPTIONS); y += 36;
        mk_button(hWnd, "Play D2VP",             65, y, 320, 30, ID_LAUNCH);
        /* Attribution, centered under the buttons; the two URLs are links. */
        y += 30 + 12;
        mk_label_c(hWnd, "Written by VTSTech", 10, y, 430, 16, g_hFont);
        y += 18;
        mk_link(hWnd, "www.vts-tech.org", 10, y, 430, 16, ID_LINK_SITE,
                "https://www.vts-tech.org");
        y += 18;
        mk_link(hWnd, "GitHub", 10, y, 430, 16, ID_LINK_REPO,
                "https://github.com/VTSTech/D2VP-QoL");
        refresh_realm();
        return 0;
    }
    case WM_CTLCOLORSTATIC:
        if (GetDlgCtrlID((HWND)lParam) == ID_LINK_SITE ||
            GetDlgCtrlID((HWND)lParam) == ID_LINK_REPO) {
            SetTextColor((HDC)wParam, g_rgbLink);
            SetBkColor((HDC)wParam, CLR_BG);
            return (LRESULT)g_hBrushBg;
        }
        SetTextColor((HDC)wParam, CLR_FG);
        SetBkColor((HDC)wParam, CLR_BG);
        return (LRESULT)g_hBrushBg;
    case WM_LBUTTONDOWN: {
        int id = GetDlgCtrlID((HWND)lParam);
        open_link(id);
        break;
    }
    case WM_SETCURSOR:
        if (LOWORD(lParam) == HTCLIENT) {
            DWORD dwMsgPos = GetMessagePos();
            POINT pt;
            pt.x = (short)LOWORD(dwMsgPos);
            pt.y = (short)HIWORD(dwMsgPos);
            HWND hUnder = ChildWindowFromPointEx(hWnd, pt, CWP_ALL);
            if (hUnder && (GetDlgCtrlID(hUnder) == ID_LINK_SITE ||
                           GetDlgCtrlID(hUnder) == ID_LINK_REPO)) {
                SetCursor(LoadCursor(NULL, IDC_HAND));
                return TRUE;
            }
        }
        break;
    case WM_CTLCOLORBTN:
        SetTextColor((HDC)wParam, CLR_FG);
        SetBkColor((HDC)wParam, CLR_BG);
        return (LRESULT)g_hBrushBg;
    case WM_DRAWITEM: {
        DRAWITEMSTRUCT *p = (DRAWITEMSTRUCT *)lParam;
        HDC hdc = p->hDC;
        RECT rc = p->rcItem;

        /* Black background. */
        HBRUSH hBg = CreateSolidBrush(CLR_BG);
        FillRect(hdc, &rc, hBg);
        DeleteObject(hBg);

        /* 1px white border. */
        HPEN hPen = CreatePen(PS_SOLID, 1, CLR_FG);
        HGDIOBJ hOldPen = SelectObject(hdc, hPen);
        HGDIOBJ hOldBr = SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);
        SelectObject(hdc, hOldPen);
        SelectObject(hdc, hOldBr);
        DeleteObject(hPen);

        /* White centered label. */
        char text[128];
        GetWindowTextA(p->hwndItem, text, sizeof(text));
        HFONT hOldFont = (HFONT)SelectObject(hdc, g_hFont);
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, CLR_FG);
        DrawTextA(hdc, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        SelectObject(hdc, hOldFont);
        return TRUE;
    }
    case WM_TIMER:
        if (wParam == TIMER_ID) show_frame();
        return 0;
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id == ID_SETREALM) {
            if (!write_realm_blob() || !write_bnetip()) {
                MessageBoxA(hWnd, "Could not write the registry.", "D2VP Launcher", MB_OK | MB_ICONERROR);
                return 0;
            }
            refresh_realm();
            MessageBoxA(hWnd, "Pointed at " REALM_HOST ".\nRestart D2VP to connect.",
                        "D2VP Launcher", MB_OK | MB_ICONINFORMATION);
        } else if (id == ID_RESTORE) {
            delete_value(GATE_KEY, GATE_VALUE);
            delete_value(D2_KEY, BNETIP_VALUE);
            refresh_realm();
            MessageBoxA(hWnd, "Removed the D2VP realm overrides.\nRetail Battle.net is active again.",
                        "D2VP Launcher", MB_OK | MB_ICONINFORMATION);
        } else if (id == ID_LAUNCH) {
            do_launch();
        } else if (id == ID_OPTIONS) {
            open_options();
        } else if (HIWORD(wParam) == STN_CLICKED) {
            /* Static link controls report clicks here (SS_NOTIFY). */
            open_link(id);
        } else if (id == ID_RES_COMBO && HIWORD(wParam) == CBN_SELCHANGE) {
            int nSel = (int)SendMessageA((HWND)lParam, CB_GETCURSEL, 0, 0);
            if (nSel >= 0) write_resolution(nSel);
        } else if (id == ID_PERSPECTIVE) {
            int nOn = SendMessageA((HWND)lParam, BM_GETCHECK, 0, 0) == BST_CHECKED;
            write_perspective(nOn);
        }
        return 0;
    }
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX:
        SetTextColor((HDC)wParam, CLR_FG);
        SetBkColor((HDC)wParam, CLR_BG);
        return (LRESULT)g_hBrushBg;
    case WM_DESTROY:
        KillTimer(hWnd, TIMER_ID);
        for (int i = 0; i < FRAME_COUNT; i++) {
            if (g_hFrames[i]) DeleteObject(g_hFrames[i]);
        }
        DeleteObject(g_hFont); DeleteObject(g_hBold); DeleteObject(g_hLink);
        DeleteObject(g_hBrushBg);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hWnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmd, int nShow) {
    (void)hPrev; (void)lpCmd;
    WNDCLASSA wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInst;
    wc.lpszClassName = "D2VPLauncher";
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon         = LoadIconA(hInst, MAKEINTRESOURCEA(1));
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    if (!RegisterClassA(&wc)) return 1;

    WNDCLASSA oc;
    ZeroMemory(&oc, sizeof(oc));
    oc.lpfnWndProc   = OptionsProc;
    oc.hInstance     = hInst;
    oc.lpszClassName = "D2VPOptions";
    oc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    oc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    if (!RegisterClassA(&oc)) return 1;

    /* Tall enough for banner (240) + spaced form (~290) + margins. */
    char szTitle[128];
    _snprintf(szTitle, sizeof(szTitle), "D2VP Launcher  -  %s", D2VP_BUILD_TAG);
    HWND hWnd = CreateWindowExA(0, "D2VPLauncher", szTitle,
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        /* 780 leaves ~741 of client height (caption + borders take ~39). */
        CW_USEDEFAULT, CW_USEDEFAULT, 470, 780, NULL, NULL, hInst, NULL);
    if (hWnd) {
        HICON hIcon = LoadIconA(hInst, MAKEINTRESOURCEA(1));
        if (hIcon) {
            SendMessageA(hWnd, WM_SETICON, ICON_SMALL, (LPARAM)hIcon);
            SendMessageA(hWnd, WM_SETICON, ICON_BIG, (LPARAM)hIcon);
        }
    }
    if (!hWnd) return 1;
    ShowWindow(hWnd, nShow);
    UpdateWindow(hWnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        if (!IsDialogMessage(hWnd, &msg)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    return (int)msg.wParam;
}