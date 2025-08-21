#include "Dialog1.h"
#include "resource.h"
extern "C" extern HINSTANCE __ImageBase;

Dialog1::Dialog1() noexcept
	: hbrBkgnd{}
{
}
Dialog1::~Dialog1() noexcept
{
	if (hbrBkgnd)
		DeleteObject(hbrBkgnd);
}

INT_PTR Dialog1::OnInitDialog(_In_ HWND hDlg)
{
	return true;
}
HBRUSH Dialog1::OnCtlColor(_In_ HWND hDlg, _In_ HDC hDC, _In_ HWND hWndStatic) noexcept
{
	SetTextColor(hDC, RGB(0, 0, 255));//•¶ŽšF‚ðÂ‚É‚·‚é
	SetBkColor  (hDC, RGB(0, 255, 0));//•¶Žš”wŒiF‚ð—Î‚É‚·‚é
	if (hbrBkgnd == nullptr)
		hbrBkgnd = CreateSolidBrush(RGB(255, 0, 0));//—]”’•”•ª‚ÌF‚ðÔ‚É‚·‚é
	return hbrBkgnd;
}
INT_PTR Dialog1::DialogProc(_In_ HWND hDlg, _In_ UINT Msg, _In_ WPARAM wParam, _In_ LPARAM lParam) noexcept
{
	switch (Msg) {
	case WM_COMMAND:
		switch (LOWORD(wParam)) {
		case IDOK:
		case IDCANCEL:
			EndDialog(hDlg, IDCANCEL);
			return true;
		default:
			return false;
		}
	case WM_CTLCOLORSTATIC:
		return INT_PTR(OnCtlColor(hDlg, HDC(wParam), HWND(lParam)));
	default:
		return false;
	}
}
INT_PTR Dialog1::DoModal(_In_opt_ HWND hWndParent) noexcept
{
	Dialog1 dlg;
	return DialogBoxParamW(HINSTANCE(&__ImageBase), MAKEINTRESOURCEW(IDD_DIALOG1), hWndParent, [](HWND hDlg, UINT Msg, WPARAM wParam, LPARAM lParam) noexcept->INT_PTR
		{
			if (Msg == WM_INITDIALOG) {
				const auto p_this = reinterpret_cast<Dialog1*>(lParam);
				SetWindowLongPtrW(hDlg, DWLP_USER   , lParam);
				SetWindowLongPtrW(hDlg, DWLP_DLGPROC, LONG_PTR(static_cast<DLGPROC>([](HWND hDlg, UINT Msg, WPARAM wParam, LPARAM lParam) noexcept->INT_PTR
					{
						const auto p_this = reinterpret_cast<Dialog1*>(GetWindowLongPtrW(hDlg, DWLP_USER));
						return p_this->DialogProc(hDlg, Msg, wParam, lParam);
					})));
				return p_this->OnInitDialog(hDlg);
			}
			else
				return false;
		}, LPARAM(&dlg));
}

