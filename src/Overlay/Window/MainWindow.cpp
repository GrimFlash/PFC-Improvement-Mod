#include "MainWindow.h"

#include "PaletteEditorWindow.h"

#include "Core/Settings.h"
#include "Core/Info.h"
#include "Core/interfaces.h"

#include "Overlay/imgui_utils.h"

#include "Game/gamestates.h"

#include <sstream>

MainWindow::MainWindow(const std::string& windowTitle, bool windowClosable, WindowContainer& windowContainer, ImGuiWindowFlags windowFlags)
	: IWindow(windowTitle, windowClosable, windowFlags), m_pWindowContainer(&windowContainer)
{
	m_windowTitle = MOD_WINDOW_TITLE;
	m_windowTitle += " ";
	m_windowTitle += MOD_VERSION_NUM;

#ifdef _DEBUG
	m_windowTitle += " (DEBUG)";
#endif

	m_windowTitle += "###MainTitle"; // Set unique identifier
}

void MainWindow::BeforeDraw()
{
	ImGui::SetWindowPos(m_windowTitle.c_str(), ImVec2(12, 20), ImGuiCond_FirstUseEver);

	ImVec2 windowSizeConstraints;
	switch (Settings::settingsIni.menusize)
	{
		case 1:
			windowSizeConstraints = ImVec2(250, 90);
			break;
		case 3:
			windowSizeConstraints = ImVec2(400, 130);
			break;
		default:
			windowSizeConstraints = ImVec2(330, 130);
	}

	ImGui::SetNextWindowSizeConstraints(windowSizeConstraints, ImVec2(1000, 1000));
}

void MainWindow::Draw()
{
	ImGui::Text("Toggle me with %s", Settings::settingsIni.togglebutton.c_str());
	ImGui::Separator();

	ImGui::VerticalSpacing(5);

	DrawCustomPalettesSection();
	DrawTrainingToolsSection();
	DrawLoadedSettingsValuesSection();
	DrawUtilButtons();
}

void MainWindow::DrawCustomPalettesSection() const 
{
	if (!ImGui::CollapsingHeader("Custom Palettes"))
		return;

	if (!isInMatch())
	{
		ImGui::HorizontalSpacing();
		ImGui::TextDisabled("YOU ARE NOT IN MATCH!");
	}
	else
	{
		ImGui::HorizontalSpacing();
		m_pWindowContainer->GetWindow<PaletteEditorWindow>(WindowType_PaletteEditor)->ShowAllPaletteSelections("Main");
	}

	ImGui::VerticalSpacing(15);
	ImGui::HorizontalSpacing();
	m_pWindowContainer->GetWindow<PaletteEditorWindow>(WindowType_PaletteEditor)->ShowReloadAllPalettesButton();

	if (isPaletteEditingEnabledInCurrentState())
	{
		ImGui::HorizontalSpacing();

		if (ImGui::Button("Palette editor"))
			m_pWindowContainer->GetWindow(WindowType_PaletteEditor)->ToggleOpen();
	}
}

void MainWindow::DrawTrainingToolsSection() const
{
	if (!ImGui::CollapsingHeader("Training Tools"))
		return;

	if (!isTrainingToolsEnabledInCurrentState())
	{
		ImGui::HorizontalSpacing();
		ImGui::TextDisabled("YOU ARE NOT IN VERSUS, TRAINING, OR REPLAY!");
		return;
	}

	static bool isFramedataOpen = false;

	if (isTrainingToolsEnabledInCurrentState())
	{
		ImGui::HorizontalSpacing();
		if (ImGui::Checkbox("Framedata (Beta)", &isFramedataOpen))
		{
			m_pWindowContainer->GetWindow(WindowType_FrameDataWindow)->ToggleOpen();
		}
	}
}

void MainWindow::DrawUtilButtons() const
{
	
	#ifdef _DEBUG
		if (ImGui::Button("DEBUG", BTN_SIZE))
		{
			m_pWindowContainer->GetWindow(WindowType_Debug)->ToggleOpen();
		}
	#endif

	if (ImGui::Button("Log", BTN_SIZE))
	{
		m_pWindowContainer->GetWindow(WindowType_Log)->ToggleOpen();
	}

	ImGui::SameLine();
	ImGui::ButtonUrl("Discord", MOD_LINK_DISCORD, BTN_SIZE);

	ImGui::SameLine();
	ImGui::ButtonUrl("Donate", MOD_LINK_DONATE, BTN_SIZE);

	/*
	ImGui::SameLine();
	ImGui::ButtonUrl("Forum", MOD_LINK_FORUM, BTN_SIZE);

	ImGui::SameLine();
	ImGui::ButtonUrl("GitHub", MOD_LINK_GITHUB, BTN_SIZE);
	*/
}

void MainWindow::DrawLoadedSettingsValuesSection() const
{
	if (!ImGui::CollapsingHeader("Loaded settings.ini values"))
		return;

	// Not using ImGui columns here because they are bugged if the window has always_autoresize flag. The window 
	// starts extending to infinity, if the left edge of the window touches any edges of the screen

	std::ostringstream oss;

	ImGui::BeginChild("loaded_settings", ImVec2(0, 300.0f), true, ImGuiWindowFlags_HorizontalScrollbar);

	//X-Macro
#define SETTING(_type, _var, _inistring, _defaultval) \
	oss << " " << _inistring; \
	ImGui::TextUnformatted(oss.str().c_str()); ImGui::SameLine(ImGui::GetWindowWidth() * 0.6f); \
	oss.str(""); \
	oss << "= " << Settings::settingsIni._var; \
	ImGui::TextUnformatted(oss.str().c_str()); ImGui::Separator(); \
	oss.str("");
#include "../../Core/settings.def"
#undef SETTING

	ImGui::EndChild();
}