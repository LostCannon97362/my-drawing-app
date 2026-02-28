#include <windows.h>

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

bool drawing = false;
POINT lastPoint;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    // Register window class
    const wchar_t CLASS_NAME[] = L"SimpleDrawingApp";
    WNDCLASS wc = {};
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor       = LoadCursor(NULL, IDC_CROSS); // Crosshair cursor for drawing

    RegisterClass(&wc);

    // Create window
    HWND hwnd = CreateWindowEx(
        0,                              // Optional window styles.
        CLASS_NAME,                     // Window class
        L"Simple Drawing App",          // Window text
        WS_OVERLAPPEDWINDOW,            // Window style
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, // Size and position
        NULL,       // Parent window
        NULL,       // Menu
        hInstance,  // Instance handle
        NULL        // Additional application data
    );

    if (hwnd == NULL)
        return 0;

    ShowWindow(hwnd, nCmdShow);

    // Message loop
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static HDC hdcMem = NULL;
    static HBITMAP hBitmap = NULL;
    static int width = 0, height = 0;

    switch (msg) {
        case WM_CREATE: {
            RECT rect;
            GetClientRect(hwnd, &rect);
            width = rect.right;
            height = rect.bottom;
            HDC hdc = GetDC(hwnd);
            hdcMem = CreateCompatibleDC(hdc);
            hBitmap = CreateCompatibleBitmap(hdc, width, height);
            SelectObject(hdcMem, hBitmap);
            // Initialize white background
            HBRUSH hBrush = CreateSolidBrush(RGB(255,255,255));
            FillRect(hdcMem, &rect, hBrush);
            DeleteObject(hBrush);
            ReleaseDC(hwnd, hdc);
            break;
        }
        case WM_SIZE: {
            // Handle resizing (optional: simple approach, clear background)
            RECT rect;
            GetClientRect(hwnd, &rect);
            width = rect.right;
            height = rect.bottom;
            if(hBitmap) DeleteObject(hBitmap);
            HDC hdc = GetDC(hwnd);
            hBitmap = CreateCompatibleBitmap(hdc, width, height);
            SelectObject(hdcMem, hBitmap);
            HBRUSH hBrush = CreateSolidBrush(RGB(255,255,255));
            FillRect(hdcMem, &rect, hBrush);
            DeleteObject(hBrush);
            ReleaseDC(hwnd, hdc);
            InvalidateRect(hwnd, NULL, TRUE);
            break;
        }
        case WM_LBUTTONDOWN:
            drawing = true;
            lastPoint.x = LOWORD(lParam);
            lastPoint.y = HIWORD(lParam);
            break;

        case WM_MOUSEMOVE:
            if (drawing && (wParam & MK_LBUTTON)) {
                POINT pt;
                pt.x = LOWORD(lParam);
                pt.y = HIWORD(lParam);
                // Draw in memory DC
                HPEN hPen = CreatePen(PS_SOLID, 2, RGB(0,0,0));
                HPEN oldpen = (HPEN)SelectObject(hdcMem, hPen);
                MoveToEx(hdcMem, lastPoint.x, lastPoint.y, NULL);
                LineTo(hdcMem, pt.x, pt.y);
                SelectObject(hdcMem, oldpen);
                DeleteObject(hPen);
                lastPoint = pt;
                InvalidateRect(hwnd, NULL, FALSE); // Redraw window
            }
            break;

        case WM_LBUTTONUP:
            drawing = false;
            break;

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            BitBlt(hdc, 0, 0, width, height, hdcMem, 0, 0, SRCCOPY);
            EndPaint(hwnd, &ps);
            break;
        }
        case WM_DESTROY:
            if (hBitmap) DeleteObject(hBitmap);
            if (hdcMem) DeleteDC(hdcMem);
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}