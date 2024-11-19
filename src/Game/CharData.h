#pragma once
#include <cstdint>

// Created with ReClass.NET 1.2 by KN4CK3R

class CharData
{
public:
	char pad_0000[20]; //0x0000
	int32_t unknownStatus1; //0x0014
	char pad_0018[4]; //0x0018
	int32_t stateChangedCount; //0x001C
	char pad_0020[24]; //0x0020
	int32_t charIndex; //0x0038
	char pad_003C[44]; //0x003C
	class hitbox* pJonbEntryBegin; //0x0068
	char pad_0070[132]; //0x0070
	int32_t hurtboxCount; //0x00F4
	int32_t hitboxCount; //0x00F8
	char pad_00FC[60]; //0x00FC
	char* current_sprite; //0x0138
	char pad_0140[320]; //0x0140
	class CharData* ownerEntity; //0x0280
	char pad_0288[300]; //0x0288
	int32_t facingLeft; //0x03B4
	int32_t position_x; //0x03B8
	int32_t position_y; //0x03BC
	char pad_03C0[4]; //0x03C0
	int32_t offsetX_1; //0x03C4
	char pad_03C8[4]; //0x03C8
	int32_t rotationDegrees; //0x03CC
	char pad_03D0[8]; //0x03D0
	int32_t scaleX; //0x03D8
	int32_t scaleY; //0x03DC
	char pad_03E0[72]; //0x03E0
	int32_t position_x_dupe; //0x0428
	int32_t position_y_dupe; //0x042C
	char pad_0430[16]; //0x0430
	int32_t offsetX_2; //0x0440
	char pad_0444[20]; //0x0444
	int32_t offsetY_2; //0x0458
	char pad_045C[7268]; //0x045C
	char lastAction[32]; //0x20C0
	char currentAction[32]; //0x20E0
	char pad_2100[540]; //0x2100
	int32_t blockstun; //0x231C
	char pad_2320[9664]; //0x2320
	int32_t hitstun; //0x48E0
	char pad_48E4[5864]; //0x48E4
}; //Size: 0x5FCC