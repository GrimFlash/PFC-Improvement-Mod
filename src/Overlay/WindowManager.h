#pragma once
#include "Logger/Logger.h"
#include "WindowContainer/WindowContainer.h"

#include <d3d9.h>

class WindowManager
{
public:
	static WindowManager& GetInstance();
	WindowContainer* GetWindowContainer() const { return m_windowContainer; }
	void Initialize(IDirect3DDevice9* device);
	void ShowStartupNotification();
	void Shutdown();
	void Render(IDirect3DDevice9* pDevice);
	void InvalidateDeviceObjects();
	void CreateDeviceObjects();
	bool IsInitialized() const { return m_initialized; }

private:
	WindowManager() = default;
	void HandleButtons();
	void DrawAllWindows() const;

	static WindowManager* m_instance;
	bool m_initialized = false;
	bool m_gameStartup = true;
	WindowContainer* m_windowContainer = nullptr;
	Logger* m_pLogger = nullptr;
};

