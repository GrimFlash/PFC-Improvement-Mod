#include "WindowContainer.h"

#include "Overlay/Window/MainWindow.h"
#include "Overlay/Window/LogWindow.h"
#include "Overlay/Window/DebugWindow.h"
#include "Overlay/Window/PaletteEditorWindow.h"
#include "Overlay/Window/Framedata.h"

#include "Core/Info.h"

WindowContainer::WindowContainer()
{
	AddWindow(WindowType_Main,
		new MainWindow(MOD_WINDOW_TITLE, false, *this, ImGuiWindowFlags_AlwaysAutoResize));

	AddWindow(WindowType_Log,
		new LogWindow("Log", true, *(ImGuiLogger*)g_imGuiLogger,
			ImGuiWindowFlags_NoCollapse));

	AddWindow(WindowType_Debug,
		new DebugWindow("DEBUG", true));

	AddWindow(WindowType_PaletteEditor,
		new PaletteEditorWindow("Palette Editor", true));

	AddWindow(WindowType_FrameDataWindow,
		new FrameDataWindow("Framedata", true));
}
