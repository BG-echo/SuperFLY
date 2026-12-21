#include "SuperFLY.h"

using L = win32::windowCreation::windowLogger;

// Entry point for the application. Initializes global strings, creates the main window, and enters the message loop.
int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    L::pushText(L"Hello SuperFLY\n");

    // Initialization
	impl::ViGEm::ViGEmClient vigemClient;
	client::clientAPI clientAPI(&vigemClient);

    win32::windowCreation::windowInstance window(hInstance, nCmdShow);

	// Main message loop
    window.updateInstance(&client::clientAPI::updateClient, clientAPI);
}