#pragma once

enum MatchState_
{
	MatchState_NotStarted = 0,
	MatchState_RoundCallSign = 2,
	MatchState_Fight = 3,
	MatchState_FinishSign = 4,
	MatchState_RoundUpdateSign = 5,
	MatchState_VictoryScreen = 7
};

enum GameState
{
	GameState_ArcsysLogo = 2,
	GameState_IntroVideoPlaying = 3,
	GameState_TitleScreen = 4,
	GameState_StoryMenu = 6,
	GameState_CharacterSelectionScreen = 7,
	GameState_ArcadeSelectScreen = 8,
	GameState_ScoreAttackModeSelectScreen = 8,
	GameState_GoldenArenaSelectScreen = 8,
	GameState_VersusScreen = 11,
	GameState_InMatch = 12,
	GameState_VictoryScreen = 13,
	GameState_MainMenu = 25,
	GameState_SimpleResults = 28
};

enum GameMode
{
	GameMode_Arcade = 0,
	GameMode_ScoreAttack = 1,
	GameMode_Versus = 3,
	GameMode_Story = 4,
	// GameMode_Gallery = 6,
	GameMode_Theater = 7,
	// GameMode_TitleScreen = 8,
	GameMode_Training = 9,
	GameMode_Online = 11,
	// GameMode_GoldenArena = 12,
	// GameMode_MainMenuScreen = 13,
	GameMode_Challenge = 15,
	GameMode_Lesson = 16,
};

bool isInMatch();
bool isPaletteEditingEnabledInCurrentState();
bool isTrainingToolsEnabledInCurrentState();