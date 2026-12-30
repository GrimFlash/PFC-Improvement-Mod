#include "gamestates.h"

#include "Core/interfaces.h"

bool isInMatch()
{
    return g_gameVals.pGameState != nullptr
        && *g_gameVals.pGameState == GameState_InMatch;
}

bool isPaletteEditingEnabledInCurrentState()
{
    if (!isInMatch() || g_gameVals.pGameMode == nullptr)
        return false;

    const int mode = *g_gameVals.pGameMode;

    return mode == GameMode_Training ||
        mode == GameMode_Versus;
}

bool isTrainingToolsEnabledInCurrentState()
{
    if (!isInMatch() || g_gameVals.pGameMode == nullptr)
        return false;

    const int mode = *g_gameVals.pGameMode;

    return mode == GameMode_Training ||
        mode == GameMode_Versus ||
        mode == GameMode_Theater;
}
