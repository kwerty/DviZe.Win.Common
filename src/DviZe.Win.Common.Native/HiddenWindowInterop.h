#pragma once

#include <optional>
#include <Windows.h>

std::optional<LRESULT> InvokeCallback(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, void* managedCallback);
