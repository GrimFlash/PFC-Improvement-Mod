#include "sigscan.h"

#include "Core/logger.h"

#include <Psapi.h>

std::vector<functionhook_t> HookManager::hooks;

intptr_t HookManager::SigScan(const char* label, const char* pattern, const char* mask, int baseOffset)
{
	//check if there is already a hook registered with same label
	int index = GetHookStructIndex(label);
	if (index != -1)
	{
		LOG(2, "%s hook already present!\n", label);
		return hooks[index].startAddress;
	}

	hooks.push_back(functionhook_t{});
	index = hooks.size() - 1;
	hooks[index].label = label;
	hooks[index].pattern = pattern;
	hooks[index].mask = mask;

	intptr_t startAddress = FindPattern(pattern, mask, baseOffset);
	hooks[index].startAddress = startAddress;

	if (!startAddress)
	{
		LOG(2, "%s signature scanning returned 0\n", label);
		return 0;
	}

	LOG(2, "%s found at: 0x%p\n", label, startAddress);

	return startAddress;
}

int HookManager::GetHookStructIndex(const char* label)
{
	for (unsigned int i = 0; i < hooks.size(); i++)
	{
		if (strcmp(hooks[i].label.c_str(), label) == 0)
			return i;
	}
	return -1;
}

intptr_t HookManager::FindPattern(const char* pattern, const char* mask, int baseOffset)
{
	////////
	//Get all module related information
	//Get process name
	TCHAR szFileName[MAX_PATH + 1];
	GetModuleFileName(NULL, szFileName, MAX_PATH + 1);

	MODULEINFO modinfo = { 0 };
	HMODULE hModule = GetModuleHandle(szFileName);
	if (hModule == 0)
		return 0;
	GetModuleInformation(GetCurrentProcess(), hModule, &modinfo, sizeof(MODULEINFO));
	////////

	//Assign our base and module size
	//Having the values right is ESSENTIAL, this makes sure
	//that we don't scan unwanted memory and leading our game to crash
	intptr_t base = (intptr_t)modinfo.lpBaseOfDll + baseOffset;
	intptr_t size = (intptr_t)modinfo.SizeOfImage - baseOffset;

	//Get length for our mask, this will allow us to loop through our array
	intptr_t patternLength = (intptr_t)strlen(mask);

	for (intptr_t i = 0; i < size - patternLength; i++)
	{
		bool found = true;
		for (intptr_t j = 0; j < patternLength; j++)
		{
			//if we have a ? in our mask then we have true by default, 
			//or if the bytes match then we keep searching until finding it or not
			found &= mask[j] == '?' || pattern[j] == *(char*)(base + i + j);
		}
		//found = true, our entire pattern was found
		//return the memory addy so we can write to it
		if (found)
		{
			return base + i;
		}
	}
	return NULL;
}