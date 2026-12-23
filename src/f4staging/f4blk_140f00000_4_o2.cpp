// src/f4staging/f4blk_140f00000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x140f04900
namespace f4m_140f04900 {
extern "C" uint32_t* FUN_140d89690(void* arg, uint32_t* out);
extern "C" void* FUN_140f1afa0(void* queue);
extern "C" void FUN_140f19ec0(void* arg1, void* arg2);
extern "C" void** FUN_140dadbf0(void* arg);
extern "C" void FUN_140f298f0(void* arg);

extern "C" char DAT_145ace580;
extern "C" char DAT_145aca380;

// FUN_140f04900: 117 bytes.
extern "C" void FUN_140f04900(void* arg1, void* arg2)
{
    (void)arg1;
    uint32_t value;
    uint32_t* pValue = FUN_140d89690(arg2, &value);
    void* ptr = FUN_140f1afa0(&DAT_145ace580);
    if (ptr != nullptr) {
        *(uint32_t*)ptr = *pValue;
        FUN_140f19ec0(&DAT_145aca380, ptr);
        return;
    }

    void** obj = FUN_140dadbf0(arg2);
    if (*obj != nullptr) {
        FUN_140f298f0(*FUN_140dadbf0(arg2));
    }
}
}   // namespace f4m_140f04900

// @f4 0x140f049a0
namespace f4m_140f049a0 {
// src: PC_PDB_2019 0x140f049a0
// ProcessLists::UpdateNonHighActors (Game/ai/ProcessLists.cpp)

extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	uint32_t GetSize() const { return size; }
};

class Actor;
// BSPointerHandle<Actor> (the handle value)
typedef uint32_t ActorHandle;

class Calendar;
// Calendar::GetHour (not bound by name)
float FUN_140d1dae0(Calendar* apCalendar);
// Calendar::pinstanceS
extern Calendar* DAT_1458d0ac0;

// Counter decremented and event signalled after the list updates (runtime-initialized)
extern long DAT_145ac8ec4;
extern void* DAT_145ac9320;

class LowListIndex
{
public:
	LowListIndex(float afUnknown, float afHour, bool abSleeping, float afSecondsPassed, unsigned int auiCount);
	static void Reset();

	unsigned int uiIndex;
};

class ProcessLists
{
public:
	enum LevelFlags
	{
		LOW = 1,
		MIDDLE_LOW = 2,
		MIDDLE_HIGH = 4,
	};

	void UpdateNonHighActors(float afSecondsPassed, bool abSleeping, LevelFlags aeFlags);
	void UpdateMiddleHighList(bool abForce);
	void UpdateMiddleLowList(bool abForce);
	void LowMovementMessages();

protected:
	void DoUpdateLowList(bool abForce);

public:
	void* pSinkVtbl00;
	void* pSingleton08;
	void* pMovementSyncSema10;
	float fCrimeUpdateTimer;
	float fRemoveExcessDeadTimer;
	int iNumberHighActors;
	int iNumberFullyEnabledHighActors;
	int iCrimeNumber;
	unsigned int hStatdetect;
	bool bRunDetection;
	bool bShowDetectionStats;
	bool bProcessHigh;
	bool bProcessLow;
	bool bProcessMHigh;
	bool bProcessMLow;
	bool bProcessSche;
	bool bShowSubtitle;
	bool bUpdatingLowList;
	float fSecondsPassedNoProcess;
	BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;
	BSTArray<ActorHandle, BSTArrayHeapAllocator> LowActorHandleArray;
};

void ProcessLists::UpdateNonHighActors(float afSecondsPassed, bool abSleeping, LevelFlags aeFlags)
{
	LowListIndex::Reset();
	// 20.0f
	LowListIndex Indexer(20.0f, FUN_140d1dae0(DAT_1458d0ac0), abSleeping, afSecondsPassed, LowActorHandleArray.GetSize());
	if (aeFlags & MIDDLE_HIGH)
		UpdateMiddleHighList(false);
	if (aeFlags & MIDDLE_LOW)
		UpdateMiddleLowList(false);
	if (aeFlags & LOW)
		DoUpdateLowList(false);
	_InterlockedDecrement(&DAT_145ac8ec4);
	SetEvent(DAT_145ac9320);
	if (aeFlags & LOW)
		LowMovementMessages();
}
}   // namespace f4m_140f049a0

// @f4 0x140f04a80
namespace f4m_140f04a80 {
uint64_t FUN_140f04b50(uint64_t, uint32_t);
uint64_t FUN_140f11650(uint64_t, uint32_t);

extern volatile long DAT_145ac8ec4;
extern uint64_t DAT_145ac9318;
extern uint64_t DAT_145ac9320;

void FUN_140f04a80(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x214);
    if (value1 == 0) {
        return;
    }
    _InterlockedIncrement(&DAT_145ac8ec4);
    const uint64_t value3 = DAT_145ac9318;
    static_cast<uint32_t>(WaitForSingleObjectEx(reinterpret_cast<void*>(value3), static_cast<DWORD>((static_cast<uint32_t>(arg2) | 0xffffffffu)), static_cast<BOOL>(0)));
    FUN_140f04b50(arg1, 0);
    FUN_140f11650(arg1, 0);
    _InterlockedDecrement(&DAT_145ac8ec4);
    const uint64_t value8 = DAT_145ac9320;
    static_cast<uint32_t>(SetEvent(reinterpret_cast<void*>(value8)));
    return;
}
}   // namespace f4m_140f04a80

// @f4 0x140f04af0
namespace f4m_140f04af0 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" void FUN_140f11650(void* self, uint32_t flags);
extern "C" void* DAT_145ac9318;
extern "C" void* DAT_145ac9320;
extern "C" volatile long DAT_145ac8ec4;

struct Cls_140f04af0 {
    uint8_t unk00[0x214];
    uint8_t flag214;
};

extern "C" void FUN_140f04af0(Cls_140f04af0* self)
{
    if (self->flag214 == 0) {
        return;
    }
    _InterlockedIncrement(&DAT_145ac8ec4);
    WaitForSingleObjectEx(DAT_145ac9318, 0xFFFFFFFFU, 0);
    FUN_140f11650(self, 0);
    _InterlockedDecrement(&DAT_145ac8ec4);
    SetEvent(DAT_145ac9320);
}
}   // namespace f4m_140f04af0
