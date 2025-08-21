#pragma once
#include <Windows.h>
class Dialog1
{
	HBRUSH hbrBkgnd;
	Dialog1() noexcept;
	~Dialog1() noexcept;
	INT_PTR OnInitDialog(_In_ HWND hDlg);
	HBRUSH OnCtlColor(_In_ HWND hDlg, _In_ HDC hDC, _In_ HWND hWndStatic) noexcept;
	INT_PTR DialogProc(_In_ HWND hDlg, _In_ UINT Msg, _In_ WPARAM wParam, _In_ LPARAM lParam) noexcept;
public:
	static INT_PTR DoModal(_In_opt_ HWND hWndParent) noexcept;
};

