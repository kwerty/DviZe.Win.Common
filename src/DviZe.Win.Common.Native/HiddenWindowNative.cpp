#include "HiddenWindowInterop.h"
#include "HiddenWindowNative.h"
#include <memory>
#include <optional>
#include <unordered_map>
#include <vector>
#include <Windows.h>

namespace
{
    unsigned int nextHandlerId;
    std::unordered_map<unsigned int, HiddenWindowHandler> handlers;
    auto fastIter = std::make_shared<const std::vector<const HiddenWindowHandler*>>();
}

LRESULT HiddenWindowNative::WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    auto fastIter = ::fastIter;

    for (const auto* handler : *fastIter)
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
    auto fastIter = std::make_shared<std::vector<const HiddenWindowHandler*>>();

    for (const auto& [_, handler] : handlers)
    {
        fastIter->push_back(&handler);
    }

    ::fastIter = fastIter;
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
