#pragma once

#include "Game/Player.h"
#include "Palette/PaletteManager.h"

struct interfaces_t
{
	Player player1;
	Player player2;

	PaletteManager* pPaletteManager;
};

struct gameVals_t
{
	int* pGameState;
	int* pGameMode;
	int* pMatchState;

	unsigned* pFrameCount;
};

extern interfaces_t g_interfaces;
extern gameVals_t g_gameVals;

void CleanupInterfaces();