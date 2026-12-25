#include "MessagePumpNative.h"
#include <Windows.h>

BOOL MessagePumpNative::Run(DWORD* error)
{
    while (true)
    {
        MSG msg;
        auto result = GetMessage(&msg, NULL, 0, 0);

        if (result < 0)
        {
            *error = GetLastError();
            return result;
        }

        if (result == 0
            || (msg.hwnd == NULL && msg.message == WM_APP)) // Wake.
        {
            return result;
        }

        DispatchMessage(&msg);
    }
}
