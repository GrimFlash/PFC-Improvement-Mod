#pragma once
#include <string>

enum CharIndex
{
	CharIndex_Yu = 0,
	CharIndex_Yosuke,
	CharIndex_Chie,
	CharIndex_Yukiko,
	CharIndex_Kanji,
	CharIndex_Teddie,
	CharIndex_Naoto,
	CharIndex_Mitsuru,
	CharIndex_Akihiko,
	CharIndex_Aigis,
	CharIndex_Elizabeth,
	CharIndex_Labrys,
	CharIndex_Shabrys,
	CharIndex_Yukari,
	CharIndex_Junpei,
	CharIndex_Minazuki,
	CharIndex_Sho,
	CharIndex_Rise,
	CharIndex_Ken,
	CharIndex_Adachi,
	CharIndex_Margaret,
	CharIndex_Marie
};

int getCharactersCount();

const std::string& getCharacterNameByIndexA(int charIndex);

std::wstring getCharacterNameByIndexW(int charIndex);

bool isCharacterIndexOutOfBound(int charIndex);