// src/f4staging/f4blk_142a90000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a9a020
namespace f4m_142a9a020 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bd6d30();
extern "C" uint8_t DAT_1437880b8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a9a020() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1437880b8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bd6d30);
}
}   // namespace f4m_142a9a020

// @f4 0x142a9a090
namespace f4m_142a9a090 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bd6d70();
extern "C" uint8_t DAT_143788058[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a9a090() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143788058);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bd6d70);
}
}   // namespace f4m_142a9a090

// @f4 0x142a9a100
namespace f4m_142a9a100 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bd6db0();
extern "C" uint8_t DAT_143788148[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a9a100() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143788148);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bd6db0);
}
}   // namespace f4m_142a9a100

// @f4 0x142a9a170
namespace f4m_142a9a170 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bd6df0();
extern "C" uint8_t DAT_143788130[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a9a170() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143788130);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bd6df0);
}
}   // namespace f4m_142a9a170

// @f4 0x142a9a2c0
namespace f4m_142a9a2c0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
	~MemoryContextScope() { DAT_146a8c9c0 = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* DAT_145edb528;   // the singleton
extern unsigned char DAT_143787cd8[];         // the setting object
void FUN_140024120();                          // creates the singleton on first use
void SettingDestructor_fRegionRandomSoundPlacementBase_Audio();
int FUN_142936bcc(void (*function)());         // atexit

// src: STRING "fRegionRandomSoundPlacementBase:Audio" (the key of the setting at DAT_143787cd8)
void InitINISetting_fRegionRandomSoundPlacementBase_Audio()
{
	{
		MemoryContextScope scope(0x63);
		FUN_140024120();
		DAT_145edb528->Add(DAT_143787cd8);
	}
	FUN_142936bcc(SettingDestructor_fRegionRandomSoundPlacementBase_Audio);
}
}   // namespace f4m_142a9a2c0

// @f4 0x142a9a330
namespace f4m_142a9a330 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
	~MemoryContextScope() { DAT_146a8c9c0 = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* DAT_145edb528;   // the singleton
extern unsigned char DAT_143787cf0[];         // the setting object
void FUN_140024120();                          // creates the singleton on first use
void SettingDestructor_fRegionSoundPlacementRandomOffset_Audio();
int FUN_142936bcc(void (*function)());         // atexit

// src: STRING "fRegionSoundPlacementRandomOffset:Audio" (the key of the setting at DAT_143787cf0)
void InitINISetting_fRegionSoundPlacementRandomOffset_Audio()
{
	{
		MemoryContextScope scope(0x63);
		FUN_140024120();
		DAT_145edb528->Add(DAT_143787cf0);
	}
	FUN_142936bcc(SettingDestructor_fRegionSoundPlacementRandomOffset_Audio);
}
}   // namespace f4m_142a9a330

// @f4 0x142a9a3a0
namespace f4m_142a9a3a0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
	~MemoryContextScope() { DAT_146a8c9c0 = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* DAT_145edb528;   // the singleton
extern unsigned char DAT_143787d08[];         // the setting object
void FUN_140024120();                          // creates the singleton on first use
void SettingDestructor_fRegionSoundPlacementZOffset_Audio();
int FUN_142936bcc(void (*function)());         // atexit

// src: STRING "fRegionSoundPlacementZOffset:Audio" (the key of the setting at DAT_143787d08)
void InitINISetting_fRegionSoundPlacementZOffset_Audio()
{
	{
		MemoryContextScope scope(0x63);
		FUN_140024120();
		DAT_145edb528->Add(DAT_143787d08);
	}
	FUN_142936bcc(SettingDestructor_fRegionSoundPlacementZOffset_Audio);
}
}   // namespace f4m_142a9a3a0

// @f4 0x142a9a430
namespace f4m_142a9a430 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
	~MemoryContextScope() { DAT_146a8c9c0 = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* DAT_145edb528;   // the singleton
extern unsigned char DAT_143787de0[];         // the setting object
void FUN_140024120();                          // creates the singleton on first use
void SettingDestructor_fReverbTransitionTime_Audio();
int FUN_142936bcc(void (*function)());         // atexit

// src: STRING "fReverbTransitionTime:Audio" (the key of the setting at DAT_143787de0)
void InitINISetting_fReverbTransitionTime_Audio()
{
	{
		MemoryContextScope scope(0x63);
		FUN_140024120();
		DAT_145edb528->Add(DAT_143787de0);
	}
	FUN_142936bcc(SettingDestructor_fReverbTransitionTime_Audio);
}
}   // namespace f4m_142a9a430

// @f4 0x142a9a4e0
namespace f4m_142a9a4e0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143787fe0;

void FUN_140024120();
void SettingDestructor_fSnapshotTransitionSecsDefault_Audio();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a9a4e0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143787fe0);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(SettingDestructor_fSnapshotTransitionSecsDefault_Audio);
}
}   // namespace f4m_142a9a4e0

// @f4 0x142a9af00
namespace f4m_142a9af00 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143788bb8;

void FUN_140024120();
void SettingDestructor_fVertibirdAvoidNodeSize();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a9af00()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143788bb8);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(SettingDestructor_fVertibirdAvoidNodeSize);
}
}   // namespace f4m_142a9af00

// @f4 0x142a9af70
namespace f4m_142a9af70 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bd7500();
extern "C" uint8_t DAT_143788bd0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a9af70() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143788bd0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bd7500);
}
}   // namespace f4m_142a9af70
