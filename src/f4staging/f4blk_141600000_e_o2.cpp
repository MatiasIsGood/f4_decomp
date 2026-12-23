// src/f4staging/f4blk_141600000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <float.h>

// @f4 0x14160e020
namespace f4m_14160e020 {
// Returns the string "Meshes\\AnimTextData\\AnimationOffsets".  src: STRING "Meshes\\AnimTextData\\AnimationOffsets"
const char* GetMeshesAnimTextDataAnimationOffsetsPath()
{
    return "Meshes\\AnimTextData\\AnimationOffsets";
}
}   // namespace f4m_14160e020

// @f4 0x14160e030
namespace f4m_14160e030 {
// src: reasoned name

extern unsigned char DAT_142dbea68[];

void* FUN_14160e030()
{
    return DAT_142dbea68;
}
}   // namespace f4m_14160e030

// @f4 0x14160e040
namespace f4m_14160e040 {
extern char DAT_145b02ce0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14160e040() const;
};

const void* BGSProcedureRangeExecState::FUN_14160e040() const
{
    return &DAT_145b02ce0;
}
}   // namespace f4m_14160e040

// @f4 0x14160e880
namespace f4m_14160e880 {
class AnimationClipDataSingleton;

int FUN_14160e880(const AnimationClipDataSingleton*)
{
    return 0;
}
}   // namespace f4m_14160e880

// @f4 0x14160e890
namespace f4m_14160e890 {
// src: PC_PDB_2019 0x14160e890
// AnimationClipDataSingleton::AnimationClipData::GetEventTime
// Looks one animation event up in the clip's own event list and in the bound
// animation's list, and reports the earlier of the two times.

class BSStringPool
{
public:
	class Entry;
};

// One named event of an animation clip.
struct ClipEvent
{
	BSFixedString name;   // 0x0
	float time;           // 0x8
	bool bRelative;       // 0xc
};

class ClipGeneratorData
{
public:
	char m_prefix[0x10];
	unsigned char m_numEvents;   // 0x10
	ClipEvent m_events[1];       // 0x18
};

class BoundAnimationData
{
public:
	char m_prefix[0x30];
	float m_duration;              // 0x30
	unsigned char m_numEvents;     // 0x34
	ClipEvent m_events[1];         // 0x38
};

class AnimationClipDataSingleton
{
public:
	class AnimationClipData
	{
	public:
		bool GetEventTime(const BSFixedString& arEventC, float& aTime) const;

		const ClipGeneratorData* pClipData;   // 0x0
		const BoundAnimationData* pAnimData;  // 0x8
	};
};

bool AnimationClipDataSingleton::AnimationClipData::GetEventTime(const BSFixedString& arEventC, float& aTime) const
{
	float time = FLT_MAX;
	float otherTime = FLT_MAX;
	if (pClipData == 0 || pAnimData == 0)
	{
		return false;
	}
	const float duration = pAnimData->m_duration;
	bool found = false;
	const ClipEvent* pEvent = pClipData->m_events;
	const ClipEvent* pEnd = pEvent + pClipData->m_numEvents;
	while (pEvent != pEnd)
	{
		if (found)
		{
			break;
		}
		if (pEvent->name.pData == arEventC.pData)
		{
			time = pEvent->bRelative
				? duration - pEvent->time
				: pEvent->time;
			found = true;
		}
		++pEvent;
	}
	bool foundOther = false;
	const ClipEvent* pOther = pAnimData->m_events;
	const ClipEvent* pOtherEnd = pOther + pAnimData->m_numEvents;
	while (pOther != pOtherEnd)
	{
		if (foundOther)
		{
			break;
		}
		if (pOther->name.pData == arEventC.pData)
		{
			otherTime = pOther->time;
			foundOther = true;
		}
		++pOther;
	}
	if (found || foundOther)
	{
		if (time >= otherTime)
		{
			time = otherTime;
		}
		aTime = time;
	}
	if (found || foundOther)
	{
		return true;
	}
	return false;
}
}   // namespace f4m_14160e890

// @f4 0x14160e970
namespace f4m_14160e970 {
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_14160ea00(void*, void*, void*, void*, void*);
void* FUN_141b41d40(void*, void*, void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_14160e970(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83, apArg3, apArg4);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_14160ea00(apArg1, apArg2, apArg3, DAT_1458d4170, apArg4);
}
}   // namespace f4m_14160e970

// @f4 0x14160ee10
namespace f4m_14160ee10 {
// src: symbol map - a 260-character string buffer that may point at an external string instead.
class FixedStringBuffer260 {
public:
    FixedStringBuffer260() : external(NULL), length(0) {}
    const char* c_str() const { return external != NULL ? external : ""; }

    char buffer[0x108];     // 000
    const char* external;   // 108
    uint32_t length;        // 110
};

// src: symbol map
int FormatFixedString260(FixedStringBuffer260* out, const char* format, ...);
// Join a directory and a file name into a path.
void FUN_141b456b0(const char* directory, const char* fileName, FixedStringBuffer260* path);
// Load the file at the path into the output.
void FUN_1414a73b0(void* output, const char* path, void* reserved, void* context);
// The context passed to the loader.
extern char DAT_145b02ce0[];

// src: strings "%llu.txt" and "Meshes\\AnimTextData\\AnimationOffsets" - load the animation offsets file for an id.
void FUN_14160ee10(void* unused, const uint64_t* id, void* output)
{
    FixedStringBuffer260 fileName;
    FixedStringBuffer260 path;
    FormatFixedString260(&fileName, "%llu.txt", *id);
    FUN_141b456b0("Meshes\\AnimTextData\\AnimationOffsets", fileName.c_str(), &path);
    FUN_1414a73b0(output, path.c_str(), NULL, DAT_145b02ce0);
}
}   // namespace f4m_14160ee10

// @f4 0x14160eec0
namespace f4m_14160eec0 {
struct Out14160eec0 {
    uint64_t data[2];
};
void FUN_14160f370(void* a, void* b, void* c, Out14160eec0* out, bool e, bool f, bool g);

void FUN_14160eec0(void* a, void* b, void* c, bool g)
{
    Out14160eec0 out;
    FUN_14160f370(a, b, c, &out, true, false, g);
}
}   // namespace f4m_14160eec0
