#include "SuperFLY.h"

using ec = ::ViGEmExitCodes;

using vC = ::impl::ViGEm::ViGEmClient;
using L = ::win32::windowCreation::windowLogger;

namespace impl
{
	namespace ViGEm
	{
		// ViGEmClient constructor. Allocates and connects the ViGEm client and target.
		vC::ViGEmClient()
		{
			// Setup client
			client = vigem_alloc();
			if (client == nullptr) { L::pushText(L"Error Couldn't allocate ViGEm Client.\n"); exit(ec::SUPERFLY_FAILED_TO_ALLOCATE_VIGEMCLIENT); }

			er = vigem_connect(client);
			if (!VIGEM_SUCCESS(er)) { L::pushText(L"Failed to connect ViGEm Client.\n"); exit(ec::SUPERFLY_FAILED_TO_CONNECT_VIGEMCLIENT); }

			// Setup target
			target = vigem_target_x360_alloc();
			if (target == nullptr) { L::pushText(L"Failed to allocate ViGEm Target.\n"); exit(ec::SUPERFLY_FAILED_TO_ALLOCATE_VIGEMTARGET); }

			er = vigem_target_add(client, target);
			if (!VIGEM_SUCCESS(er)) { L::pushText(L"Failed to plugin ViGEm Target.\n"); exit(ec::SUPERFLY_FAILED_TO_PLUGIN_VIGEMTARGET); }

			L::pushText(L"ViGEm Client and Target successfully initialized.\n");
		}

		// Map XINPUT_STATE to ViGEm target.
		void vC::mapper(const XINPUT_STATE* state)
		{
			if (state == nullptr) { L::pushText(L"Invalid XINPUT_STATE pointer.\n"); exit(ec::SUPERFLY_INVALID_INPUT); }
			vigem_target_x360_update(client, target, *reinterpret_cast<XUSB_REPORT*>(const_cast<XINPUT_GAMEPAD*>(&state->Gamepad)));
		}

		// ViGEmClient destructor. Removes the ViGEm target and disconnects the ViGEm client.
		vC::~ViGEmClient()
		{
			// Remove target
			vigem_target_remove(client, target);
			vigem_target_free(target);

			// Remove client
			vigem_disconnect(client);
			vigem_free(client);

			L::pushText(L"ViGEm Client and Target successfully cleaned up.\n");
		}
	}
}