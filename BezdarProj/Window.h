#pragma once

#include <Windows.h>
#include <string>

class Window
{
public:
    Window(int width, int height, const std::wstring& title);

    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    int GetWidth() const { return width; }
    int GetHeight() const { return height; }
    HWND GetHandle() const { return hWnd; }

    static LRESULT CALLBACK HandleMsgSetup(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
    static LRESULT CALLBACK HandleMsgThunk(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
    LRESULT HandleMsg(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

private:
    int width = 0;
    int height = 0;
    HWND hWnd = nullptr;
    static constexpr const wchar_t* wndClassName = L"D3D_PartnerProgrammer_Class";
    HINSTANCE hInst = nullptr;
};