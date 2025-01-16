#pragma once
#include "Palette/impl_format.h"

#define MAX_PAL_INDEX 30
#define TOTAL_PALETTE_FILES 8

extern char* palFileNames[TOTAL_PALETTE_FILES];

enum PaletteFile
{
	PaletteFile_Character,
	PaletteFile_Effect1,
	PaletteFile_Effect2,
	PaletteFile_Effect3,
	PaletteFile_Effect4,
	PaletteFile_Effect5,
	PaletteFile_Effect6,
	PaletteFile_Effect7
};

class CharPaletteHandle
{
	friend class PaletteManager;

	int* m_pCurCharPalIndex;
	int m_origCharPalIndex;

	int* m_pCurPersonaPalIndex;
	int m_origPersonaPalIndex;

	int* m_pCurMeganePalIndex;
	int m_origMeganePalIndex;

	const char* m_pPalBaseAddr;
	IMPL_data_t m_origPalBackup;
	IMPL_data_t m_currentPalData;

	int m_switchCharPalIndex1;
	int m_switchCharPalIndex2;

	int m_switchPersonaPalIndex1;
	int m_switchPersonaPalIndex2;

	int m_switchMeganePalIndex1;
	int m_switchMeganePalIndex2;

	int m_selectedCustomPalIndex;
	bool m_updateLocked;

public:
	void SetPointerCharPalIndex(int* pPalIdx);
	void SetPointerPersonaPalIndex(int* pPalIdx);
	void SetPointerMeganePalIndex(int* pPalIdx);

	void SetPointerBasePal(char* pPalBaseAddr);
	bool IsNullPointerPalBasePtr();

	bool IsNullPointerCharPalIndex();
	bool IsNullPointerPersonaPalIndex();
	bool IsNullPointerMeganePalIndex();

	int& GetCharPalIndexRef();
	int& GetPersonaPalIndexRef();
	int& GetMeganePalIndexRef();

	int GetOrigCharPalIndex() const;
	int GetOrigPersonaPalIndex() const;
	int GetOrigMeganePalIndex() const;

private:
	void SetCharPaletteIndex(int palIndex);
	void SetPersonaPaletteIndex(int palIndex);
	void SetMeganePaletteIndex(int palIndex);

	void ReplacePalData(IMPL_data_t* newPaletteData, int palType = 1);
	void OnMatchInit();
	int GetNextValidIndex(int currentIndex, int excludeIndex1, int excludeIndex2, int excludeIndex3 = -1, int excludeIndex4 = -1);
	void OnMatchRematch();
	void LockUpdate();
	void UnlockUpdate();
	int GetSelectedCustomPalIndex();
	void SetSelectedCustomPalIndex(int index);
	const char* GetCurPalFileAddr(PaletteFile palFile);
	const char* GetOrigPalFileAddr(PaletteFile palFile);
	const IMPL_info_t& GetCurrentPalInfo() const;
	void SetCurrentPalInfo(IMPL_info_t* pPalInfo);
	const IMPL_data_t& GetCurrentPalData();
	char* GetPalFileAddr(const char* base, int palIdx, int fileIdx);
	void ReplacePalArrayInMemory(char* Dst, const void* Src);
	void ReplaceSinglePalFile(const char* newPalData, PaletteFile palFile);
	void ReplaceAllPalFiles(IMPL_data_t* newPaletteData, int palIdx);
	void BackupOrigPal();
	void RestoreOrigPal();
	void UpdatePalette();
};
