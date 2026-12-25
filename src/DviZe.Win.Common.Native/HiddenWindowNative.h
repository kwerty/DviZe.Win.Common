#pragma once

#include <optional>
#include <Windows.h>

struct HiddenWindowHandler
{
    HWND hwnd;
    std::optional<UINT> msg;
    void* managedCallback;
};

namespace HiddenWindowNative
{
    LRESULT WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

    unsigned int RegisterHandler(HiddenWindowHandler handler);

    void* UnregisterHandler(unsigned int id);
}
