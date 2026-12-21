#include "SuperFLY.h"

using L = ::win32::windowCreation::windowLogger;

const wchar_t* L::wcAllText;
std::wstring L::strTextContainer;

namespace win32
{
    namespace windowCreation
    {
		// Push text to the window logger.
		void L::pushText(const wchar_t* text)
        {
           L::strTextContainer.append(text);
           L::wcAllText = L::strTextContainer.c_str();
        }

		// Get all text from the window logger.
        const wchar_t* L::getAllText()
        {
            return L::wcAllText;
        }
    }
}
