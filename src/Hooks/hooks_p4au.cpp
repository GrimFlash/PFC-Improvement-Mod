#include "hooks_p4au.h"

#include "minhook.h"

#include "Core/Info.h"
#include "Core/logger.h"
#include "Core/interfaces.h"
#include "Game/MatchState.h"
#include "Game/gamestates.h"
#include "Overlay/WindowManager.h"
#include "sigscan.h"
#include "hooks_d3d9.h"

inline bool gameStartup = false;

intptr_t GetGameStateAddr = 0;
__int64 (__fastcall* pGetGameStateOriginal)(__int64, int); // Original function. Type, calling convention, and parameters MUST match original
__int64 __stdcall GetGameStateDetour(__int64 a1, int a2) // Detour function
{
	_asm
	{
		add rcx, 90h
		lea r12, g_gameVals.pGameMode
		mov[r12], rcx

		add rcx, 4h
		lea r12, g_gameVals.pGameState
		mov[r12], rcx
	}

	// Menu will be toggleable starting at the title screen
	if (gameStartup == false && *g_gameVals.pGameState == GameState_IntroVideoPlaying)
	{
		WindowManager::GetInstance().Setup();
		hooks_d3d9::Setup();

		gameStartup = true;
	}

	if (*g_gameVals.pGameState == GameState_VictoryScreen || GameState_MainMenu || GameState_SimpleResults)
		MatchState::OnMatchEnd();
	
	return pGetGameStateOriginal(a1, a2); // Return original function
}

intptr_t GetFrameCounterAddr = 0;
__int64(__fastcall* pGetFrameCounterOriginal)(__int64);
__int64 __stdcall GetFrameCounterDetour(__int64 a1)
{
	__asm
	{
		add rcx, 24C78h
		lea rbx, g_gameVals.pFrameCount
		mov[rbx], rcx
	}

	return pGetFrameCounterOriginal(a1);
}

intptr_t GetPaletteIndexPointersOnlineAddr = 0;
__int64(__fastcall* pGetPaletteIndexPointersOnlineOriginal)(__int64);
__int64 __stdcall GetPaletteIndexPointersOnlineDetour(__int64 a1)
{
	static int* pCharPalIndex = nullptr;
	static int* pPersonaPalIndex = nullptr;
	static int* pMeganePalIndex = nullptr;

	__asm
	{
		push rcx
		push rdi
		add rcx, 4FB410h
		lea rdi, [rcx]
		mov pCharPalIndex, rdi
		add rdi, 4h
		mov pPersonaPalIndex, rdi
		add rdi, 8h
		mov pMeganePalIndex, rdi
	}

	g_interfaces.player1.GetPalHandle().SetPointerCharPalIndex(pCharPalIndex);
	g_interfaces.player1.GetPalHandle().SetPointerPersonaPalIndex(pPersonaPalIndex);
	g_interfaces.player1.GetPalHandle().SetPointerMeganePalIndex(pMeganePalIndex);
	
	__asm
	{
		add rcx, 1Ch
		lea rdi, [rcx]
		mov pCharPalIndex, rdi
		add rdi, 4h
		mov pPersonaPalIndex, rdi
		add rdi, 8h
		mov pMeganePalIndex, rdi
	}

	g_interfaces.player2.GetPalHandle().SetPointerCharPalIndex(pCharPalIndex);
	g_interfaces.player2.GetPalHandle().SetPointerPersonaPalIndex(pPersonaPalIndex);
	g_interfaces.player2.GetPalHandle().SetPointerMeganePalIndex(pMeganePalIndex);

	__asm
	{
		pop rcx
		pop rdi
	}

	return pGetPaletteIndexPointersOnlineOriginal(a1);
}

intptr_t GetPaletteIndexPointersOfflineAddr = 0;
__int64(__fastcall* pGetPaletteIndexPointersOfflineOriginal)(uintptr_t*);
__int64 __stdcall GetPaletteIndexPointersOfflineDetour(uintptr_t* player)
{
	static int counter = 0;
	static int* pCharPalIndex = nullptr;
	static int* pPersonaPalIndex = nullptr;
	static int* pMeganePalIndex = nullptr;

	__asm
	{
		push rcx
		push r10
		lea rcx, [r11 + 58h]
		mov r10, [rcx]
		mov pCharPalIndex, r10
		add r10, 4h
		mov pPersonaPalIndex, r10
		add r10, 8h
		mov pMeganePalIndex, r10
	}

	if (counter == 0)
	{
		g_interfaces.player1.GetPalHandle().SetPointerCharPalIndex(pCharPalIndex);
		g_interfaces.player1.GetPalHandle().SetPointerPersonaPalIndex(pPersonaPalIndex);
		g_interfaces.player1.GetPalHandle().SetPointerMeganePalIndex(pMeganePalIndex);
	}
	else if (counter == 1)
	{
		g_interfaces.player2.GetPalHandle().SetPointerCharPalIndex(pCharPalIndex);
		g_interfaces.player2.GetPalHandle().SetPointerPersonaPalIndex(pPersonaPalIndex);
		g_interfaces.player2.GetPalHandle().SetPointerMeganePalIndex(pMeganePalIndex);
		counter = -1;
	}

	counter++;

	__asm
	{
		pop rcx
		pop r10
	}

	return pGetPaletteIndexPointersOfflineOriginal(player);
}

intptr_t GetMatchStateAddr = 0;
__int64(__fastcall* pGetMatchStateOriginal)(__int64);
__int64 __stdcall GetMatchStateDetour(__int64 a1)
{
	__asm
	{
		add rcx, 7Ch
		lea rdx, g_gameVals.pMatchState
		mov[rdx], rcx
	}

	MatchState::OnMatchInit();

	return pGetMatchStateOriginal(a1);
}

intptr_t GetCharObjPointersAddr = 0;
__int64(__fastcall* pGetCharObjPointersOriginal)();
__int64 __stdcall GetCharObjPointersDetour()
{
	static char* addr = nullptr;

	__asm
	{
		push rax
		push rbx
		push rcx
		push rdx
		push rsi
		push rdi
		push r8
		push r9
		push r10
		push r11

		mov rbx, rcx
		add rbx, 8h
		mov addr, rbx
	}

	g_interfaces.player1.SetCharDataPtr(addr);
	addr += 0x8;
	g_interfaces.player2.SetCharDataPtr(addr);

	__asm
	{
		pop r11
		pop r10
		pop r9
		pop r8
		pop rdi
		pop rsi
		pop rdx
		pop rcx
		pop rbx
		pop rax
	}

	return pGetCharObjPointersOriginal();
}

intptr_t GetPalBasePointersAddr = 0;
__int64(__fastcall* pGetPalBasePointersOriginal)(uintptr_t*);
__int64 __stdcall GetPalBasePointersDetour(uintptr_t* player)
{
	
	static int counter = 0;
	static char* palPointer = 0;
	
	__asm
	{
		lea rax, [rcx + 838h]
		mov rbx, [rax]
		mov palPointer, rbx
	}

	if (counter == 0)
	{
		g_interfaces.player1.GetPalHandle().SetPointerBasePal(palPointer);
	}
	else if (counter == 1)
	{
		g_interfaces.player2.GetPalHandle().SetPointerBasePal(palPointer);
	}
	else
	{
		counter = -1;
	}
	
	counter++;

	return pGetPalBasePointersOriginal(player);
	
}

void hooks_p4au::Setup()
{
	// GetGameStateAddr is scanned first to get menu initialized
	GetGameStateAddr = HookManager::SigScan("GetGameStateTitleScreen", "\x89\x91\x00\x00\x00\x00\xE9\x00\x00\x00\x00\xCC",
		"xx????x????x");

	// Create Hook
	if (MH_CreateHook(reinterpret_cast<LPVOID*>(GetGameStateAddr),
		&GetGameStateDetour,
		(LPVOID*)&pGetGameStateOriginal)
	) LOG(1, "hooks_p4au: Unable to hook GetGameState\n");

	// Enable Hook
	if (MH_EnableHook(reinterpret_cast<LPVOID*>(GetGameStateAddr)))
		LOG(1, "Unable to enable GetGameStateDetour\n");

	SigScan_p4au();
}

void hooks_p4au::EnableHooks()
{

	// GetFrameCounter
	if (MH_CreateHook(reinterpret_cast<LPVOID*>(GetFrameCounterAddr),
		&GetFrameCounterDetour,
		(LPVOID*)&pGetFrameCounterOriginal)
		) LOG(1, "hooks_p4au: Unable to hook GetFrameCounter\n");
	if (MH_EnableHook(reinterpret_cast<LPVOID*>(GetFrameCounterAddr)))
		LOG(1, "Unable to enable GetFrameCounterDetour\n");

	// GetPaletteIndexPointersOffline
	if (MH_CreateHook(reinterpret_cast<LPVOID*>(GetPaletteIndexPointersOfflineAddr),
		&GetPaletteIndexPointersOfflineDetour,
		(LPVOID*)&pGetPaletteIndexPointersOfflineOriginal)
		) LOG(1, "hooks_p4au: Unable to hook GetPaletteIndexPointersOffline\n");
	if (MH_EnableHook(reinterpret_cast<LPVOID*>(GetPaletteIndexPointersOfflineAddr)))
		LOG(1, "Unable to enable GetPaletteIndexPointersOfflineDetour\n");

	// GetPaletteIndexPointersOnline
	if (MH_CreateHook(reinterpret_cast<LPVOID*>(GetPaletteIndexPointersOnlineAddr),
		&GetPaletteIndexPointersOnlineDetour,
		(LPVOID*)&pGetPaletteIndexPointersOnlineOriginal)
		) LOG(1, "hooks_p4au: Unable to hook GetPaletteIndexPointersOnline\n");
	if (MH_EnableHook(reinterpret_cast<LPVOID*>(GetPaletteIndexPointersOnlineAddr)))
		LOG(1, "Unable to enable GetPaletteIndexPointersOnlineDetour\n");

	// GetMatchState
	if (MH_CreateHook(reinterpret_cast<LPVOID*>(GetMatchStateAddr),
		&GetMatchStateDetour,
		(LPVOID*)&pGetMatchStateOriginal)
		) LOG(1, "hooks_p4au: Unable to hook GetMatchState\n");
	if (MH_EnableHook(reinterpret_cast<LPVOID*>(GetMatchStateAddr)))
		LOG(1, "Unable to enable GetMatchStateDetour\n");

	// GetCharObjPointers
	if (MH_CreateHook(reinterpret_cast<LPVOID*>(GetCharObjPointersAddr),
		&GetCharObjPointersDetour,
		(LPVOID*)&pGetCharObjPointersOriginal)
		) LOG(1, "hooks_p4au: Unable to hook GetCharObjPointers\n");
	if (MH_EnableHook(reinterpret_cast<LPVOID*>(GetCharObjPointersAddr)))
		LOG(1, "Unable to enable GetCharObjPointersDetour\n");

	// GetPalBasePointers
	if (MH_CreateHook(reinterpret_cast<LPVOID*>(GetPalBasePointersAddr),
		&GetPalBasePointersDetour,
		(LPVOID*)&pGetPalBasePointersOriginal)
		) LOG(1, "hooks_p4au: Unable to hook GetPalBasePointers\n");
	if (MH_EnableHook(reinterpret_cast<LPVOID*>(GetPalBasePointersAddr)))
		LOG(1, "Unable to enable GetPalBasePointersDetour\n");
}

// P4U2 is a x64 game, meaning that signature scanning can be slow if you are not careful. When you add signatures here, make sure to test the speed.
// Can add a baseOffset parameter to have it start later in the module to speed up the scan
bool hooks_p4au::SigScan_p4au()
{
	GetFrameCounterAddr = HookManager::SigScan("GetFrameCounter", "\x40\x00\x53\x56\x57\x41\x00\x41\x00\x41\x00\x48\x8B\x00\x48\x83\xEC\x00\x0F\x29",
		"x?xxxx?x?x?xx?xxx?xx");

	GetPaletteIndexPointersOnlineAddr = HookManager::SigScan("GetCharPaletteIndexPointersOnline", "\x48\x89\x00\x00\x00\x55\x41\x00\x48\x83\xEC",
		"xx???xx?xxx");

	GetPaletteIndexPointersOfflineAddr = HookManager::SigScan("GetCharPaletteIndexPointersOffline", "\x49\xC7\xC2\x00\x00\x00\x00\x48\x29\x00\x4D\x8D\x00\x4D\x8D",
		"xxx????xx?xx?xx");

	GetMatchStateAddr = HookManager::SigScan("GetMatchStateAddr", "\x48\x89\x00\x00\x89\x41\x00\x48\x89\x00\x00\x89\x81\x00\x00\x00\x00\xC7\x81\x88\x00\x00\x00",
		"xx??xx?xx??xx????xxxxxx", 0x1363F330);
	
	GetCharObjPointersAddr = HookManager::SigScan("GetCharObjPointers", "\x4C\x89\x00\x00\x00\xB8\x00\x00\x00\x00\xC3\x7D",
		"xx???x????xx", 0x1363F330);

	GetPalBasePointersAddr = HookManager::SigScan("GetPalBaseAddr", "\x40\x00\x48\x83\xEC\x00\x83\x79\x18\x00\x48\x89",
		"x?xxx?xxx?xx", 0x1363F330);
	
	EnableHooks();

	return true;
}
