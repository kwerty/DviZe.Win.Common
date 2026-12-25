#include "pch.h"
#include "main.h"
#include "MessagePumpNative.h"
#include <Windows.h>

namespace
{
    DWORD uiThreadId;
}

namespace Kwerty::DviZe::Win
{
    private ref class MessagePumpInterop abstract sealed
    {
    public:
        static void SetUIThread()
        {
            uiThreadId = GetCurrentThreadId();
        }

        static bool Run()
        {
            DWORD error;
            auto result = MessagePumpNative::Run(&error);

            if (result < 0)
            {
                throw Win32ExceptionExtensions::FromError(NAMEOF(GetMessage), error);
            }

            return result != 0;
        }

        static void Wake()
        {
            if (PostThreadMessage(uiThreadId, WM_APP, 0, 0) == 0)
            {
                throw Win32ExceptionExtensions::FromError(NAMEOF(PostThreadMessage), GetLastError());
            }
        }
    };
}