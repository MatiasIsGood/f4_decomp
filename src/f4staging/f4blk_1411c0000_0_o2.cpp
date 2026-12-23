// src/f4staging/f4blk_1411c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "BSTArray.h"

// @f4 0x1411c08d0
namespace f4m_1411c08d0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }

    NiPointer& operator=(T* pNew) {
        T* pOld = m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// Array storage that lives in the owner while it fits (bit 31 of the capacity word set), else on the heap.
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(cLocal) : pHeap; }

    uint32_t uiCapacity;    // +0x00
    union {
        void* pHeap;
        char cLocal[SIZE];
    };                      // +0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->GetBuffer())[auiIndex]; }
};

class CombatBehaviorTreeNode;

// The behavior stack: object storage plus the (node, storage offset) entry of each running node.
class CombatBehaviorStack {
public:
    char* pBuffer;              // +0x00
    uint32_t uiUnknown08;
    uint32_t uiTop;             // +0x0c, end of the used storage
    BSTArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, BSTSmallArrayHeapAllocator<0x100> > Entries;    // +0x10
};

// A node's object on a behavior stack, by entry index.
template <class T>
class CombatBehaviorStackEntryPtr {
public:
    T* Get() const { return reinterpret_cast<T*>(pStack->pBuffer + pStack->Entries[uiIndex].second); }

    CombatBehaviorStack* pStack;    // +0x00
    uint32_t uiIndex;               // +0x08
};

class CombatController {
public:
    // CombatController::ClearStance
    void FUN_14089ed60();
};

class CombatBehaviorController {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    CombatController* pCombatController;    // +0x68
};

class CombatBehaviorContextBase;

class CombatBehaviorThread : public CombatBehaviorStack {
public:
    void* pUnknown120;
    CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> CurrentContext;    // +0x128
    void* pUnknown138;
    void* pUnknown140;
    uint32_t uiResult;          // +0x148, 0 = not failed, 1 = failed (SetFailed)
    uint32_t uiUnknown14C;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatPath : public NiRefObject {
public:
    void Fail();
};

class CombatCoverLocation : public NiRefObject {
};

class CombatSuppressiveFireBehavior;

// The AI clock the timers measure against (bss, runtime-updated).
extern float DAT_145ac7a08;

class AITimer {
public:
    float fStartTime;
    float fDuration;
};

class AITimeStamp {
public:
    AITimeStamp(float afTime) : fTime(afTime) {}

    static AITimeStamp Now() { return AITimeStamp(DAT_145ac7a08); }

    float fTime;
};

class CombatBehaviorContextCover {
public:
    NiPointer<CombatCoverLocation> spCoverLocation;                       // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;   // +0x08
    AITimer UpdateTimer;                                                  // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                   // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                              // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                           // +0x20
    bool bAttackLocationThreatened;                                       // +0x21
    bool bAttackLocationInvalid;                                          // +0x22
};

template <class T>
class CombatBehaviorContextAction {
public:
    static T* GetContext() { return reinterpret_cast<T*>(DAT_146a8c8f0->CurrentContext.Get()); }
};

class CombatBehaviorChangeCoverPosition : public CombatBehaviorContextAction<CombatBehaviorContextCover> {
public:
    void Exit();

    NiPointer<CombatPath> spPath;                      // +0x00
    NiPointer<CombatCoverLocation> spCoverLocation;    // +0x08
    unsigned int uiConnectedCoverDirection;            // +0x10
    AITimer CheckCoverLocationTimer;                   // +0x14
};

// src: PC_PDB_2019 0x1411c08d0
void CombatBehaviorChangeCoverPosition::Exit()
{
    if (DAT_146a8c8f0->uiResult == 0) {
        CombatCoverLocation* pCoverLocation = spCoverLocation;
        CombatBehaviorContextCover* pContext = GetContext();
        pContext->spCoverLocation = pCoverLocation;
        pContext->fAttackedFromCoverTimeStamp = AITimeStamp(-FLT_MAX);
        pContext->fEnteredCoverTimeStamp = AITimeStamp::Now();
        pContext->ucAttackFromCoverFailedCount = 0;
    } else if (spPath) {
        spPath->Fail();
        if (!GetContext()->spCoverLocation) {
            DAT_146a8c8f0->pController->pCombatController->FUN_14089ed60();
        }
    }
}
}   // namespace f4m_1411c08d0

// @f4 0x1411c09f0
namespace f4m_1411c09f0 {
// Byte buffer: the used byte count and the capacity are both counted in bytes.
// Fields not touched by this routine are left as an opaque header.
struct ByteBuffer {
    uint64_t header;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

// Source record: two 64-bit values, a 32-bit tag, and a sub-object at offset 0x14.
struct Record {
    uint64_t first;
    uint64_t second;
    uint32_t tag;
    uint32_t subObject[2];
};

void FUN_14108bbf0(ByteBuffer* out, uint64_t value);
void FUN_140e8f060(void* subObject, ByteBuffer* out);
void FUN_140d0a110(ByteBuffer* out, uint32_t requiredSize);

void FUN_1411c09f0(Record* record, ByteBuffer* out)
{
    FUN_14108bbf0(out, record->first);
    FUN_14108bbf0(out, record->second);
    FUN_140e8f060(record->subObject, out);

    uint32_t value = record->tag;
    uint32_t newSize = out->size + 4;
    if (newSize > out->capacity) {
        FUN_140d0a110(out, newSize);
    }
    *(uint32_t*)((uint8_t*)out->data + out->size) = value;
    out->size = newSize;
}
}   // namespace f4m_1411c09f0

// @f4 0x1411c0a70
namespace f4m_1411c0a70 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObj_1411c0a70 {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

extern RefObj_1411c0a70* FUN_14108b190(void* src) throw();
extern void FUN_140e8f110(void* dst, void* src) throw();
extern void FUN_140d06e20(void* src, void* dst, int a, int b) throw();

struct Holder_1411c0a70 {
    RefObj_1411c0a70* a;
    RefObj_1411c0a70* b;
    uint32_t f10;
    char f14[4];
    void FUN_1411c0a70(void* src);
};

void Holder_1411c0a70::FUN_1411c0a70(void* src)
{
    RefObj_1411c0a70* n = FUN_14108b190(src);
    RefObj_1411c0a70* old = a;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        a = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    n = FUN_14108b190(src);
    old = b;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        b = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    FUN_140e8f110(f14, src);
    FUN_140d06e20(src, &f10, 4, 4);
}
}   // namespace f4m_1411c0a70
