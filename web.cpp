#include <windows.h>
#include <string>

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

HWND hEdit;
int num1 = 0, num2 = 0;

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow)
{
    WNDCLASS wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = TEXT("CalcApp");

    RegisterClass(&wc);

    HWND hwnd = CreateWindow(
        wc.lpszClassName,
        TEXT("C++ Calculator"),
        WS_OVERLAPPEDWINDOW,
        200, 200, 300, 250,
        NULL, NULL, hInst, NULL
    );

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    static HWND hAdd, hSub;

    switch (msg) {
    case WM_CREATE:
        CreateWindow(TEXT("STATIC"), TEXT("Num 1:"), WS_VISIBLE | WS_CHILD,
            20, 20, 50, 20, hwnd, NULL, NULL, NULL);
        hEdit = CreateWindow(TEXT("EDIT"), TEXT(""), WS_VISIBLE | WS_CHILD | WS_BORDER,
            80, 20, 100, 20, hwnd, NULL, NULL, NULL);

        CreateWindow(TEXT("STATIC"), TEXT("Num 2:"), WS_VISIBLE | WS_CHILD,
            20, 60, 50, 20, hwnd, NULL, NULL, NULL);
        CreateWindow(TEXT("EDIT"), TEXT(""), WS_VISIBLE | WS_CHILD | WS_BORDER,
            80, 60, 100, 20, hwnd, (HMENU)2, NULL, NULL);

        hAdd = CreateWindow(TEXT("BUTTON"), TEXT("Add"), WS_VISIBLE | WS_CHILD,
            40, 110, 80, 30, hwnd, (HMENU)3, NULL, NULL);

        hSub = CreateWindow(TEXT("BUTTON"), TEXT("Subtract"), WS_VISIBLE | WS_CHILD,
            140, 110, 80, 30, hwnd, (HMENU)4, NULL, NULL);
        break;

    case WM_COMMAND:
        if (LOWORD(wp) == 3) {
            TCHAR buf1[10], buf2[10];
            GetWindowText(hEdit, buf1, 10);
            GetWindowText(GetDlgItem(hwnd, 2), buf2, 10);
            int result = _ttoi(buf1) + _ttoi(buf2);
            MessageBox(hwnd, std::to_wstring(result).c_str(),
                TEXT("Result"), MB_OK);
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}
