// src/f4staging/f4blk_141180000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14118c6a0
namespace f4m_14118c6a0 {
// One entry of the thread's context stack (names are guesses).
struct CombatBehaviorContextEntry
{
    void* pNode;          // +00 meaning unknown
    uint32_t uiOffset;    // +08 offset of the context in the stack buffer
};

// The thread's context stack: one buffer that holds the contexts, and the entries that locate them.
// Names are guesses; the entry array keeps a small local buffer (flag in the top bit of its capacity).
class CombatBehaviorContextStack
{
public:
    char* pBuffer;                       // +00
    uint64_t uiUnknown08;                // meaning unknown
    uint32_t uiEntryCapacity;            // +10 top bit set: entries are in the local buffer
    uint32_t uiUnknown14;                // meaning unknown
    union
    {
        CombatBehaviorContextEntry* pHeapEntries;      // +18
        CombatBehaviorContextEntry kLocalEntries[1];   // +18
    };

    const CombatBehaviorContextEntry* GetEntries() const
    {
        return (uiEntryCapacity & 0x80000000) ? kLocalEntries : pHeapEntries;
    }

    template <class T>
    T* GetAt(uint32_t auiIndex) const
    {
        return (T*)(pBuffer + GetEntries()[auiIndex].uiOffset);
    }
};

// The current context: the stack that holds it and its entry index (names are guesses).
struct CombatBehaviorContextRef
{
    CombatBehaviorContextStack* pStack;  // +00
    uint32_t uiIndex;                    // +08

    template <class T>
    T* Get() const
    {
        return pStack->GetAt<T>(uiIndex);
    }
};

class CombatBehaviorThread
{
public:
    uint64_t uiUnknown0;  // meaning unknown
    uint64_t uiUnknown8;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
    uint64_t uiUnknown110;  // meaning unknown
    uint64_t uiUnknown118;  // meaning unknown
    uint64_t uiUnknown120;  // meaning unknown
    CombatBehaviorContextRef kContext;              // +128

    void Ascend();
    void SetFailed(bool abValue);

    template <class T>
    T* GetCurrentContext() const
    {
        CombatBehaviorContextRef kRef = kContext;
        return kRef.Get<T>();
    }
};

// The behavior thread that is updating on this thread (name is a guess).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// Current AI time in seconds (name is a guess).
extern float DAT_145ac7a08;

// Offset of the path timer inside the ranged movement context (name is a guess).
extern uint32_t DAT_145ad9e60;

// A countdown measured on the AI clock (member names are guesses).
class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04

    void Start(float afDuration)
    {
        fStartTime = DAT_145ac7a08;
        fDuration = afDuration;
    }

    void Stop()
    {
        fStartTime = -FLT_MAX;
        fDuration = -FLT_MAX;
    }

    bool IsStarted() const
    {
        return fDuration > -FLT_MAX;
    }

    bool IsExpired() const
    {
        return DAT_145ac7a08 - fStartTime >= fDuration;
    }
};

class CombatBehaviorContextRangedMovement
{
};

class CombatBehaviorAction
{
};

template <class Context, class Action>
class CombatBehaviorContextChild
{
public:
    Context* GetContext() const
    {
        return DAT_146a8c8f0->GetCurrentContext<Context>();
    }
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

class CombatPath;
struct NiPoint3 { float fX; float fY; float fZ; };
template <class T> class NiPointer { public: T* m_pObject; };

class CombatBehaviorMaintainOptimalRange : public CombatBehaviorContextAction<CombatBehaviorContextRangedMovement>
{
public:
    NiPointer<CombatPath> spPath;  // +00
    AITimer CheckPathTimer;        // +08
    NiPoint3 TargetLocation;       // +10

    void Enter();

protected:
    bool CreatePath();
};

// src: PC_PDB_2019 0x14118c6a0
void CombatBehaviorMaintainOptimalRange::Enter()
{
    const AITimer* pTimer = (const AITimer*)((char*)GetContext() + DAT_145ad9e60);
    if (pTimer->IsExpired() && CreatePath())
        return;

    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace f4m_14118c6a0

// @f4 0x14118cc40
namespace f4m_14118cc40 {
uint64_t FUN_140e8f060(uint64_t);
uint64_t FUN_14108bbf0(uint64_t, uint64_t);
uint64_t FUN_140d0a110(uint64_t, uint32_t);

uint64_t FUN_14118cc40(uint64_t arg1, uint64_t arg2)
{
    FUN_140e8f060((arg1 + 8));
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_14108bbf0(arg2, value411);
    const float value521 = *reinterpret_cast<const float*>(arg1 + 0x10);
    const float value571 = *reinterpret_cast<const float*>(arg1 + 0x14);
    const float value621 = *reinterpret_cast<const float*>(arg1 + 0x18);
    const uint32_t value681 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint32_t value741 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((value681 + 12) <= value741)) {
        FUN_140d0a110(arg2, (value681 + 12));
    }
    const uint32_t value891 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint64_t value921 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<float*>((static_cast<uint64_t>(value891) + value921)) = value521;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value891) + value921) + 0x4) = value571;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value891) + value921) + 0x8) = value621;
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value681 + 12);
    return (static_cast<uint64_t>(value891) + value921);
}
}   // namespace f4m_14118cc40

// @f4 0x14118cce0
namespace f4m_14118cce0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};


struct Member08
{
	void* m_data;  // 00
};

NiRefObject* FUN_14108b190(void* a_source);
void FUN_140e8f110(Member08* a_member, void* a_source);
void FUN_140d06e20(void* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);

// A reference-counted pointer at +0, a member at +8 and a point at +0x10, all set from one source by FUN_14118cce0.
struct PointerMemberPoint_14118cce0
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08
	NiPoint3               m_point;    // 10

	void FUN_14118cce0(void* a_source);
};

void PointerMemberPoint_14118cce0::FUN_14118cce0(void* a_source)
{
	FUN_140e8f110(&m_member, a_source);
	m_pointer = FUN_14108b190(a_source);
	FUN_140d06e20(a_source, &m_point, 12, 4);
}
}   // namespace f4m_14118cce0
