#pragma once
#include <string>
#include <vector>
#include <Windows.h>

struct functionhook_t
{
	std::string label;
	std::string pattern;
	std::string mask;
	DWORD startAddress; //address is 0 if signature scanning was unsuccessful
};

class HookManager
{
public:
	static intptr_t SigScan(const char* label, const char* pattern, const char* mask, int baseOffset = 0); // returns 0 if hook failed, baseOffset lets us
																										   // start further in the base for larger addresses

private:
	static std::vector<functionhook_t> hooks; //stores hook structs
	static int GetHookStructIndex(const char* label); //returns the index of hook struct
	static intptr_t FindPattern(const char* pattern, const char* mask, int baseOffset = 0);
};
