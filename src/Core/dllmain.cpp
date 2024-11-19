#define WIN32_LEAN_AND_MEAN
#include "crashdump.h"
#include "interfaces.h"
#include "logger.h"
#include "Settings.h"

#include "minhook.h"

#include "Hooks/hooks_d3d9.h"
#include "Hooks/hooks_p4au.h"

#include <Windows.h>

#include <thread>
#include <cstdint>
#include <stdexcept>

HMODULE hOriginalDinput;

typedef HRESULT(WINAPI* DirectInput8Create_t)(HINSTANCE inst_handle, DWORD version, const IID& r_iid, LPVOID* out_wrapper, LPUNKNOWN p_unk);
DirectInput8Create_t orig_DirectInput8Create;

// Exported function
HRESULT WINAPI DirectInput8Create(HINSTANCE hinstHandle, DWORD version, const IID& r_iid, LPVOID* outWrapper, LPUNKNOWN pUnk)
{
	LOG(1, "DirectInput8Create\n");

	HRESULT ret = orig_DirectInput8Create(hinstHandle, version, r_iid, outWrapper, pUnk);

	LOG(1, "DirectInput8Create result: %d\n", ret);

	return ret;
}

void CreateCustomDirectories()
{
	LOG(1, "CreateCustomDirectories\n");

	CreateDirectory(L"P4AU_IM", NULL);
}

void P4AU_IM_Shutdown()
{
	LOG(1, "P4AU_IM_Shutdown\n");

	MH_DisableHook(MH_ALL_HOOKS);
	MH_RemoveHook(MH_ALL_HOOKS);
	MH_Uninitialize();

	WindowManager::GetInstance().Destroy();
	closeLogger();
}

bool LoadOriginalDinputDll()
{
	if (Settings::settingsIni.dinputDllWrapper == "none" || Settings::settingsIni.dinputDllWrapper == "")
	{
		char dllPath[MAX_PATH];
		GetSystemDirectoryA(dllPath, MAX_PATH);
		strcat_s(dllPath, "\\dinput8.dll");

		hOriginalDinput = LoadLibraryA(dllPath);
	}
	else
	{
		LOG(2, "Loading dinput wrapper: %s\n", Settings::settingsIni.dinputDllWrapper.c_str());
		hOriginalDinput = LoadLibraryA(Settings::settingsIni.dinputDllWrapper.c_str());
	}

	if (hOriginalDinput == INVALID_HANDLE_VALUE)
	{
		return false;
	}

	orig_DirectInput8Create = (DirectInput8Create_t)GetProcAddress(hOriginalDinput, "DirectInput8Create");

	if (!orig_DirectInput8Create)
	{
		return false;
	}

	LOG(1, "orig_DirectInput8Create: 0x%p\n", orig_DirectInput8Create);

	return true;
}

void P4AU_IM_Start(const HMODULE instance)
{
	openLogger();

	LOG(1, "Starting P4AU_IM_Start thread\n");

	CreateCustomDirectories();
	SetUnhandledExceptionFilter(UnhandledExFilter);

	if (!Settings::loadSettingsFile())
	{
		ExitProcess(0);
	}
	logSettingsIni();

	if (!LoadOriginalDinputDll())
	{
		MessageBoxA(nullptr, "Could not load original dinput8.dll!", "P4AUIM", MB_OK);
		ExitProcess(0);
	}

	if (MH_Initialize())
		LOG(1, "Unable to initialize minhook\n");

	g_interfaces.pPaletteManager = new PaletteManager();
	hooks_p4au::Setup();

}

BOOL WINAPI DllMain(
	const HMODULE instance,
	const std::uintptr_t reason,
	const void* reserved
)
{
	switch (reason)
	{ 
	case DLL_PROCESS_ATTACH:
		DisableThreadLibraryCalls(instance);
		CloseHandle(CreateThread(
			nullptr,
			0,
			reinterpret_cast<LPTHREAD_START_ROUTINE>(P4AU_IM_Start),
			instance,
			0,
			nullptr
		));
		break;

	case DLL_PROCESS_DETACH:
		P4AU_IM_Shutdown();
		FreeLibrary(hOriginalDinput);
		FreeLibraryAndExitThread(instance, 0);
		break;
	}
	return TRUE;
}
