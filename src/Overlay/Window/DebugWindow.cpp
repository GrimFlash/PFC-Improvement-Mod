#include "DebugWindow.h"

#include "Core/interfaces.h"
#include "Core/Settings.h"
#include "Core/utils.h"
#include "Overlay/NotificationBar/NotificationBar.h"
#include "Overlay/WindowManager.h"

void DebugWindow::Draw()
{
	if (m_showDemoWindow)
	{
		ImGui::ShowDemoWindow(&m_showDemoWindow);
	}

	DrawImGuiSection();

	DrawGameValuesSection();

	DrawNotificationSection();
}

void DebugWindow::DrawImGuiSection()
{
	if (!ImGui::CollapsingHeader("ImGui"))
		return;

	if (ImGui::TreeNode("Display"))
	{
		ImVec2 curDisplaySize = ImGui::GetIO().DisplaySize;

		ImGui::Text("Current display size: %.f %.f", curDisplaySize.x, curDisplaySize.y);

		ImGui::TreePop();
	}

	if (ImGui::TreeNode("Frame data"))
	{
		ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
		ImGui::Text("DeltaTime: %f", ImGui::GetIO().DeltaTime);
		ImGui::Text("FrameCount: %d", ImGui::GetFrameCount());

		ImGui::TreePop();
	}

	if (ImGui::Button("Demo"))
	{
		m_showDemoWindow = !m_showDemoWindow;
	}
}

void DebugWindow::DrawGameValuesSection()
{
	if (!ImGui::CollapsingHeader("Game values"))
		return;

	if (ImGui::TreeNode("Character data"))
	{
		if (!g_interfaces.player1.IsCharDataNullPtr())
			ImGui::Text("pP1CharData 0x%p", g_interfaces.player1.GetData());

		if (!g_interfaces.player2.IsCharDataNullPtr())
			ImGui::Text("pP2CharData 0x%p", g_interfaces.player2.GetData());

		if (!g_interfaces.player1.IsCharDataNullPtr())
			ImGui::Text("P1CharIndex %d", g_interfaces.player1.GetData()->charIndex);

		if (!g_interfaces.player2.IsCharDataNullPtr())
			ImGui::Text("P2CharIndex %d", g_interfaces.player2.GetData()->charIndex);

		ImGui::Separator();
		ImGui::Text("pP1CharPalIndex 0x%p", &(g_interfaces.player1.GetPalHandle().GetCharPalIndexRef()));
		ImGui::Text("pP1PersonaPalIndex 0x%p", &(g_interfaces.player1.GetPalHandle().GetPersonaPalIndexRef()));
		ImGui::Text("pP1MeganePalIndex 0x%p", &(g_interfaces.player1.GetPalHandle().GetMeganePalIndexRef()));

		ImGui::Spacing();

		ImGui::Text("pP2CharPalIndex 0x%p", &(g_interfaces.player2.GetPalHandle().GetCharPalIndexRef()));
		ImGui::Text("pP2PersonaPalIndex 0x%p", &(g_interfaces.player2.GetPalHandle().GetPersonaPalIndexRef()));
		ImGui::Text("pP2MeganePalIndex 0x%p", &(g_interfaces.player2.GetPalHandle().GetMeganePalIndexRef()));

		const int PAL_INDEX_MIN = 0;
		const int PAL_INDEX_MAX = 30;
		if (!g_interfaces.player1.GetPalHandle().IsNullPointerCharPalIndex())
			ImGui::SliderInt("P1CharPalIndex", &g_interfaces.player1.GetPalHandle().GetCharPalIndexRef(), PAL_INDEX_MIN, PAL_INDEX_MAX);

		if (!g_interfaces.player1.GetPalHandle().IsNullPointerPersonaPalIndex())
			ImGui::SliderInt("P1PersonaPalIndex", &g_interfaces.player1.GetPalHandle().GetPersonaPalIndexRef(), PAL_INDEX_MIN, PAL_INDEX_MAX);

		if (!g_interfaces.player1.GetPalHandle().IsNullPointerMeganePalIndex() && g_interfaces.player1.GetPalHandle().GetMeganePalIndexRef() != -1)
			ImGui::SliderInt("P1MeganePalIndex", &g_interfaces.player1.GetPalHandle().GetMeganePalIndexRef(), PAL_INDEX_MIN, PAL_INDEX_MAX);

		ImGui::Spacing();

		if (!g_interfaces.player2.GetPalHandle().IsNullPointerCharPalIndex())
			ImGui::SliderInt("P2CharPalIndex", &g_interfaces.player2.GetPalHandle().GetCharPalIndexRef(), PAL_INDEX_MIN, PAL_INDEX_MAX);

		if (!g_interfaces.player2.GetPalHandle().IsNullPointerPersonaPalIndex())
			ImGui::SliderInt("P2PersonaPalIndex", &g_interfaces.player2.GetPalHandle().GetPersonaPalIndexRef(), PAL_INDEX_MIN, PAL_INDEX_MAX);

		if (!g_interfaces.player1.GetPalHandle().IsNullPointerMeganePalIndex() && g_interfaces.player2.GetPalHandle().GetMeganePalIndexRef() != -1)
			ImGui::SliderInt("P2MeganePalIndex", &g_interfaces.player2.GetPalHandle().GetMeganePalIndexRef(), PAL_INDEX_MIN, PAL_INDEX_MAX);

		ImGui::Spacing();

		if (!g_interfaces.player1.GetPalHandle().IsNullPointerCharPalIndex())
			ImGui::Text("P1OrigCharPalIndex %d", g_interfaces.player1.GetPalHandle().GetOrigCharPalIndex());

		if (!g_interfaces.player1.GetPalHandle().IsNullPointerPersonaPalIndex())
			ImGui::Text("P1OrigPersonaPalIndex %d", g_interfaces.player1.GetPalHandle().GetOrigPersonaPalIndex());

		if (!g_interfaces.player1.GetPalHandle().IsNullPointerMeganePalIndex())
			ImGui::Text("P1OrigMeganePalIndex %d", g_interfaces.player1.GetPalHandle().GetOrigMeganePalIndex());

		ImGui::Spacing();

		if (!g_interfaces.player2.GetPalHandle().IsNullPointerCharPalIndex())
			ImGui::Text("P2OrigCharPalIndex %d", g_interfaces.player2.GetPalHandle().GetOrigCharPalIndex());

		if (!g_interfaces.player2.GetPalHandle().IsNullPointerPersonaPalIndex())
			ImGui::Text("P2OrigPersonaPalIndex %d", g_interfaces.player2.GetPalHandle().GetOrigPersonaPalIndex());

		if (!g_interfaces.player2.GetPalHandle().IsNullPointerMeganePalIndex())
			ImGui::Text("P2OrigMeganePalIndex %d", g_interfaces.player2.GetPalHandle().GetOrigMeganePalIndex());

		ImGui::TreePop();
	}

	if (ImGui::TreeNode("Game and Match variables"))
	{
		ImGui::Text("pGameState: 0x%p : %d", g_gameVals.pGameState, SafeDereferencePtr(g_gameVals.pGameState));
		ImGui::Text("pGameMode: 0x%p : %d", g_gameVals.pGameMode, SafeDereferencePtr(g_gameVals.pGameMode));
		ImGui::Text("pFrameCount: 0x%p : %d", g_gameVals.pFrameCount, SafeDereferencePtr((int*)g_gameVals.pFrameCount));

		ImGui::TreePop();
	}
}

void DebugWindow::DrawNotificationSection()
{
	if (!ImGui::CollapsingHeader("Notification"))
		return;

	const int BUF_SIZE = 1024;

	char text[BUF_SIZE] = "P4AUIM notification Bar example!";

	ImGui::SliderFloat("Seconds to slide", &g_notificationBar->m_secondsToSlide, 0, 15, "%.1f");
	ImGui::InputText("##Notification", text, BUF_SIZE);

	if (ImGui::Button("Add notification"))
	{
		g_notificationBar->AddNotification(text);
	}

	if (ImGui::Button("Clear notifications"))
	{
		g_notificationBar->ClearNotifications();
	}
}
