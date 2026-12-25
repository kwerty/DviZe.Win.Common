#include "HiddenWindowInterop.h"
#include "HiddenWindowNative.h"
#include <optional>
#include <unordered_map>
#include <vector>
#include <Windows.h>

namespace
{
    unsigned int nextHandlerId;
    std::unordered_map<unsigned int, HiddenWindowHandler> handlers;
    std::vector<const HiddenWindowHandler*> fastIter;
}

LRESULT HiddenWindowNative::WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    for (const auto* handler : fastIter)
    {
        if (handler->hwnd != hWnd)
        {
            continue;
        }

        if (handler->msg.has_value()
            && handler->msg.value() != msg)
        {
            continue;
        }

        auto returnValue = InvokeCallback(hWnd, msg, wParam, lParam, handler->managedCallback);

        if (returnValue.has_value())
        {
            return returnValue.value();
        }
    }

    return DefWindowProc(hWnd, msg, wParam, lParam);
}

static void RebuildFastIter()
{
    fastIter = {};

    for (const auto& [_, handler] : handlers)
    {
        fastIter.push_back(&handler);
    }
}

unsigned int HiddenWindowNative::RegisterHandler(HiddenWindowHandler handler)
{
    auto handlerId = nextHandlerId++;
    handlers[handlerId] = handler;

    RebuildFastIter();

    return handlerId;
}

void* HiddenWindowNative::UnregisterHandler(unsigned int id)
{
    auto managedCallback = handlers[id].managedCallback;
    handlers.erase(id);

    RebuildFastIter();

    return managedCallback;
}
