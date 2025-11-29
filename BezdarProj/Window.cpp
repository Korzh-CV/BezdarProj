#include "Window.h"
#include "Keyboard.h"
#include <stdexcept>

Window::Window(int width, int height, const std::wstring& title)
    : width(width), height(height), hInst(GetModuleHandle(nullptr))
{

    WNDCLASSEX wc = { 0 };
    wc.cbSize = sizeof(wc);
    wc.style = CS_OWNDC;
    wc.lpfnWndProc = HandleMsgSetup;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInst;
    wc.hIcon = nullptr;
    wc.hCursor = nullptr;
    wc.hbrBackground = (HBRUSH)COLOR_WINDOW;
    wc.lpszMenuName = nullptr;
    wc.lpszClassName = wndClassName;
    wc.hIconSm = nullptr;

    if (!RegisterClassEx(&wc))
    {
        throw std::runtime_error("Failed to register window class.");
    }


    RECT wr;
    wr.left = 100;
    wr.right = width + wr.left;
    wr.top = 100;
    wr.bottom = height + wr.top;

    if (!AdjustWindowRect(&wr, WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, FALSE))
    {
        throw std::runtime_error("Failed to adjust window rect.");
    }

    hWnd = CreateWindow(
        wndClassName,
        title.c_str(), 
        WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        wr.right - wr.left,
        wr.bottom - wr.top,
        nullptr,
        nullptr,
        hInst,
        this 
    );

    if (!hWnd)
    {
        throw std::runtime_error("Failed to create window handle.");
    }

    ShowWindow(hWnd, SW_SHOWDEFAULT);
}

Window::~Window()
{
    if (hWnd)
    {
        DestroyWindow(hWnd);
    }

    UnregisterClass(wndClassName, hInst);
}


LRESULT CALLBACK Window::HandleMsgSetup(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_NCCREATE)
    {
   
        const CREATESTRUCTW* const pCreate = reinterpret_cast<CREATESTRUCTW*>(lParam);
        Window* const pWnd = reinterpret_cast<Window*>(pCreate->lpCreateParams);

        SetWindowLongPtr(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pWnd));

        SetWindowLongPtr(hWnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(&Window::HandleMsgThunk));

        return pWnd->HandleMsg(hWnd, msg, wParam, lParam);
    }

    return DefWindowProc(hWnd, msg, wParam, lParam);
}


LRESULT CALLBACK Window::HandleMsgThunk(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{

    Window* const pWnd = reinterpret_cast<Window*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));

    return pWnd->HandleMsg(hWnd, msg, wParam, lParam);
}


LRESULT Window::HandleMsg(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    int X = LOWORD(lParam);

    switch (msg)
    {
    case WM_CLOSE:

        PostQuitMessage(0);
        return 0;

    case WM_KEYDOWN:

        if (!(lParam & 0x40000000))
        {
            Keyboard::GetInstance().OnKeyPressed(static_cast<unsigned char>(wParam));
        }
        break;

    case WM_KEYUP:

        Keyboard::GetInstance().OnKeyReleased(static_cast<unsigned char>(wParam));
        break;

    case WM_LBUTTONDOWN:

		Keyboard::GetInstance().SetTargetX(static_cast<float>(X));
        Keyboard::GetInstance().SetTargetFlag(true);
		break;

    default:

        return DefWindowProc(hWnd, msg, wParam, lParam);

    }
}