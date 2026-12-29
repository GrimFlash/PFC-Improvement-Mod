#include "WindowManager.h"

#include "fonts.h"
#include "NotificationBar/NotificationBar.h"
#include "WindowContainer/WindowContainer.h"
#include "Window/LogWindow.h"

#include "Core/Info.h"
#include "Core/interfaces.h"
#include "Core/logger.h"
#include "Core/utils.h"

#include "Game/gamestates.h"

#include <imgui.h>
#include <imgui_impl_win32.h>
#include <imgui_impl_dx9.h>
#include <ctime>
#include <Hooks/hooks_p4au.h>

#define DEFAULT_ALPHA 0.87f

int keyToggleMainWindow;

WindowManager* WindowManager::m_instance = nullptr;

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

static WNDPROC oWndProc = nullptr;
static HWND hGameWindow = nullptr;

static LRESULT CALLBACK hkWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
		return TRUE;
	return CallWindowProcW(oWndProc, hWnd, msg, wParam, lParam);
}

WindowManager& WindowManager::GetInstance()
{
	if (m_instance == nullptr)
	{
		m_instance = new WindowManager();
	}
	return *m_instance;
}

void WindowManager::Initialize(IDirect3DDevice9* device)
{
	if (m_initialized)
	{
		return;
	}
	
	LOG(2, "WindowManager::Initialize\n");

	if (!device)
	{
		LOG(2, "Direct3DDevice9 not found!\n");
		return;
	}

	D3DDEVICE_CREATION_PARAMETERS cp{};
	if (FAILED(device->GetCreationParameters(&cp)))
	{
		LOG(2, "Direct3DDevice9 failed to get Creation Parameters\n");
		return;
	}

	hGameWindow = cp.hFocusWindow;

	oWndProc = (WNDPROC)SetWindowLongPtrW(hGameWindow, GWLP_WNDPROC, (LONG_PTR)hkWndProc);
	if (!oWndProc)
		LOG(1, "Failed to hook WndProc: %lu\n", GetLastError());

	ImGui::CreateContext();

	m_initialized = ImGui_ImplWin32_Init(hGameWindow) && ImGui_ImplDX9_Init(device);
	if (!m_initialized)
	{
		LOG(2, "ImGui initialization failed!\n");
		return;
	}

	m_pLogger = g_imGuiLogger;

	m_pLogger->Log("[system] Initialization starting...\n");

	m_windowContainer = new WindowContainer();

	ImGui::StyleColorsDark();
	ImGuiStyle& style = ImGui::GetStyle();
	style.WindowBorderSize = 1;
	style.FrameBorderSize = 1;
	style.ScrollbarSize = 14;
	style.Alpha = DEFAULT_ALPHA;

	// Add default font

	float unicodeFontSize = 18;

	if (Settings::settingsIni.menusize == 1)
	{
		ImFont* font = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedBase85TTF(TinyFont_compressed_data_base85, 10);
		unicodeFontSize = 14;
	}
	else if (Settings::settingsIni.menusize == 3)
	{
		ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(DroidSans_compressed_data, DroidSans_compressed_size, 20);
		unicodeFontSize = 25;
	}
	else
	{
		ImGui::GetIO().Fonts->AddFontDefault();
	}

	// Add Unicode font

	ImFontConfig config;
	config.MergeMode = true;
	config.OversampleH = 1;
	config.OversampleV = 1;
	config.PixelSnapH = true;

	const ImWchar* ranges = ImGui::GetIO().Fonts->GetGlyphRangesJapanese();
	ranges = ranges + 2; // Skip default ranges to prevent overwriting the default font

	ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(mplusMedium_compressed_data, mplusMedium_compressed_size,
		unicodeFontSize, &config, ranges);

	// Set up toggle button
	keyToggleMainWindow = Settings::getButtonValue(Settings::settingsIni.togglebutton);
	m_pLogger->Log("[system] Toggling key set to '%s'\n", Settings::settingsIni.togglebutton.c_str());


	// Load custom palettes
	g_interfaces.pPaletteManager->LoadAllPalettes();

	// Calling a frame to initialize beforehand to prevent a crash upon first call of Update() if the game window is not focused.
	ImGui_ImplDX9_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
	ImGui::EndFrame();

	srand(time(NULL));

	m_pLogger->Log("[system] Finished initialization\n");
	m_pLogger->LogSeparator();
	LOG(2, "Initialize end\n");

	hooks_p4au::Setup();
}

void WindowManager::ShowStartupNotification()
{
	if (m_gameStartup)
	{
		std::string notificationText = MOD_WINDOW_TITLE;
		notificationText += " ";
		notificationText += MOD_VERSION_NUM;

#ifdef _DEBUG
		notificationText += " (DEBUG)";
#endif
		g_notificationBar->AddNotification("%s (Press %s to open the main window)",
			notificationText.c_str(), Settings::settingsIni.togglebutton.c_str());

		m_gameStartup = false;
	}
}

void WindowManager::Shutdown() 
{
	if (!m_initialized)
		return;

	LOG(2, "WindowManager::Shutdown\n");

	SAFE_DELETE(m_windowContainer);
	delete m_instance;

	if (oWndProc)
		SetWindowLongPtrW(hGameWindow, GWLP_WNDPROC, (LONG_PTR)oWndProc);

	ImGui_ImplDX9_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}

void WindowManager::InvalidateDeviceObjects()
{
	if (!m_initialized)
	{
		return;
	}

	LOG(2, "WindowManager::InvalidateDeviceObjects\n");
	ImGui_ImplDX9_InvalidateDeviceObjects();
}

void WindowManager::CreateDeviceObjects()
{
	if (!m_initialized)
	{
		return;
	}

	LOG(2, "WindowManager::CreateDeviceObjects\n");
	ImGui_ImplDX9_CreateDeviceObjects();
}

void WindowManager::Render(IDirect3DDevice9* pDevice)
{
	if (!m_initialized)
	{
		return;
	}

	LOG(7, "WindowManager::Render\n");

	HandleButtons();

	ImGui_ImplDX9_NewFrame();
	ImGui_ImplWin32_NewFrame();

	// without backbuffer, ImGui clamps it's windows in a small rectangle
	IDirect3DSurface9* backBuffer = nullptr;
	if (SUCCEEDED(pDevice->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &backBuffer))) {
		D3DSURFACE_DESC desc{};
		if (SUCCEEDED(backBuffer->GetDesc(&desc))) {
			ImGui::GetIO().DisplaySize = ImVec2(static_cast<float>(desc.Width), static_cast<float>(desc.Height));
		}
		backBuffer->Release();
	}

	ImGui::NewFrame();

	bool isMainWindowOpen =
		m_windowContainer->GetWindow(WindowType_Main)->IsOpen();
	bool isDebugWindowOpen =
		m_windowContainer->GetWindow(WindowType_Debug)->IsOpen();
	bool isLogWindowOpen =
		m_windowContainer->GetWindow(WindowType_Log)->IsOpen();
	bool isPaletteEditorWindowOpen =
		m_windowContainer->GetWindow(WindowType_PaletteEditor)->IsOpen();
	bool isFrameDataWindowOpen =
		m_windowContainer->GetWindow(WindowType_FrameDataWindow)->IsOpen();

	/*
	if (*g_gameVals.pGameState == GameState_InMatch)
	{
		ImGui::GetIO().MouseDrawCursor = isMainWindowOpen || isDebugWindowOpen || isLogWindowOpen
		|| isPaletteEditorWindowOpen || isFrameDataWindowOpen;
	}
	*/

	DrawAllWindows();

	g_notificationBar->DrawNotifications();

	ImGui::Render();
	ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
}

void WindowManager::HandleButtons()
{
	if (!m_initialized)
	{
		return;
	}

	if (ImGui::IsKeyPressed(keyToggleMainWindow, false))
	{
		m_windowContainer->GetWindow(WindowType_Main)->ToggleOpen();
	}
}

void WindowManager::DrawAllWindows() const
{
	for (const auto& window : m_windowContainer->GetWindows())
	{
		window.second->Update();
	}
}
