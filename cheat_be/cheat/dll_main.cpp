#include <Windows.h>

#include "cheat/cheat.h"
#include "global/gvalue.h"

void cheat_main()
{
	cheat::get()->main();
}

BOOL WINAPI DllMain(
	HINSTANCE h_inst_dll,
	DWORD fdw_reason,
	LPVOID lpv_reserved
)
{
	if (fdw_reason == DLL_PROCESS_ATTACH)
	{
		gvalue::dll_inst = h_inst_dll;
		HANDLE h_thread = CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)cheat_main, NULL, NULL, NULL);
		if (h_thread)
		{
			CloseHandle(h_thread);
		}
	}
	return TRUE;
}