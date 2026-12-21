#include "SuperFLY.h"

using L = ::win32::windowCreation::windowLogger;
using vC = ::impl::ViGEm::ViGEmClient;

namespace client
{
	clientAPI::clientAPI(const vC* vigemClient)
	{
		if(vigemClient == nullptr) { L::pushText(L"Error: ViGEmClient pointer is null.\n");			exit(ViGEmExitCodes::SUPERFLY_INVALID_INPUT); }
		client_ptr = vigemClient;
	}

	clientAPI::~clientAPI()
	{
		client_ptr = nullptr;
	}

	void clientAPI::updateClient()
	{
		XINPUT_STATE state;
		DWORD result = XInputGetState(0, &state);
		if (result != ERROR_SUCCESS) { L::pushText(L"Error: Failed to get XInput state.\n"); exit(ViGEmExitCodes::SUPERFLY_INVALID_INPUT); }
		const_cast<vC*>(client_ptr)->mapper(&state);
	}
}