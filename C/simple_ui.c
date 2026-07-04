#include <windows.h>

#define ID_EDIT 101
#define ID_BUTTON_0 1000
#define ID_BUTTON_1 1001
#define ID_BUTTON_2 1002
#define ID_BUTTON_3 1003
#define ID_BUTTON_4 1004
#define ID_BUTTON_5 1005
#define ID_BUTTON_6 1006
#define ID_BUTTON_7 1007
#define ID_BUTTON_8 1008
#define ID_BUTTON_9 1009
#define ID_BUTTON_PLUS 1010
#define ID_BUTTON_MINUS 1011
#define ID_BUTTON_MUL 1012
#define ID_BUTTON_DIV 1013
#define ID_BUTTON_EQ 1014
#define ID_BUTTON_CLEAR 1015

wchar_t input[256] = {0};

void UpdateEdit(HWND hwndEdit) {
    SetWindowTextW(hwndEdit, input);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static HWND hwndEdit;
    switch (msg) {
    case WM_CREATE: {
        hwndEdit = CreateWindowW(L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_RIGHT,
            10, 10, 260, 30, hwnd, (HMENU)ID_EDIT, NULL, NULL);

        CreateWindowW(L"BUTTON", L"1", WS_CHILD | WS_VISIBLE,
            10, 50, 50, 40, hwnd, (HMENU)ID_BUTTON_1, NULL, NULL);
        CreateWindowW(L"BUTTON", L"2", WS_CHILD | WS_VISIBLE,
            70, 50, 50, 40, hwnd, (HMENU)ID_BUTTON_2, NULL, NULL);
        CreateWindowW(L"BUTTON", L"3", WS_CHILD | WS_VISIBLE,
            130, 50, 50, 40, hwnd, (HMENU)ID_BUTTON_3, NULL, NULL);
        CreateWindowW(L"BUTTON", L"+", WS_CHILD | WS_VISIBLE,
            190, 50, 50, 40, hwnd, (HMENU)ID_BUTTON_PLUS, NULL, NULL);

        CreateWindowW(L"BUTTON", L"4", WS_CHILD | WS_VISIBLE,
            10, 100, 50, 40, hwnd, (HMENU)ID_BUTTON_4, NULL, NULL);
        CreateWindowW(L"BUTTON", L"5", WS_CHILD | WS_VISIBLE,
            70, 100, 50, 40, hwnd, (HMENU)ID_BUTTON_5, NULL, NULL);
        CreateWindowW(L"BUTTON", L"6", WS_CHILD | WS_VISIBLE,
            130, 100, 50, 40, hwnd, (HMENU)ID_BUTTON_6, NULL, NULL);
        CreateWindowW(L"BUTTON", L"-", WS_CHILD | WS_VISIBLE,
            190, 100, 50, 40, hwnd, (HMENU)ID_BUTTON_MINUS, NULL, NULL);

        CreateWindowW(L"BUTTON", L"7", WS_CHILD | WS_VISIBLE,
            10, 150, 50, 40, hwnd, (HMENU)ID_BUTTON_7, NULL, NULL);
        CreateWindowW(L"BUTTON", L"8", WS_CHILD | WS_VISIBLE,
            70, 150, 50, 40, hwnd, (HMENU)ID_BUTTON_8, NULL, NULL);
        CreateWindowW(L"BUTTON", L"9", WS_CHILD | WS_VISIBLE,
            130, 150, 50, 40, hwnd, (HMENU)ID_BUTTON_9, NULL, NULL);
        CreateWindowW(L"BUTTON", L"*", WS_CHILD | WS_VISIBLE,
            190, 150, 50, 40, hwnd, (HMENU)ID_BUTTON_MUL, NULL, NULL);

        CreateWindowW(L"BUTTON", L"C", WS_CHILD | WS_VISIBLE,
            10, 200, 50, 40, hwnd, (HMENU)ID_BUTTON_CLEAR, NULL, NULL);
        CreateWindowW(L"BUTTON", L"0", WS_CHILD | WS_VISIBLE,
            70, 200, 50, 40, hwnd, (HMENU)ID_BUTTON_0, NULL, NULL);
        CreateWindowW(L"BUTTON", L"=", WS_CHILD | WS_VISIBLE,
            130, 200, 110, 40, hwnd, (HMENU)ID_BUTTON_EQ, NULL, NULL);

        break;
    }
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id >= ID_BUTTON_0 && id <= ID_BUTTON_9) {
            int len = wcslen(input);
            if (len < sizeof(input)/sizeof(wchar_t) - 2) {
                input[len] = (wchar_t)(L'0' + (id - ID_BUTTON_0));
                input[len + 1] = 0;
            }
            UpdateEdit(hwndEdit);
        } else if (id == ID_BUTTON_CLEAR) {
            input[0] = 0;
            UpdateEdit(hwndEdit);
        } else if (id == ID_BUTTON_PLUS) {
            wcscat(input, L"+");
            UpdateEdit(hwndEdit);
        } else if (id == ID_BUTTON_MINUS) {
            wcscat(input, L"-");
            UpdateEdit(hwndEdit);
        } else if (id == ID_BUTTON_MUL) {
            wcscat(input, L"*");
            UpdateEdit(hwndEdit);
        } else if (id == ID_BUTTON_DIV) {
            wcscat(input, L"/");
            UpdateEdit(hwndEdit);
        } else if (id == ID_BUTTON_EQ) {
            MessageBoxW(hwnd, input, L"输入的表达式", MB_OK);
            input[0] = 0;
            UpdateEdit(hwndEdit);
        }
        break;
    }
    case WM_CLOSE:
        DestroyWindow(hwnd);
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE hPrevInst, LPWSTR args, int ncmdshow) {
    WNDCLASSW wc = {0};
    wc.hInstance = hInst;
    wc.lpszClassName = L"SimpleCalc";
    wc.lpfnWndProc = WndProc;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    if(!RegisterClassW(&wc)) return -1;
    HWND hwnd = CreateWindowW(wc.lpszClassName, L"简易计算器",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 300, 300,
        NULL, NULL, hInst, NULL);

    ShowWindow(hwnd, ncmdshow);

    MSG msg = {0};
    while(GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}