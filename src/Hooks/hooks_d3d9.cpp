#include "hooks_d3d9.h"

#include "minhook.h"

#include "Core/logger.h"
#include "Game/MatchState.h"

#include <imgui.h>
#include <imgui_impl_win32.h>
#include <imgui_impl_dx9.h>

#include <intrin.h>

void hooks_d3d9::Setup()
{	
	if (MH_CreateHook(
		VirtualFunction(WindowManager::GetInstance().device, 42),
		&EndScene,
		reinterpret_cast<void**>(&EndSceneOriginal)
	)) LOG(1, "hooks_d3d9: Unable to hook EndScene()\n");

	if (MH_CreateHook(
		VirtualFunction(WindowManager::GetInstance().device, 16),
		&Reset,
		reinterpret_cast<void**>(&ResetOriginal)
	)) LOG(1, "hooks_d3d9: Unable to hook Reset()\n");

	if (MH_EnableHook(VirtualFunction(WindowManager::GetInstance().device, 42)))
		LOG(1, "Unable to enable EndScene()\n");

	if (MH_EnableHook(VirtualFunction(WindowManager::GetInstance().device, 16)))
		LOG(1, "Unable to enable Reset()\n");

	WindowManager::GetInstance().DestroyDirectX();
}

long __stdcall hooks_d3d9::EndScene(IDirect3DDevice9* device) noexcept
{
	static const auto returnAddress = _ReturnAddress();

	const auto result = EndSceneOriginal(device, device);

	// stop endscene getting called twice
	if (_ReturnAddress() == returnAddress)
		return result;

	if (!setup)
		WindowManager::GetInstance().SetupMenu(device);

	MatchState::OnUpdate();
	WindowManager::GetInstance().Render();

	return result;
}

HRESULT __stdcall hooks_d3d9::Reset(IDirect3DDevice9* device, D3DPRESENT_PARAMETERS* params) noexcept
{
	ImGui_ImplDX9_InvalidateDeviceObjects();
	const auto result = ResetOriginal(device, device, params);
	ImGui_ImplDX9_CreateDeviceObjects();
	return result;
}
