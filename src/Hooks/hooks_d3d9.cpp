#include "hooks_d3d9.h"

#include "minhook.h"

#include "Core/logger.h"
#include "Game/MatchState.h"

#include <imgui.h>
#include <imgui_impl_win32.h>
#include <imgui_impl_dx9.h>

#include <intrin.h>

constexpr size_t d3d9VTableSize = 119;   // IDirect3DDevice9 interface has 119 methods
constexpr size_t d3d9EndSceneIndex = 42; // EndScene is the 43rd method in the vtable
constexpr size_t d3d9ResetIndex = 16;    // Reset is the 17th method in the vtable

using EndSceneFn = HRESULT(APIENTRY*)(IDirect3DDevice9*);
using ResetFn = HRESULT(APIENTRY*)(IDirect3DDevice9*, D3DPRESENT_PARAMETERS*);

EndSceneFn oEndScene = nullptr;
ResetFn oReset = nullptr;

HRESULT APIENTRY hkEndScene(IDirect3DDevice9* pDevice)
{
	WindowManager::GetInstance().Initialize(pDevice);

	MatchState::OnUpdate();

	WindowManager::GetInstance().Render(pDevice);

	return oEndScene(pDevice);
}

HRESULT APIENTRY hkReset(IDirect3DDevice9* pDevice, D3DPRESENT_PARAMETERS* params)
{
	WindowManager::GetInstance().InvalidateDeviceObjects();

	const HRESULT result = oReset(pDevice, params);
	if (SUCCEEDED(result))
	{
		WindowManager::GetInstance().CreateDeviceObjects();
	}

	ImGui_ImplDX9_CreateDeviceObjects();

	return result;
}

/*
   * @brief Reads the virtual table of a D3D9 device.
   *
   * @param vtable Pointer to the virtual table of the d3d9VTableSize size.
   *
   * @return True if the virtual table was read successfully. False otherwise.
   */
bool ReadDeviceVTable(void* (&vtable)[d3d9VTableSize])
{
	IDirect3D9* d3d = Direct3DCreate9(D3D_SDK_VERSION);
	if (!d3d)
	{
		return false;
	}

	D3DPRESENT_PARAMETERS d3dpp{};
	d3dpp.Windowed = TRUE;
	d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;
	d3dpp.hDeviceWindow = GetDesktopWindow();

	IDirect3DDevice9* d3dDevice = nullptr;

	HRESULT hr = d3d->CreateDevice(
		D3DADAPTER_DEFAULT,
		D3DDEVTYPE_NULLREF,
		GetDesktopWindow(),
		D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_DISABLE_DRIVER_MANAGEMENT,
		&d3dpp,
		&d3dDevice);

	bool ok = SUCCEEDED(hr) && d3dDevice != nullptr;
	if (ok)
	{
		memcpy(vtable, *reinterpret_cast<void***>(d3dDevice), sizeof(vtable));
	}
	if (d3dDevice)
	{
		d3dDevice->Release();
	}
	d3d->Release();
	return ok;
}

void hooks_d3d9::Setup()
{
	void* vtable[d3d9VTableSize]{};
	if (!ReadDeviceVTable(vtable))
	{
		LOG(1, "hooks_d3d9: Failed to read D3D9 device vtable\n");
		return;
	}
	
	if (MH_CreateHook(vtable[d3d9EndSceneIndex], &hkEndScene, reinterpret_cast<void**>(&oEndScene)))
		LOG(1, "hooks_d3d9: Unable to hook hkEndScene\n");

	if (MH_CreateHook(vtable[d3d9ResetIndex], &hkReset, reinterpret_cast<void**>(&oReset)))
		LOG(1, "hooks_d3d9: Unable to hook hkReset\n");

	if (MH_EnableHook(vtable[d3d9EndSceneIndex]))
		LOG(1, "Unable to enable hkEndScene\n")

	if (MH_EnableHook(vtable[d3d9ResetIndex]))
		LOG(1, "Unable to enable hkReset\n")
}