// SuperFLY.cpp : Defines the entry point for the application.
//
#include "SuperFLY.h"

namespace win32
{
    namespace windowCreation
    {
        //Forward declaration of functions.
        static LRESULT CALLBACK      WndProc(HWND, UINT, WPARAM, LPARAM);
        static INT_PTR CALLBACK      About(HWND, UINT, WPARAM, LPARAM);

        // Create window instance.
        windowInstance::windowInstance(HINSTANCE hInstance, int nCmdShow)
            : hInst(hInstance), szTitle(), szWindowClass(), msg()
        {
            // Initialize global strings
            LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
            LoadStringW(hInstance, IDC_SUPERFLY, szWindowClass, MAX_LOADSTRING);
            MyRegisterClass(hInstance);

            // Perform application initialization:
            if (!InitInstance(hInstance, nCmdShow))
            {
                exit(FALSE);
            }

            hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_SUPERFLY));
        }

        // Destroy window instance.
        windowInstance::~windowInstance()
        {
            exit((int)msg.wParam);
        }

        // Update window instance
        void windowInstance::updateInstance(void(client::clientAPI::*func)(void), client::clientAPI& clientAPI)
        {
            // Main message loop:
            while (GetMessage(&msg, nullptr, 0, 0))
            {
                (clientAPI.*func)();
                if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
                {
                    TranslateMessage(&msg);
                    DispatchMessage(&msg);
                }
            }
        }

        // Register the window class
        ATOM windowInstance::MyRegisterClass(HINSTANCE hInstance) const
        {
            WNDCLASSEXW wcex{};

            wcex.cbSize = sizeof(WNDCLASSEX);

            wcex.style = CS_HREDRAW | CS_VREDRAW;
            wcex.lpfnWndProc = WndProc;
            wcex.cbClsExtra = 0;
            wcex.cbWndExtra = 0;
            wcex.hInstance = hInstance;
            wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_SUPERFLY));
            wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
            wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
            wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_SUPERFLY);
            wcex.lpszClassName = szWindowClass;
            wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

            return RegisterClassExW(&wcex);
        }

        // Initialize window intstance.
        BOOL windowInstance::InitInstance(HINSTANCE hInstance, int nCmdShow)
        {
            hInst = hInstance; // Store instance handle in our global variable

            HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
                CW_USEDEFAULT, 0, 500, 500, nullptr, nullptr, hInstance, nullptr);

            if (!hWnd)
            {
                return FALSE;
            }

            ShowWindow(hWnd, nCmdShow);
            UpdateWindow(hWnd);

            return TRUE;
        }

        // Message handler for window.
        LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
        {
            switch (message)
            {
            case WM_COMMAND:
            {
                int wmId = LOWORD(wParam);
                // Parse the menu selections:
                switch (wmId)
                {
                case IDM_ABOUT:
                    DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                    break;
                case IDM_EXIT:
                    DestroyWindow(hWnd);
                    break;
                default:
                    return DefWindowProc(hWnd, message, wParam, lParam);
                }
            }
            break;
            case WM_PAINT:
            {
                PAINTSTRUCT ps;
                BeginPaint(hWnd, &ps);

                //TODO: error text is NULL
                const wchar_t* text = windowLogger::getAllText();
                RECT textArea{ 20, 10, 480, 380 };
                DrawText(ps.hdc, text, static_cast<int>(wcslen(text)), &textArea, DT_LEFT | DT_TOP);

                EndPaint(hWnd, &ps);
            }
            break;
            case WM_DESTROY:
                PostQuitMessage(0);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
            return 0;
        }

        // Message handler for about box.
        INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
        {
            UNREFERENCED_PARAMETER(lParam);
            switch (message)
            {
            case WM_INITDIALOG:
                return (INT_PTR)TRUE;

            case WM_COMMAND:
                if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
                {
                    EndDialog(hDlg, LOWORD(wParam));
                    return (INT_PTR)TRUE;
                }
                break;
            }
            return (INT_PTR)FALSE;
        }
    }
}
