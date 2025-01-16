#include "CharPaletteHandle.h"

#include "Core/logger.h"

char* palFileNames[TOTAL_PALETTE_FILES] =
{
	"Character",
	"Effect01",
	"Effect02",
	"Effect03",
	"Effect04",
	"Effect05",
	"Effect06",
	"Effect07"
};

char* CharPaletteHandle::GetPalFileAddr(const char* base, int palIndex, int fileID)
{
	//dereferencing the multi-level pointer:
	// [[[baseaddr + 0x8] + palIndex * 0x40] + fileID * 0x8] + 0x48

	// Leave for debugging:
	// intptr_t* deref1 = (intptr_t*)base + 1;
	// intptr_t* deref2 = (intptr_t*)*deref1 + (palIndex * 8);
	// intptr_t* deref2Offset = deref2 + + fileID;
	// intptr_t* finalAddr = (intptr_t*)*deref2Offset + 9;

	intptr_t* paletteAddress = (intptr_t*)*((intptr_t*)*((intptr_t*)base + 1) + (palIndex * 8) + fileID) + 9;

	return (char*)paletteAddress;
}

void CharPaletteHandle::SetPointerCharPalIndex(int* pCharPalIndex)
{
	m_pCurCharPalIndex = pCharPalIndex;
}

void CharPaletteHandle::SetPointerPersonaPalIndex(int* pPersonaPalIndex)
{
	m_pCurPersonaPalIndex = pPersonaPalIndex;
}

void CharPaletteHandle::SetPointerMeganePalIndex(int* pPersonaPalIndex)
{
	m_pCurMeganePalIndex = pPersonaPalIndex;
}

void CharPaletteHandle::SetPointerBasePal(char* pPalBaseAddr)
{
	m_pPalBaseAddr = pPalBaseAddr;
}

void CharPaletteHandle::SetCharPaletteIndex(int palIndex)
{
	if (palIndex < 0 || palIndex > MAX_PAL_INDEX)
		return;

	*m_pCurCharPalIndex = palIndex;
}

void CharPaletteHandle::SetPersonaPaletteIndex(int palIndex)
{
	if (palIndex < 0 || palIndex > MAX_PAL_INDEX)
		return;

	*m_pCurPersonaPalIndex = palIndex;
}

void CharPaletteHandle::SetMeganePaletteIndex(int palIndex)
{
	if (palIndex < -1 || palIndex > MAX_PAL_INDEX)
		return;

	*m_pCurMeganePalIndex = palIndex;
}

int CharPaletteHandle::GetOrigCharPalIndex() const
{
	return m_origCharPalIndex;
}

int CharPaletteHandle::GetOrigPersonaPalIndex() const
{
	return m_origPersonaPalIndex;
}

int CharPaletteHandle::GetOrigMeganePalIndex() const
{
	return m_origMeganePalIndex;
}

bool CharPaletteHandle::IsNullPointerPalBasePtr()
{
	return m_pPalBaseAddr == nullptr;
}

bool CharPaletteHandle::IsNullPointerCharPalIndex()
{
	return m_pCurCharPalIndex == nullptr;
}

bool CharPaletteHandle::IsNullPointerPersonaPalIndex()
{
	return m_pCurPersonaPalIndex == nullptr;
}

bool CharPaletteHandle::IsNullPointerMeganePalIndex()
{
	return m_pCurMeganePalIndex == nullptr;
}

int& CharPaletteHandle::GetCharPalIndexRef()
{
	return *m_pCurCharPalIndex;
}

int& CharPaletteHandle::GetPersonaPalIndexRef()
{
	return *m_pCurPersonaPalIndex;
}

int& CharPaletteHandle::GetMeganePalIndexRef()
{
	return *m_pCurMeganePalIndex;
}

// PersonaPalFix:Investigate
void CharPaletteHandle::ReplacePalData(IMPL_data_t* newPaletteData, int palType)
{
	SetCurrentPalInfo(&newPaletteData->palInfo);

	switch (palType)
	{
	case 1:
		ReplaceAllPalFiles(newPaletteData, m_switchCharPalIndex1);
		ReplaceAllPalFiles(newPaletteData, m_switchCharPalIndex2);
		break;

	case 2:
		ReplaceAllPalFiles(newPaletteData, m_switchPersonaPalIndex1);
		ReplaceAllPalFiles(newPaletteData, m_switchPersonaPalIndex2);
	}

	UpdatePalette();
}

void CharPaletteHandle::ReplaceSinglePalFile(const char* newPalData, PaletteFile palFile)
{
	// PersonaPalFix: maybe make a seprate function for persona counterparts, need to double check
	char* pDst1 = GetPalFileAddr(m_pPalBaseAddr, m_switchCharPalIndex1, (int)palFile);
	char* pDst2 = GetPalFileAddr(m_pPalBaseAddr, m_switchCharPalIndex2, (int)palFile);
	ReplacePalArrayInMemory(pDst1, newPalData);
	ReplacePalArrayInMemory(pDst2, newPalData);

	UpdatePalette();
}

void CharPaletteHandle::OnMatchInit()
{
	m_origCharPalIndex = *m_pCurCharPalIndex;
	m_origPersonaPalIndex = *m_pCurPersonaPalIndex;
	m_origMeganePalIndex = *m_pCurMeganePalIndex;

	BackupOrigPal();

	m_selectedCustomPalIndex = 0;

	m_switchCharPalIndex1 = *m_pCurCharPalIndex;
	m_switchPersonaPalIndex1 = *m_pCurPersonaPalIndex;
	m_switchMeganePalIndex1 = *m_pCurMeganePalIndex;

	// Assign PalIndex2 variables ensuring no conflicts with any PalIndex1
	m_switchCharPalIndex2 = GetNextValidIndex(
		m_switchCharPalIndex1, m_switchPersonaPalIndex1, m_switchMeganePalIndex1);

	m_switchPersonaPalIndex2 = GetNextValidIndex(
		m_switchPersonaPalIndex1, m_switchCharPalIndex1, m_switchMeganePalIndex1,
		m_switchCharPalIndex2); // Exclude already assigned PalIndex2

	// Special handling for m_switchMeganePalIndex1 == -1
	if (m_switchMeganePalIndex1 == -1)
	{
		m_switchMeganePalIndex2 = -1; // Allow -1 as a valid value
	}
	else
	{
		m_switchMeganePalIndex2 = GetNextValidIndex(
			m_switchMeganePalIndex1, m_switchCharPalIndex1, m_switchPersonaPalIndex1,
			m_switchCharPalIndex2, m_switchPersonaPalIndex2); // Exclude already assigned PalIndex2
	}

	// Ensure that PalIndex2 values can match if PalIndex1 values are equal
	if (m_switchCharPalIndex1 == m_switchPersonaPalIndex1)
	{
		m_switchPersonaPalIndex2 = m_switchCharPalIndex2;
	}

	// Ensure that PalIndex2 values are distinct if PalIndex1 values are not equal
	if (m_switchCharPalIndex1 != m_switchPersonaPalIndex1 && m_switchCharPalIndex2 == m_switchPersonaPalIndex2)
	{
		m_switchPersonaPalIndex2 = GetNextValidIndex(
			m_switchPersonaPalIndex1, m_switchCharPalIndex1, m_switchMeganePalIndex1,
			m_switchCharPalIndex2);
	}

	// Clear palette info
	IMPL_info_t palInfo = { "Default" };
	SetCurrentPalInfo(&palInfo);
}

int CharPaletteHandle::GetNextValidIndex(int currentIndex, int excludeIndex1, int excludeIndex2, int excludeIndex3, int excludeIndex4)
{
	// Start from the current index and find the next valid index
	int nextIndex = (currentIndex + 1) % 31;

	// Ensure the index does not conflict with any of the excluded indices
	while (
		nextIndex == currentIndex ||
		(nextIndex == excludeIndex1 && excludeIndex1 != -1) ||
		(nextIndex == excludeIndex2 && excludeIndex2 != -1) ||
		(nextIndex == excludeIndex3 && excludeIndex3 != -1) ||
		(nextIndex == excludeIndex4 && excludeIndex4 != -1))
	{
		nextIndex = (nextIndex + 1) % 31;
	}
	return nextIndex;
}

void CharPaletteHandle::OnMatchRematch()
{
	// In case of a rematch we want to start with the original palindex
	*m_pCurCharPalIndex = m_origCharPalIndex;
	*m_pCurPersonaPalIndex = m_origPersonaPalIndex;
	*m_pCurMeganePalIndex = m_origMeganePalIndex;
}

void CharPaletteHandle::UnlockUpdate()
{
	m_updateLocked = false;
}

int CharPaletteHandle::GetSelectedCustomPalIndex()
{
	return m_selectedCustomPalIndex;
}

void CharPaletteHandle::SetSelectedCustomPalIndex(int index)
{
	m_selectedCustomPalIndex = index;
}

const char* CharPaletteHandle::GetCurPalFileAddr(PaletteFile palFile)
{
	// PersonaPalFix: Can add another parameter to pass for index 
	return GetPalFileAddr(m_pPalBaseAddr, m_switchCharPalIndex1, (int)palFile);
}

const char* CharPaletteHandle::GetOrigPalFileAddr(PaletteFile palFile)
{
	const char* ret = m_origPalBackup.file0;
	ret += palFile * IMPL_PALETTE_DATALEN;
	return ret;
}

const IMPL_info_t& CharPaletteHandle::GetCurrentPalInfo() const
{
	return m_currentPalData.palInfo;
}

void CharPaletteHandle::SetCurrentPalInfo(IMPL_info_t* pPalInfo)
{
	memcpy_s(&m_currentPalData.palInfo, sizeof(IMPL_info_t), pPalInfo, sizeof(IMPL_info_t));
}

const IMPL_data_t& CharPaletteHandle::GetCurrentPalData()
{
	// PersonaPalFix: idk what to do here yet. Parameter most likely
	for (int i = 0; i < TOTAL_PALETTE_FILES; i++)
	{
		char* pDst = m_currentPalData.file0 + (i * IMPL_PALETTE_DATALEN);
		const char* pSrc = GetPalFileAddr(m_pPalBaseAddr, m_switchCharPalIndex1, i);
		memcpy(pDst, pSrc, IMPL_PALETTE_DATALEN);
		pDst += IMPL_PALETTE_DATALEN;
	}

	return m_currentPalData;
}

void CharPaletteHandle::ReplacePalArrayInMemory(char* Dst, const void* Src)
{
	// The palette datas are duplicated in the memory at offset 0x800
	// We have to overwrite both, as some characters use the duplication's address instead
	memcpy(Dst, Src, IMPL_PALETTE_DATALEN);
	memcpy(Dst + 0x800, Src, IMPL_PALETTE_DATALEN);
}

void CharPaletteHandle::ReplaceAllPalFiles(IMPL_data_t* newPaletteData, int palIndex)
{
	static const char NULLBLOCK[IMPL_PALETTE_DATALEN]{ 0 };

	// If palname is "Default" then we load the original palette from backup
	if (strncmp(newPaletteData->palInfo.palName, "Default", IMPL_PALNAME_LENGTH) == 0)
		newPaletteData = &m_origPalBackup;

	for (int i = 0; i < TOTAL_PALETTE_FILES; i++)
	{
		const char* pSrc = newPaletteData->file0 + (i * IMPL_PALETTE_DATALEN);

		if (!memcmp(NULLBLOCK, pSrc, IMPL_PALETTE_DATALEN))
			continue;

		char* pDst = GetPalFileAddr(m_pPalBaseAddr, palIndex, i);
		ReplacePalArrayInMemory(pDst, pSrc);
	}
}

void CharPaletteHandle::BackupOrigPal()
{
	LOG(2, "CharPaletteHandle::BackupOrigPal\n");

	const char* pSrc = 0;
	char* pDst = m_origPalBackup.file0;

	// PersonaPalFix: Save this one for later, come back if you notice it an issue
	for (int i = 0; i < TOTAL_PALETTE_FILES; i++)
	{
		pSrc = GetPalFileAddr(m_pPalBaseAddr, *m_pCurCharPalIndex, i);
		memcpy(pDst, pSrc, IMPL_PALETTE_DATALEN);
		pDst += IMPL_PALETTE_DATALEN;
	}

	strncpy(m_origPalBackup.palInfo.palName, "Default", IMPL_PALNAME_LENGTH);
}

void CharPaletteHandle::RestoreOrigPal()
{
	LOG(2, "CharPaletteHandle::RestoreOrigPalette\n");

	ReplacePalData(&m_origPalBackup);
}

void CharPaletteHandle::UpdatePalette()
{
	// Must not switch more than once per frame, or palette doesn't get updated!
	if (m_updateLocked)
		return;

	*m_pCurCharPalIndex = *m_pCurCharPalIndex == m_switchCharPalIndex1
		? m_switchCharPalIndex2
		: m_switchCharPalIndex1;

	*m_pCurPersonaPalIndex = *m_pCurPersonaPalIndex == m_switchPersonaPalIndex1
		? m_switchPersonaPalIndex2
		: m_switchPersonaPalIndex1;

	*m_pCurMeganePalIndex = *m_pCurMeganePalIndex == m_switchMeganePalIndex1
		? m_switchMeganePalIndex2
		: m_switchMeganePalIndex1;

	LockUpdate();
}

void CharPaletteHandle::LockUpdate()
{
	m_updateLocked = true;
}
