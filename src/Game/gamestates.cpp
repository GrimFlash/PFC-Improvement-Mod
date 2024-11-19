#include "gamestates.h"

#include "Core/interfaces.h"

bool isInMatch()
{
	return *g_gameVals.pGameState == GameState_InMatch;
}

bool isPaletteEditingEnabledInCurrentState()
{
	bool isEnabledInCurrentState =
		*g_gameVals.pGameState == GameState_InMatch;

	bool isEnabledInCurrentMode =
		*g_gameVals.pGameMode == GameMode_Training ||
		*g_gameVals.pGameMode == GameMode_Versus;

	return isEnabledInCurrentState && isEnabledInCurrentMode;
}

bool isTrainingToolsEnabledInCurrentState()
{
	bool isEnabledInCurrentState =
		*g_gameVals.pGameState == GameState_InMatch;

	bool isEnabledInCurrentMode =
		*g_gameVals.pGameMode == GameMode_Training ||
		*g_gameVals.pGameMode == GameMode_Versus ||
		*g_gameVals.pGameMode == GameMode_Theater;

	return isEnabledInCurrentState && isEnabledInCurrentMode;
}
