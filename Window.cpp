#include "Window.h"

static Choice gUserChoice = Choice::None;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        TextOutA(hdc, 120, 20, "Choose a shape", 14);

        Rectangle(hdc, 50, 80, 150, 130);   // Circle
        Rectangle(hdc, 200, 80, 300, 130);  // Triangle
        Rectangle(hdc, 350, 80, 450, 130);  // Square

        TextOutA(hdc, 80, 95, "Circle", 6);
        TextOutA(hdc, 225, 95, "Triangle", 8);
        TextOutA(hdc, 385, 95, "Square", 6);

        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_LBUTTONDOWN: {
        int x = LOWORD(lParam);
        int y = HIWORD(lParam);

        if (x >= 50 && x <= 150 && y >= 80 && y <= 130)
            gUserChoice = Choice::Circle;
        else if (x >= 200 && x <= 300 && y >= 80 && y <= 130)
            gUserChoice = Choice::Triangle;
        else if (x >= 350 && x <= 450 && y >= 80 && y <= 130)
            gUserChoice = Choice::Square;

        if (gUserChoice != Choice::None)
            DestroyWindow(hwnd);

        return 0;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

Choice RunChoiceWindow() {
    HINSTANCE hInstance = GetModuleHandle(nullptr);

    const WCHAR CLASS_NAME[18] = L"ChoiceWindowClass";

    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        L"Select an Option",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
        CW_USEDEFAULT, CW_USEDEFAULT,
        520, 200,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    ShowWindow(hwnd, SW_SHOW);

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return gUserChoice;
}
