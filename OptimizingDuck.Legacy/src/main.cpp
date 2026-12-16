// OptimizingDuck Legacy: a small native optimizer for Windows XP, Vista and 7 (32-bit).
// The regular OptimizingDuck needs .NET 10 and Windows 10, so this edition is plain Win32.

#include <windows.h>
#include <commctrl.h>
#include <objbase.h>

#include <cstdio>
#include <string>
#include <vector>

#include "strings.h"
#include "system.h"
#include "tweaks.h"

namespace {

using namespace od;

enum ControlId {
    IDC_LIST = 100,
    IDC_DESCRIPTION,
    IDC_RESTORE,
    IDC_RECOMMENDED,
    IDC_APPLY,
    IDC_UNDO,
    IDC_CLOSE,
    IDC_TITLE,
    IDC_OS,
    IDC_WARNING,
};

const COLORREF kAqua = RGB(0, 128, 140);  // dark aqua, readable on the light XP/7 dialog color

HINSTANCE gInstance = nullptr;
HWND gList = nullptr;
HWND gDescription = nullptr;
HFONT gFont = nullptr;
HFONT gTitleFont = nullptr;
OsInfo gOs;
std::vector<size_t> gVisible;  // list row -> index in AllTweaks()

const Tweak& TweakAt(int row) {
    return AllTweaks()[gVisible[static_cast<size_t>(row)]];
}

std::wstring Format(StrId id, int a, int b = 0, int c = 0) {
    wchar_t buffer[1024];
    swprintf(buffer, 1024, Tr(id), a, b, c);
    return buffer;
}

void SetCell(int row, int column, const wchar_t* text) {
    LVITEMW item = {};
    item.iSubItem = column;
    item.pszText = const_cast<wchar_t*>(text);
    SendMessageW(gList, LVM_SETITEMTEXTW, static_cast<WPARAM>(row),
                 reinterpret_cast<LPARAM>(&item));
}

void RefreshRow(int row) {
    const Tweak& tweak = TweakAt(row);
    StrId status = S_STATUS_UNKNOWN;
    switch (Probe(tweak)) {
        case TweakState::Applied:
            status = S_STATUS_APPLIED;
            break;
        case TweakState::NotApplied:
            status = S_STATUS_NOT_APPLIED;
            break;
        case TweakState::Unknown:
            break;
    }
    SetCell(row, 2, Tr(status));
    SetCell(row, 3, HasBackup(tweak) ? Tr(S_YES) : L"");
}

void RefreshAll() {
    for (size_t row = 0; row < gVisible.size(); ++row)
        RefreshRow(static_cast<int>(row));
}

void FillList() {
    const std::vector<Tweak>& tweaks = AllTweaks();
    for (size_t i = 0; i < tweaks.size(); ++i) {
        if (!(tweaks[i].osMask & gOs.mask))
            continue;
        LVITEMW item = {};
        item.mask = LVIF_TEXT;
        item.iItem = static_cast<int>(gVisible.size());
        item.pszText = const_cast<wchar_t*>(Tr(tweaks[i].name));
        int row = static_cast<int>(
            SendMessageW(gList, LVM_INSERTITEMW, 0, reinterpret_cast<LPARAM>(&item)));
        gVisible.push_back(i);
        SetCell(row, 1, Tr(tweaks[i].risk == Risk::Safe ? S_RISK_SAFE : S_RISK_MODERATE));
    }
    RefreshAll();
}

void AddColumn(int index, StrId title, int width) {
    LVCOLUMNW column = {};
    column.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    column.pszText = const_cast<wchar_t*>(Tr(title));
    column.cx = width;
    column.iSubItem = index;
    SendMessageW(gList, LVM_INSERTCOLUMNW, static_cast<WPARAM>(index),
                 reinterpret_cast<LPARAM>(&column));
}

std::vector<int> CheckedRows() {
    std::vector<int> rows;
    for (size_t row = 0; row < gVisible.size(); ++row)
        if (ListView_GetCheckState(gList, static_cast<int>(row)))
            rows.push_back(static_cast<int>(row));
    return rows;
}

void ShowDescription(int row) {
    if (row < 0) {
        SetWindowTextW(gDescription, Tr(S_HINT));
        return;
    }
    const Tweak& tweak = TweakAt(row);
    std::wstring text = Tr(tweak.description);
    text += L"\r\n";
    text += Tr(S_DESC_RISK);
    text += L" ";
    text += Tr(tweak.risk == Risk::Safe ? S_RISK_SAFE : S_RISK_MODERATE);
    if (HasBackup(tweak)) {
        text += L"   ";
        text += Tr(S_DESC_UNDO_AVAILABLE);
    }
    SetWindowTextW(gDescription, text.c_str());
}

void SelectRecommended() {
    for (size_t row = 0; row < gVisible.size(); ++row) {
        const Tweak& tweak = TweakAt(static_cast<int>(row));
        ListView_SetCheckState(gList, static_cast<int>(row),
                               tweak.recommended && Probe(tweak) != TweakState::Applied);
    }
}

void ApplySelected(HWND window, bool restorePoint) {
    std::vector<int> rows = CheckedRows();
    if (rows.empty()) {
        MessageBoxW(window, Tr(S_NOTHING_SELECTED), Tr(S_TITLE), MB_ICONINFORMATION);
        return;
    }
    if (MessageBoxW(window, Format(S_CONFIRM_APPLY, static_cast<int>(rows.size())).c_str(),
                    Tr(S_TITLE), MB_YESNO | MB_ICONQUESTION) != IDYES)
        return;

    HCURSOR previous = SetCursor(LoadCursor(nullptr, IDC_WAIT));
    INT64 sequence = 0;
    bool haveRestorePoint = false;
    if (restorePoint) {
        haveRestorePoint = BeginRestorePoint(Tr(S_RESTORE_POINT_NAME), sequence);
        if (!haveRestorePoint &&
            MessageBoxW(window, Tr(S_RP_FAILED), Tr(S_TITLE), MB_YESNO | MB_ICONWARNING) !=
                IDYES) {
            SetCursor(previous);
            return;
        }
    }

    int ok = 0;
    int failed = 0;
    for (int row : rows)
        (Apply(TweakAt(row)) ? ok : failed)++;

    if (haveRestorePoint)
        EndRestorePoint(sequence, ok > 0);
    RefreshAll();
    SetCursor(previous);
    MessageBoxW(window, Format(S_APPLY_DONE, ok, failed).c_str(), Tr(S_TITLE),
                failed ? MB_ICONWARNING : MB_ICONINFORMATION);
}

void UndoSelected(HWND window) {
    std::vector<int> rows = CheckedRows();
    if (rows.empty()) {
        MessageBoxW(window, Tr(S_NOTHING_SELECTED), Tr(S_TITLE), MB_ICONINFORMATION);
        return;
    }
    if (MessageBoxW(window, Format(S_CONFIRM_UNDO, static_cast<int>(rows.size())).c_str(),
                    Tr(S_TITLE), MB_YESNO | MB_ICONQUESTION) != IDYES)
        return;

    int undone = 0;
    int failed = 0;
    int noBackup = 0;
    for (int row : rows) {
        const Tweak& tweak = TweakAt(row);
        if (!HasBackup(tweak))
            noBackup++;
        else
            (Undo(tweak) ? undone : failed)++;
    }
    RefreshAll();
    MessageBoxW(window, Format(S_UNDO_DONE, undone, failed, noBackup).c_str(), Tr(S_TITLE),
                failed ? MB_ICONWARNING : MB_ICONINFORMATION);
}

HWND MakeControl(HWND parent, const wchar_t* cls, const wchar_t* text, DWORD style, int id,
                 HFONT font) {
    HWND control = CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | style, 0, 0, 0, 0,
                                   parent, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                                   gInstance, nullptr);
    SendMessageW(control, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    return control;
}

void Layout(HWND window) {
    RECT client;
    GetClientRect(window, &client);
    const int margin = 12;
    const int width = client.right - 2 * margin;
    const int buttonHeight = 26;
    const int bottom = client.bottom - margin;

    MoveWindow(GetDlgItem(window, IDC_TITLE), margin, margin, width, 26, TRUE);
    MoveWindow(GetDlgItem(window, IDC_OS), margin, margin + 28, width, 18, TRUE);
    MoveWindow(GetDlgItem(window, IDC_WARNING), margin, margin + 48, width, 32, TRUE);

    const int listTop = margin + 86;
    const int buttonsTop = bottom - buttonHeight;
    const int checkTop = buttonsTop - 26;
    const int descriptionTop = checkTop - 70;
    MoveWindow(gList, margin, listTop, width, descriptionTop - listTop - 8, TRUE);
    MoveWindow(gDescription, margin, descriptionTop, width, 62, TRUE);
    MoveWindow(GetDlgItem(window, IDC_RESTORE), margin, checkTop, width, 20, TRUE);

    const int buttonWidth = (width - 3 * 8) / 4;
    const int ids[] = {IDC_RECOMMENDED, IDC_APPLY, IDC_UNDO, IDC_CLOSE};
    for (int i = 0; i < 4; ++i)
        MoveWindow(GetDlgItem(window, ids[i]), margin + i * (buttonWidth + 8), buttonsTop,
                   buttonWidth, buttonHeight, TRUE);

    // Name column takes what the fixed-width columns leave.
    RECT listRect;
    GetClientRect(gList, &listRect);
    int nameWidth = listRect.right - 100 - 130 - 100 - GetSystemMetrics(SM_CXVSCROLL);
    ListView_SetColumnWidth(gList, 0, nameWidth > 120 ? nameWidth : 120);
}

void CreateControls(HWND window) {
    gFont = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    LOGFONTW title = {};
    GetObjectW(gFont, sizeof(title), &title);
    title.lfHeight = -18;
    title.lfWeight = FW_BOLD;
    gTitleFont = CreateFontIndirectW(&title);

    MakeControl(window, L"STATIC", Tr(S_TITLE), SS_LEFT, IDC_TITLE, gTitleFont);
    std::wstring os = std::wstring(Tr(S_DETECTED)) + L" " + gOs.displayName;
    MakeControl(window, L"STATIC", os.c_str(), SS_LEFT, IDC_OS, gFont);
    MakeControl(window, L"STATIC", Tr(S_EOL_WARNING), SS_LEFT, IDC_WARNING, gFont);

    gList = MakeControl(window, WC_LISTVIEWW, L"",
                        WS_BORDER | WS_TABSTOP | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                        IDC_LIST, gFont);
    ListView_SetExtendedListViewStyle(gList,
                                      LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    AddColumn(0, S_COL_NAME, 300);
    AddColumn(1, S_COL_RISK, 100);
    AddColumn(2, S_COL_STATUS, 130);
    AddColumn(3, S_COL_UNDO, 100);

    gDescription = MakeControl(window, L"STATIC", Tr(S_HINT), SS_LEFT | SS_SUNKEN,
                               IDC_DESCRIPTION, gFont);
    HWND restore = MakeControl(window, L"BUTTON", Tr(S_CHK_RESTORE),
                               BS_AUTOCHECKBOX | WS_TABSTOP, IDC_RESTORE, gFont);
    SendMessageW(restore, BM_SETCHECK, BST_CHECKED, 0);

    MakeControl(window, L"BUTTON", Tr(S_BTN_RECOMMENDED), BS_PUSHBUTTON | WS_TABSTOP,
                IDC_RECOMMENDED, gFont);
    MakeControl(window, L"BUTTON", Tr(S_BTN_APPLY), BS_DEFPUSHBUTTON | WS_TABSTOP, IDC_APPLY,
                gFont);
    MakeControl(window, L"BUTTON", Tr(S_BTN_UNDO), BS_PUSHBUTTON | WS_TABSTOP, IDC_UNDO, gFont);
    MakeControl(window, L"BUTTON", Tr(S_BTN_CLOSE), BS_PUSHBUTTON | WS_TABSTOP, IDC_CLOSE, gFont);

    FillList();
}

LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_CREATE:
            CreateControls(window);
            return 0;
        case WM_SIZE:
            Layout(window);
            return 0;
        case WM_GETMINMAXINFO: {
            MINMAXINFO* info = reinterpret_cast<MINMAXINFO*>(lParam);
            info->ptMinTrackSize.x = 640;
            info->ptMinTrackSize.y = 480;
            return 0;
        }
        case WM_CTLCOLORSTATIC: {
            HDC dc = reinterpret_cast<HDC>(wParam);
            HWND control = reinterpret_cast<HWND>(lParam);
            if (control == GetDlgItem(window, IDC_TITLE)) {
                SetTextColor(dc, kAqua);
                SetBkMode(dc, TRANSPARENT);
                return reinterpret_cast<LRESULT>(GetSysColorBrush(COLOR_BTNFACE));
            }
            break;
        }
        case WM_NOTIFY: {
            NMHDR* header = reinterpret_cast<NMHDR*>(lParam);
            if (header->idFrom == IDC_LIST && header->code == LVN_ITEMCHANGED) {
                NMLISTVIEW* change = reinterpret_cast<NMLISTVIEW*>(lParam);
                if ((change->uChanged & LVIF_STATE) && (change->uNewState & LVIS_SELECTED))
                    ShowDescription(change->iItem);
            }
            break;
        }
        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case IDC_RECOMMENDED:
                    SelectRecommended();
                    return 0;
                case IDC_APPLY:
                    ApplySelected(window, SendMessageW(GetDlgItem(window, IDC_RESTORE),
                                                       BM_GETCHECK, 0, 0) == BST_CHECKED);
                    return 0;
                case IDC_UNDO:
                    UndoSelected(window);
                    return 0;
                case IDC_CLOSE:
                    DestroyWindow(window);
                    return 0;
            }
            break;
        case WM_DESTROY:
            if (gTitleFont)
                DeleteObject(gTitleFont);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

}  // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    gInstance = instance;
    InitLanguage();

    gOs = DetectOs();
    if (gOs.mask == 0) {
        MessageBoxW(nullptr, Tr(S_UNSUPPORTED_OS), Tr(S_TITLE), MB_ICONINFORMATION);
        return 1;
    }
    if (!IsElevated()) {
        MessageBoxW(nullptr, Tr(S_NOT_ADMIN), Tr(S_TITLE), MB_ICONWARNING);
        return 1;
    }

    // System Restore on Vista and 7 talks to its service over COM.
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (gOs.major >= 6)
        CoInitializeSecurity(nullptr, -1, nullptr, nullptr, RPC_C_AUTHN_LEVEL_PKT_PRIVACY,
                             RPC_C_IMP_LEVEL_IMPERSONATE, nullptr, EOAC_DYNAMIC_CLOAKING,
                             nullptr);

    INITCOMMONCONTROLSEX controls = {sizeof(controls), ICC_LISTVIEW_CLASSES};
    InitCommonControlsEx(&controls);

    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = instance;
    windowClass.hIcon = LoadIconW(instance, MAKEINTRESOURCEW(1));
    windowClass.hIconSm = windowClass.hIcon;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.hbrBackground = GetSysColorBrush(COLOR_BTNFACE);
    windowClass.lpszClassName = L"OptimizingDuckLegacy";
    RegisterClassExW(&windowClass);

    HWND window = CreateWindowExW(WS_EX_CONTROLPARENT, windowClass.lpszClassName, Tr(S_TITLE),
                                  WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 760, 600,
                                  nullptr, nullptr, instance, nullptr);
    ShowWindow(window, show);
    UpdateWindow(window);

    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        if (!IsDialogMessageW(window, &message)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    CoUninitialize();
    return static_cast<int>(message.wParam);
}
