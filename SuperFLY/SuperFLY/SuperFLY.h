#pragma once

// For Window Creation
#include "framework.h"
#include "Resource.h"
#include <string>

#define MAX_LOADSTRING 100

// For ViGEmClient
#include "XInput.h"
#include "ViGEm/Client.h"

#pragma comment(lib, "setupapi.lib")
#pragma comment(lib, "XInput.lib")


// ViGEm/wil implementation
enum ViGEmExitCodes
{
    SUPERFLY_SUCCESS = 0x0000,
    SUPERFLY_FAILED_TO_ALLOCATE_VIGEMCLIENT,
    SUPERFLY_FAILED_TO_CONNECT_VIGEMCLIENT,
    SUPERFLY_FAILED_TO_ALLOCATE_VIGEMTARGET,
    SUPERFLY_FAILED_TO_PLUGIN_VIGEMTARGET,
    SUPERFLY_INVALID_INPUT
};

// ViGEm implementation
namespace impl
{
    namespace ViGEm
    {
        class ViGEmClient
        {
        public:
            ViGEmClient();
            ~ViGEmClient();

            void mapper(const XINPUT_STATE* state);
        private:
            PVIGEM_CLIENT client;
            PVIGEM_TARGET target;
            VIGEM_ERROR er;
        };
    }
}


// Client API
namespace client
{
    class clientAPI
    {
    public:
        clientAPI(const impl::ViGEm::ViGEmClient* vigemClient);
        ~clientAPI();
        void updateClient();

    private:
        const impl::ViGEm::ViGEmClient* client_ptr;
    };
}


// Window Creation
namespace win32
{
    namespace windowCreation
    {
        // Window logging class.
        struct windowLogger
        {
            static void pushText(const wchar_t* text);
            static const wchar_t* getAllText();
        private:
            static const wchar_t* wcAllText;
            static std::wstring strTextContainer;
        };

        // Window creation class.
        class windowInstance
        {
        public:
            windowInstance(HINSTANCE hInstance, int nCmdShow);
            ~windowInstance();

            void updateInstance(void(client::clientAPI::*func)(void), client::clientAPI& clientAPI);
        private:
            // Forward declarations of functions included in this code module:
            ATOM MyRegisterClass(HINSTANCE hInstance) const;
            BOOL InitInstance(HINSTANCE, int);

        private:
            // Class Global Variables:
            HINSTANCE hInst;                                // current instance
            WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
            WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

            MSG msg;
            HACCEL hAccelTable;
        };
    }
}