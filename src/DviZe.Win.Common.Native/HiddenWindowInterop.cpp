#include "pch.h"
#include "HiddenWindowEvent.h"
#include "HiddenWindowInterop.h"
#include "HiddenWindowNative.h"
#include "main.h"
#include <msclr/gcroot.h>
#include <msclr/marshal.h>
#include <msclr/marshal_cppstd.h>
#include <optional>
#include <string>
#include <Windows.h>

using namespace Kwerty::DviZe::Win;
using namespace msclr;
using namespace System;

std::optional<LRESULT> InvokeCallback(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, void* managedCallback)
{
	auto evt = gcnew HiddenWindowEvent(
		IntPtr((void*)hWnd),
		msg,
		IntPtr((void*)wParam),
		IntPtr((void*)lParam)
	);

	auto& callback = *static_cast<gcroot<Action<HiddenWindowEvent^>^>*>(managedCallback);
	callback->Invoke(evt);

	return evt->ReturnValue.HasValue
		? std::optional<LRESULT>((LRESULT)evt->ReturnValue.Value.ToPointer())
		: std::nullopt;
}

namespace Kwerty::DviZe::Win
{
	private ref class HiddenWindowInterop abstract sealed
	{
	public:
		static IntPtr CreateHiddenWindow(String^ className, String^ windowName)
		{
			auto classNameNative = msclr::interop::marshal_as<std::wstring>(className);
			auto windowNameNative = msclr::interop::marshal_as<std::wstring>(windowName);

			auto wndClass = WNDCLASSEX
			{
				.cbSize = sizeof(WNDCLASSEX),
				.lpfnWndProc = &HiddenWindowNative::WndProc,
				.lpszClassName = classNameNative.c_str(),
			};

			auto classHandle = RegisterClassEx(&wndClass);
			if (classHandle == 0)
			{
				throw Win32ExceptionExtensions::FromError(NAMEOF(RegisterClassEx), GetLastError());
			}

			auto windowHandle = CreateWindowEx(0, classNameNative.c_str(), windowNameNative.c_str(), 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL);
			if (windowHandle == NULL)
			{
				throw Win32ExceptionExtensions::FromError(NAMEOF(CreateWindowEx), GetLastError());
			}

			return IntPtr((void*)windowHandle);
		}

		static void DestroyHiddenWindow(IntPtr hwnd, String^ className)
		{
			auto hwndNative = reinterpret_cast<HWND>(hwnd.ToPointer());
			auto classNameNative = msclr::interop::marshal_as<std::wstring>(className);

			if (!DestroyWindow(hwndNative))
			{
				throw Win32ExceptionExtensions::FromError(NAMEOF(DestroyWindow), GetLastError());
			}

			if (!UnregisterClass(classNameNative.c_str(), NULL))
			{
				throw Win32ExceptionExtensions::FromError(NAMEOF(UnregisterClass), GetLastError());
			}
		}

		static UInt32 RegisterHandler(IntPtr hwnd, Nullable<UInt32> msg, Action<HiddenWindowEvent^>^ callback)
		{
			auto hwndNative = reinterpret_cast<HWND>(hwnd.ToPointer());
			auto msgNative = msg.HasValue ? std::optional<UINT>(msg.Value) : std::nullopt;

			return HiddenWindowNative::RegisterHandler(HiddenWindowHandler
			{
				.hwnd = hwndNative,
				.msg = msgNative,
				.managedCallback = new gcroot<Action<HiddenWindowEvent^>^>(callback),
			});
		}

		static void UnregisterHandler(UInt32 id)
		{
			auto callback = static_cast<gcroot<Action<HiddenWindowEvent^>^>*>(HiddenWindowNative::UnregisterHandler(id));
			delete callback;
		}
	};
}