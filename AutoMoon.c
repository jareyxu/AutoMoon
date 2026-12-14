#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>

#define WM_TRAY (WM_APP + 1)
#define RETRY_TRAY 1
#define MENU_QUIT 1
#define MENU_STARTUP 2

static const WCHAR className[] = L"AutoMoon.Tray";
static const WCHAR themePath[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
static const WCHAR systemName[] = L"SystemUsesLightTheme";
static const WCHAR appsName[] = L"AppsUseLightTheme";
static const WCHAR startupPath[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
static const WCHAR startupName[] = L"AutoMoon";
static HKEY themes;
static HANDLE changed;
static HICON sun, moon;
static NOTIFYICONDATAW tray;
static UINT taskbarCreated;
static BOOL installed;

// Older profiles may not have explicit theme values yet.
static LONG readValue(LPCWSTR name, DWORD *value) {
    DWORD size = sizeof(*value);
    LONG err = RegGetValueW(themes, NULL, name, RRF_RT_REG_DWORD, NULL, value, &size);
    if (err == ERROR_FILE_NOT_FOUND) *value = 1;
    return err;
}

static LONG writeValue(LPCWSTR name, DWORD value) {
    return RegSetValueExW(themes, name, 0, REG_DWORD, (const BYTE *)&value, sizeof(value));
}

static void refreshTray(void) {
    DWORD light = 1;
    readValue(systemName, &light);
    HICON icon = light ? sun : moon;
    if (installed && tray.hIcon == icon) return;
    tray.hIcon = icon;
    lstrcpynW(tray.szTip, light
        ? L"AutoMoon · 浅色模式\n单击切换到深色模式，右键打开菜单"
        : L"AutoMoon · 深色模式\n单击切换到浅色模式，右键打开菜单",
        ARRAYSIZE(tray.szTip));
    if (installed && Shell_NotifyIconW(NIM_MODIFY, &tray)) return;
    installed = Shell_NotifyIconW(NIM_ADD, &tray);
    if (installed) {
        KillTimer(tray.hWnd, RETRY_TRAY);
        tray.uVersion = NOTIFYICON_VERSION_4;
        Shell_NotifyIconW(NIM_SETVERSION, &tray);
    } else {
        // Explorer may still be starting.
        SetTimer(tray.hWnd, RETRY_TRAY, 2000, NULL);
    }
}

static void toggleTheme(void) {
    DWORD old;
    LONG status = readValue(systemName, &old);
    if (status != ERROR_SUCCESS && status != ERROR_FILE_NOT_FOUND) goto failed;
    DWORD next = !old;
    if (writeValue(systemName, next) != ERROR_SUCCESS) goto failed;
    if (writeValue(appsName, next) != ERROR_SUCCESS) {
        if (status == ERROR_FILE_NOT_FOUND) RegDeleteValueW(themes, systemName);
        else writeValue(systemName, old);
        goto failed;
    }
    refreshTray();
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
        (LPARAM)L"ImmersiveColorSet", SMTO_ABORTIFHUNG, 300, NULL);
    return;

failed:
    refreshTray();
    MessageBoxW(tray.hWnd, L"无法更改当前用户的主题，请检查 Windows 个性化设置及权限。",
                L"AutoMoon", MB_OK | MB_ICONWARNING);
}

// Run accepts a command line of at most 260 characters, including quotes.
static BOOL startupCommand(WCHAR *command) {
    DWORD count = GetModuleFileNameW(NULL, command + 1, MAX_PATH - 1);
    if (!count || count >= MAX_PATH - 1) return FALSE;
    command[0] = command[count + 1] = L'"';
    command[count + 2] = L'\0';
    return TRUE;
}

static BOOL startupEnabled(LPCWSTR command) {
    WCHAR value[MAX_PATH + 1];
    DWORD size = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, startupPath, startupName, RRF_RT_REG_SZ,
                        NULL, value, &size) == ERROR_SUCCESS && !lstrcmpiW(value, command);
}

static void toggleStartup(LPCWSTR command, BOOL enabled) {
    LONG status;
    if (enabled) {
        status = RegDeleteKeyValueW(HKEY_CURRENT_USER, startupPath, startupName);
        if (status == ERROR_FILE_NOT_FOUND) return;
    } else {
        status = RegSetKeyValueW(HKEY_CURRENT_USER, startupPath, startupName, REG_SZ,
                                 command, (lstrlenW(command) + 1) * sizeof(WCHAR));
    }
    if (status != ERROR_SUCCESS)
        MessageBoxW(tray.hWnd, L"无法更改开机自动启动设置，请检查当前用户权限。",
                    L"AutoMoon", MB_OK | MB_ICONWARNING);
}

static void showMenu(int x, int y) {
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    WCHAR command[MAX_PATH + 1];
    BOOL valid = startupCommand(command);
    BOOL enabled = valid && startupEnabled(command);
    AppendMenuW(menu, MF_STRING | (enabled ? MF_CHECKED : MF_UNCHECKED),
                MENU_STARTUP, L"开机自动启动");
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING, MENU_QUIT, L"退出 AutoMoon");
    SetForegroundWindow(tray.hWnd);
    UINT choice = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON |
        TPM_BOTTOMALIGN | TPM_RIGHTALIGN, x, y, 0, tray.hWnd, NULL);
    DestroyMenu(menu);
    PostMessageW(tray.hWnd, choice == MENU_QUIT ? WM_CLOSE : WM_NULL, 0, 0);
    if (choice == MENU_STARTUP) {
        if (valid) toggleStartup(command, enabled);
        else MessageBoxW(tray.hWnd, L"无法读取程序路径或路径过长，请将程序移到较短的路径。",
                         L"AutoMoon", MB_OK | MB_ICONWARNING);
    }
}

static LRESULT CALLBACK windowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == taskbarCreated && taskbarCreated != 0) {
        installed = FALSE;
        refreshTray();
        return 0;
    }
    switch (msg) {
    case WM_TRAY:
        switch (LOWORD(lp)) {
        case WM_LBUTTONUP:
        case NIN_KEYSELECT:
            toggleTheme();
            break;
        case WM_CONTEXTMENU:
            showMenu(GET_X_LPARAM(wp), GET_Y_LPARAM(wp));
            break;
        }
        return 0;
    case WM_TIMER:
        if (wp == RETRY_TRAY) refreshTray();
        return 0;
    case WM_SETTINGCHANGE:
    case WM_THEMECHANGED:
        if (tray.hWnd) refreshTray();
        break;
    case WM_DESTROY:
        Shell_NotifyIconW(NIM_DELETE, &tray);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static BOOL watchTheme(void) {
    return changed && RegNotifyChangeKeyValue(themes, FALSE, REG_NOTIFY_CHANGE_LAST_SET,
                                               changed, TRUE) == ERROR_SUCCESS;
}

static int run(void) {
    HANDLE singleton = CreateMutexW(NULL, FALSE, L"Local\\AutoMoon.Tray.26B660EF");
    if (!singleton) return 1;
    if (GetLastError() == ERROR_ALREADY_EXISTS) return 0;

    HINSTANCE instance = GetModuleHandleW(NULL);
    int w = GetSystemMetrics(SM_CXSMICON), h = GetSystemMetrics(SM_CYSMICON);
    moon = (HICON)LoadImageW(instance, MAKEINTRESOURCEW(101), IMAGE_ICON, w, h, 0);
    sun = (HICON)LoadImageW(instance, MAKEINTRESOURCEW(102), IMAGE_ICON, w, h, 0);
    if (!moon || !sun) return 1;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, themePath, 0, NULL, 0,
            KEY_QUERY_VALUE | KEY_SET_VALUE | KEY_NOTIFY, NULL, &themes, NULL)
            != ERROR_SUCCESS) return 1;

    static WNDCLASSW wc;
    wc.hInstance = instance;
    wc.lpfnWndProc = windowProc;
    wc.lpszClassName = className;
    if (!RegisterClassW(&wc)) return 1;
    taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    // A hidden top-level window receives Explorer and settings broadcasts.
    tray.hWnd = CreateWindowExW(WS_EX_TOOLWINDOW, className, L"AutoMoon", WS_POPUP,
                              0, 0, 0, 0, NULL, NULL, instance, NULL);
    if (!tray.hWnd) return 1;
    tray.cbSize = sizeof(tray);
    tray.uID = 1;
    tray.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP | NIF_SHOWTIP;
    tray.uCallbackMessage = WM_TRAY;
    changed = CreateEventW(NULL, FALSE, FALSE, NULL);
    BOOL watching = watchTheme();
    refreshTray();

    MSG msg;
    for (;;) {
        DWORD result = MsgWaitForMultipleObjectsEx(watching ? 1 : 0, &changed,
            INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (result == WAIT_FAILED) return 1;
        if (watching && result == WAIT_OBJECT_0) {
            watching = watchTheme();
            refreshTray();
        }
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) return 0;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
}

void WinMainCRTStartup(void) {
    int result = run();
    if (result) MessageBoxW(NULL, L"启动失败，请检查 Windows 个性化设置及当前用户权限。",
                            L"AutoMoon", MB_OK | MB_ICONERROR);
    ExitProcess(result);
}
