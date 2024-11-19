#include "characters.h"

#include <vector>

const std::vector<std::string> charNames
{
	"Yu",			//00
	"Yosuke",		//01
	"Chie",			//02
	"Yukiko",		//03
	"Kanji",		//04
	"Teddie",		//05
	"Naoto",		//06
	"Mitsuru",		//07
	"Akihiko",		//08
	"Aigis",		//09
	"Elizabeth",	//10
	"Labrys",		//11
	"Shabrys",		//12
	"Yukari",		//13
	"Junpei",		//14
	"Minazuki",		//15
	"Sho",			//16
	"Rise",			//17
	"Ken",			//18
	"Adachi",		//19
	"Margaret",		//20
	"Marie"			//21
};

int getCharactersCount()
{
	return charNames.size();
}

const std::string& getCharacterNameByIndexA(int charIndex)
{
	const static std::string UNKNOWN = "Unknown";

	if (charIndex < getCharactersCount())
		return charNames[charIndex];

	return UNKNOWN;
}

std::wstring getCharacterNameByIndexW(int charIndex)
{
	const std::string& charName = getCharacterNameByIndexA(charIndex);
	return std::wstring(charName.begin(), charName.end());
}

bool isCharacterIndexOutOfBound(int charIndex)
{
	return getCharactersCount() < charIndex;
}