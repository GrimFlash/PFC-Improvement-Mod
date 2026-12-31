#include "utils.h"

#include <fstream>

bool utils_WriteFile(const char* path, void* inBuffer, unsigned long bufferSize, bool binaryFile, bool append)
{
	std::ofstream file;

	int openMode = 2;

	if (binaryFile)
		openMode = std::fstream::binary;
	if (append)
		openMode |= std::fstream::ate;

	file.open(path, openMode);

	if (!file.is_open())
	{
		return false;
	}

	file.write((char*)inBuffer, bufferSize);
	file.close();

	return true;
}

bool utils_ReadFile(const char* path, void* outBuffer, unsigned long bufferSize, bool binaryFile)
{
	std::ifstream file;

	int openMode = 1;

	if (binaryFile)
		openMode = std::fstream::binary;

	file.open(path, openMode);

	if (!file.is_open())
	{
		return false;
	}

	file.read((char*)outBuffer, bufferSize);
	file.close();

	return true;
}

std::string utf16_to_utf8(const std::wstring& wstr)
{
	if (wstr.empty()) return std::string();
	int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), NULL, 0, NULL, NULL);
	std::string strTo(size_needed, 0);
	WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), &strTo[0], size_needed, NULL, NULL);
	return strTo;
}

int SafeDereferencePtr(int* ptr)
{
	if (ptr != nullptr)
		return *ptr;

	return 0;
}
