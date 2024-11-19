#pragma once
#include "Logger/Logger.h"
#include "WindowContainer/WindowContainer.h"

#include <d3d9.h>

inline bool setup = false;

inline HWND window = nullptr;
inline WNDCLASSEX windowClass = { };
inline WNDPROC originalWindowProcess = nullptr;

bool SetupWindow(const wchar_t* windowName) noexcept;
void DestroyWindow() noexcept;

class WindowManager
{
public:
	LPDIRECT3DDEVICE9 device = nullptr;
	LPDIRECT3D9 d3d9 = nullptr;

	static WindowManager& GetInstance();
	WindowContainer* GetWindowContainer() const { return m_windowContainer; }

	bool SetupWindowClass(const wchar_t* windowClassName) noexcept;
	void DestroyWindowClass() noexcept;

	bool SetupDirectX() noexcept;
	void DestroyDirectX() noexcept;

	void Setup();

	void SetupMenu(LPDIRECT3DDEVICE9 device) noexcept;
	void Destroy() noexcept;

	void Render() noexcept;

private:
	WindowManager() = default;
	void HandleButtons();
	void DrawAllWindows() const;

	static WindowManager* m_instance;
	WindowContainer* m_windowContainer = nullptr;
	Logger* m_pLogger = nullptr;
};

