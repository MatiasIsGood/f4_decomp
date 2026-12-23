// src/f4staging/f4blk_1410c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x1410c6090
namespace f4m_1410c6090 {
// src: symbol map (BSTArrayHeapAllocator::Allocate)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: symbol map (BSTArrayHeapAllocator::Reallocate)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t count)
    {
        if (count == 0) {
            if (data)
                size = 0;
        } else if (count != size && count > capacity) {
            bool allocated;
            if (capacity == 0)
                allocated = FUN_141b10ff0(this, count, sizeof(T));
            else
                allocated = FUN_141b11070(this, count, size, 0, 0, sizeof(T));
            if (!allocated)
                return false;
        }
        size = count;
        return true;
    }

    // BSTArray::RemoveAt, inlined.  src: reasoned name
    void RemoveAt(uint32_t index)
    {
        if (size == 1) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
    T& back() const { return (*this)[size - 1]; }
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class CombatBehaviorThread;

// out of line in the game (symbol map)
template <>
bool BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>::SetSize(uint32_t count);

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019
class CombatBehaviorThread
{
public:
    void Resume();
};

// src: PC_PDB_2019
class CombatBehaviorController
{
public:
    CombatBehaviorThread* GetThread(uint32_t auiThreadID) const;
};

// src: PC_PDB_2019
class CombatBehaviorResource : public NiRefObject
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    CombatBehaviorController* pController;                                              // 10
    BSFixedString ResourceID;                                                           // 18
    CombatBehaviorThread* pOwner;                                                       // 20
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> InterruptedThreadStack;      // 28
    BSTArray<BSTTuple<uint32_t, CombatBehaviorThread*>, BSTArrayHeapAllocator> ThreadArray; // 40
};

// src: PC_PDB_2019 0x1410c6090
void CombatBehaviorResource::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t uiownerThreadID = (uint32_t)-1;
    apLoadGameBuffer->LoadDataEndian(&uiownerThreadID, sizeof(uiownerThreadID), sizeof(uiownerThreadID));
    pOwner = uiownerThreadID != (uint32_t)-1 ? pController->GetThread(uiownerThreadID) : 0;

    uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    InterruptedThreadStack.SetSize(uicount);
    for (uint32_t i = 0; i < uicount; ++i) {
        CombatBehaviorThread*& pThread = InterruptedThreadStack[i];
        uint32_t uithreadID = 0;
        apLoadGameBuffer->LoadDataEndian(&uithreadID, sizeof(uithreadID), sizeof(uithreadID));
        pThread = pController->GetThread(uithreadID);
        if (!pThread) {
            InterruptedThreadStack.RemoveAt(i);
            --uicount;
            --i;
        }
    }

    uint32_t uiarraySize = apLoadGameBuffer->LoadVariableSizedValue();
    ThreadArray.SetSize(uiarraySize);
    for (uint32_t i = 0; i < uiarraySize; ++i) {
        BSTTuple<uint32_t, CombatBehaviorThread*>& entry = ThreadArray[i];
        apLoadGameBuffer->LoadDataEndian(&entry.first, sizeof(entry.first), sizeof(entry.first));
        uint32_t uithreadID = 0;
        apLoadGameBuffer->LoadDataEndian(&uithreadID, sizeof(uithreadID), sizeof(uithreadID));
        entry.second = pController->GetThread(uithreadID);
        if (!entry.second) {
            ThreadArray.RemoveAt(i);
            --uiarraySize;
            --i;
        }
    }

    if (ThreadArray.size && !pOwner)
        ThreadArray.back().second->Resume();
}
}   // namespace f4m_1410c6090

// @f4 0x1410c62f0
namespace f4m_1410c62f0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

Object* FUN_1410c62f0(Object* object)
{
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    return object;
}
}   // namespace f4m_1410c62f0

// @f4 0x1410c6310
namespace f4m_1410c6310 {
// src: PC_PDB_2019 0x1410c6310 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint64_t DAT_146a8c8f0;
bool FUN_1410c00d0(uint8_t*, uint8_t*, uint8_t*);

uint64_t FUN_1410c6310(uint8_t* a0, uint64_t a1, uint32_t a2, uint32_t a3)
{
    *(uint64_t*)(a0) = (uint64_t)0;
    ((uint32_t*)(a0 + 0x8))[0] = a2;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)0;
    *(uint32_t*)(a0 + 0xc) = a3;
    FUN_1410c00d0((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)DAT_146a8c8f0 + 0x158), (uint8_t*)a1, a0);
    return (uint64_t)a0;
}
}   // namespace f4m_1410c6310

// @f4 0x1410c63f0
namespace f4m_1410c63f0 {
class CombatBehaviorThread; // src: PC_PDB_2019 callee signatures

// src: reasoned from the resource's priority-ordered thread requests
struct CombatResourceRequest {
    unsigned int priority;
    CombatBehaviorThread* thread;
};

// src: PC_PDB_2019 callee signatures
class CombatBehaviorResource {
public:
    bool AcquireResource(CombatBehaviorThread* thread, unsigned int priority, bool queue);

    CombatBehaviorThread* GetOwner() const
    {
        if (!requests.Empty()) {
            return requests.Back().thread;
        }
        return nullptr;
    }

private:
    // The prefix contains resource state outside the request list.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    // src: PC_PDB_2019 array methods
    struct BSTTupleUintCombatBehaviorThreadArray : BSTArrayHeapAllocator, BSTArrayBase {
        bool Empty() const { return size == 0; }
        const CombatResourceRequest& Back() const
        {
            return static_cast<const CombatResourceRequest*>(data)[size - 1];
        }
    };
    BSTTupleUintCombatBehaviorThreadArray requests;
};

// src: PC_PDB_2019 callee signatures
class CombatBehaviorThread {
public:
    void SetFailed(bool failed);
    void Ascend();

    // Thread state preceding the flags.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    // src: reasoned name for the flag set while waiting for a resource
    enum { WaitingForResource = 1 };
    unsigned int flags;
};

// src: PC_PDB_2019 layout
template <class T>
class NiPointer {
public:
    T* operator->() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019 layout
template <class T>
class CombatFlagsT {
public:
    bool IsSet(unsigned int bit) const { return ((static_cast<unsigned int>(flags) >> bit) & 1) != 0; }

private:
    T flags;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 layout
class CombatBehaviorAcquireResource {
public:
    void Enter();

private:
    // src: reasoned from the acquisition and owner checks
    enum { QueueRequest, RequireOtherOwner };
    NiPointer<CombatBehaviorResource> spResource;
    unsigned int uiPriority;
    CombatFlagsT<int> Flags;
    CombatBehaviorThread* pChildThread;
};

// src: PC_PDB_2019 0x1410c63f0
void CombatBehaviorAcquireResource::Enter()
{
    CombatBehaviorThread* thread = DAT_146a8c8f0;
    if (spResource->AcquireResource(thread, uiPriority, Flags.IsSet(QueueRequest))) {
        return;
    }
    if (!Flags.IsSet(QueueRequest) &&
        (!Flags.IsSet(RequireOtherOwner) || spResource->GetOwner() == thread)) {
        thread->flags |= CombatBehaviorThread::WaitingForResource;
    } else {
        CombatBehaviorThread* failedThread = DAT_146a8c8f0;
        failedThread->SetFailed(true);
        failedThread->Ascend();
    }
}
}   // namespace f4m_1410c63f0

// @f4 0x1410c64b0
namespace f4m_1410c64b0 {
extern char DAT_1438cc980[];       // cbuffer
extern unsigned DAT_1438cce00;     // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void*, bool);
protected:
    static void UpdateInitState(char*, unsigned*);
};

template <class T> class CombatFlagsT
{
public:
    // Operation names inferred from flag use.
    void Clear(T bits) { Flags &= ~bits; }
    bool Any(T bits) const { return (Flags & bits) != 0; }
    void Set(T bits) { Flags |= bits; }
    T Flags;
};
class CombatBehaviorTreeNode;
class CombatBehaviorController;

class CombatBehaviorStack
{
public:
    // Names inferred from stack operations.
    char* pBuffer;
    unsigned uiCapacity;
    unsigned uiUsed;
};

template <class T, class U> struct BSTTuple { T first; U second; };
template <class T, unsigned N> class BSTSmallArray
{
public:
    unsigned uiCapacity;
    union {
        T* pHeapBuffer;
        char localBuffer[sizeof(T) * N]; // inline element storage
    };
    BSTArrayBase base;
};

class CombatBehaviorThread
{
public:
    ~CombatBehaviorThread();
    void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, false); }
    void Ascend();
    void SetFailed(bool);
    bool CheckParent(const CombatBehaviorThread*) const;

    // ObjectPtr member names inferred from context access.
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned uiStackPosition;
    };
    enum STATUS { kFailed = 1, kStatus2 = 2 }; // names inferred
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

namespace BSStringPool { struct Entry; }
class CombatBehaviorResource : public NiRefObject
{
public:
    void ClearOwner(CombatBehaviorThread*);
    CombatBehaviorController* pController;
    BSFixedString ResourceID;
    CombatBehaviorThread* pOwner;
};

template <class T> class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class CombatBehavior
{
protected:
    CombatBehaviorThread* CreateChildThread(unsigned, bool) const;
};
class CombatBehaviorBranch : public CombatBehavior {};
class CombatBehaviorAcquireResource : public CombatBehaviorBranch
{
public:
    void Update();
    NiPointer<CombatBehaviorResource> spResource;
    unsigned uiPriority;
    CombatFlagsT<int> Flags;
    CombatBehaviorThread* pChildThread;
};

// src: PC_PDB_2019 0x1410c64b0
void CombatBehaviorAcquireResource::Update()
{
    CombatBehaviorThread* current = DAT_146a8c8f0;
    if (pChildThread)
    {
        if (pChildThread->eStatus == CombatBehaviorThread::kStatus2)
        {
            spResource->ClearOwner(pChildThread);
            delete pChildThread;
            pChildThread = 0;
            Flags.Clear(0x80000000);
            if (Flags.Any(5))
            {
                CombatBehaviorThread* thread = DAT_146a8c8f0;
                thread->SetFailed(true);
                thread->Ascend();
                return;
            }
        }
        else
        {
            if (pChildThread->eStatus == CombatBehaviorThread::kFailed)
                current->SetFailed(true);
            DAT_146a8c8f0->Ascend();
            return;
        }
    }
    else
    {
        pChildThread = CreateChildThread(0, true);
        CombatBehaviorResource* resource = spResource.m_pObject;
        CombatBehaviorThread* child = pChildThread;
        if (!resource->pOwner || !child->CheckParent(resource->pOwner))
            resource->pOwner = child;
        Flags.Set(0x80000000);
    }
    current->Flags.Set(1);
}
}   // namespace f4m_1410c64b0

// @f4 0x1410c65f0
namespace f4m_1410c65f0 {
extern __declspec(thread) void* DAT_146a8c8f0;
void FUN_1410c5a90(void* obj, void* context);
void ForwardWithThreadContext_1410c65f0(void** self) { FUN_1410c5a90(*self, DAT_146a8c8f0); }
}   // namespace f4m_1410c65f0

// @f4 0x1410c6620
namespace f4m_1410c6620 {
// Thread-local combat state; its layout is known by offset from the engine's usage.
struct ThreadData
{
    char padding[0x138];
    void* currentTask;          // +0x138
    char padding2[0x10];        // +0x140
    uint32_t flags;             // +0x150
};

// Owner object holding a pointer to the thread data at +0x10.
struct Owner
{
    char padding[0x10];
    ThreadData* threadData;     // +0x10
};

extern __declspec(thread) ThreadData* DAT_146a8c8f0;

void FUN_1410c7e40(ThreadData* data);
void FUN_1410c7be0(ThreadData* data);

void FUN_1410c6620(Owner* owner)
{
    ThreadData* data = owner->threadData;
    if (data != nullptr && data->currentTask != nullptr)
    {
        FUN_1410c7e40(data);
        DAT_146a8c8f0->flags |= 1;
    }
    else
    {
        FUN_1410c7be0(DAT_146a8c8f0);
    }
}
}   // namespace f4m_1410c6620

// @f4 0x1410c66a0
namespace f4m_1410c66a0 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" void FUN_140d09b30(void* self, void* a, uint32_t b);
extern "C" void FUN_140d0a110(void* self, uint32_t count);
extern "C" void FUN_1408ab100(void* self, void* dst);
extern "C" void FUN_1410c8050(void* self, void* src);

struct Src_1410c66a0 {
    void* ptr00;
    uint32_t unk08;
    uint32_t flags0c;
    void* unk10;
};

struct Dst_1410c66a0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_1410c66a0(Src_1410c66a0* self, Dst_1410c66a0* dst)
{
    void* r = FUN_141b41fe0(reinterpret_cast<uint8_t*>(self->ptr00) + 0x18);
    FUN_140d09b30(dst, r, 0);

    uint32_t idx = dst->size + 4;
    uint32_t v = self->unk08;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v;
    dst->size = idx;

    FUN_1408ab100(&self->flags0c, dst);
    if (self->flags0c & 0x80000000U) {
        FUN_1410c8050(dst, self->unk10);
    }
}
}   // namespace f4m_1410c66a0

// @f4 0x1410c6860
namespace f4m_1410c6860 {
uint64_t FUN_1410c00d0(uint64_t, uint64_t, uint64_t);

extern __declspec(thread) uint64_t DAT_146a8c8f0;

uint64_t FUN_1410c6860(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    const uint64_t value411 = DAT_146a8c8f0;
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value411 + 0x158);
    FUN_1410c00d0(value481, arg2, arg1);
    return arg1;
}
}   // namespace f4m_1410c6860

// @f4 0x1410c68b0
namespace f4m_1410c68b0 {
extern __declspec(thread) uint32_t DAT_146a8c8f0;
extern bool FUN_1410c5c40(uint64_t, uint64_t);

void FUN_1410c68b0(uint64_t *argument1)
{
  char value2;
  uint32_t *value1;

  value2 = (char)FUN_1410c5c40((uint64_t)(*argument1), (uint64_t)(*(int64_t *)&DAT_146a8c8f0));
  if (value2 == '\0') {
    value1 = (uint32_t *)(*(int64_t *)&DAT_146a8c8f0 + 0x150);
    *value1 = *value1 | 1;
  }
  return;
}
}   // namespace f4m_1410c68b0

// @f4 0x1410c6900
namespace f4m_1410c6900 {
struct LoadContext;

extern __declspec(thread) LoadContext* DAT_146a8c8f0;

void FUN_1410c7be0(LoadContext* context);

void FUN_1410c6900()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410c6900

// @f4 0x1410c6930
namespace f4m_1410c6930 {
extern __declspec(thread) void* DAT_146a8c8f0;
void FUN_1410c5cd0(void* obj, void* context);
void ForwardWithThreadContext_1410c6930(void** self) { FUN_1410c5cd0(*self, DAT_146a8c8f0); }
}   // namespace f4m_1410c6930

// @f4 0x1410c6960
namespace f4m_1410c6960 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_141b41fe0(unsigned __int64);
void FUN_140d09b30(unsigned __int64, unsigned __int64, unsigned int);

void FUN_1410c6960(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_141b41fe0(apThis->u0 + 0x18);
	FUN_140d09b30(auiArg1, r0, 0);
}
}   // namespace f4m_1410c6960

// @f4 0x1410c6a10
namespace f4m_1410c6a10 {
struct VariableKey;
struct VariableRef;

struct VariableTable {
    void FUN_1410c00d0(const VariableKey& key, VariableRef* ref);
};

struct BehaviorThread {
    VariableTable* GetTable() { return *reinterpret_cast<VariableTable**>(reinterpret_cast<uint8_t*>(this) + 0x158); }
};

extern __declspec(thread) BehaviorThread* DAT_146a8c8f0;

struct VariableRef {
    void* entry;
    uint32_t type;
    uint32_t index;


    VariableRef* FUN_1410c6a10(const VariableKey& key, uint32_t variableType);
};

// Initialises the reference and binds it to the named variable of the running behavior thread.
VariableRef* VariableRef::FUN_1410c6a10(const VariableKey& key, uint32_t variableType)
{
    void** slot = &entry;
    *slot = 0;
    type = variableType;
    index = 0;
    DAT_146a8c8f0->GetTable()->FUN_1410c00d0(key, this);
    return this;
}
}   // namespace f4m_1410c6a10

// @f4 0x1410c6a60
namespace f4m_1410c6a60 {
extern "C" __declspec(thread) void* DAT_146a8c8f0;

extern int FUN_1410c5da0(void*, void*, uint32_t);
extern void FUN_1410c7c40(void*, int);
extern void FUN_1410c7fd0(void*, bool);
extern void FUN_1410c7be0(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1410c6a60 {
public:
    void* f00;          // +0x00
    uint32_t f08;       // +0x08
    int f0c;            // +0x0c

    void FUN_1410c6a60();
};

void Cls1410c6a60::FUN_1410c6a60()
{
    f0c = FUN_1410c5da0(f00, DAT_146a8c8f0, f08);
    if (f0c != 0) {
        FUN_1410c7c40(DAT_146a8c8f0, 0);
    } else {
        void* v = DAT_146a8c8f0;
        FUN_1410c7fd0(v, true);
        FUN_1410c7be0(v);
    }
}
}   // namespace f4m_1410c6a60

// @f4 0x1410c6ae0
namespace f4m_1410c6ae0 {
class CombatBehaviorThread;

class CombatBehaviorResource
{
public:
    unsigned int ChangePriority(const CombatBehaviorThread& thread, unsigned int priority);
};

class CombatBehaviorBranch {};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorChangeResourcePriority : public CombatBehaviorBranch
{
public:
    void Exit();
    CombatBehaviorResource* spResource;
    unsigned int uiPriority;
    unsigned int uiPreviousPriority;
};

// src: PC_PDB_2019 0x1410c6ae0
void CombatBehaviorChangeResourcePriority::Exit()
{
    if (uiPreviousPriority)
        spResource->ChangePriority(*DAT_146a8c8f0, uiPreviousPriority);
}
}   // namespace f4m_1410c6ae0

// @f4 0x1410c6b20
namespace f4m_1410c6b20 {
struct ByteWriter_1410c6b20
{
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

const char* FUN_141b41fe0(void* str);
void FUN_140d09b30(ByteWriter_1410c6b20* writer, const char* str, int flags);
void FUN_140d0a110(ByteWriter_1410c6b20* writer, uint32_t newCapacity);

struct Owner_1410c6b20
{
    char pad00[0x18];
    char name[8];               // 0x18
};

struct Record_1410c6b20
{
    Owner_1410c6b20* owner;     // 0x00
    uint32_t value08;           // 0x08
    uint32_t value0c;           // 0x0c
    
    void FUN_1410c6b20(ByteWriter_1410c6b20* writer);
};

void Record_1410c6b20::FUN_1410c6b20(ByteWriter_1410c6b20* writer)
{
    FUN_140d09b30(writer, FUN_141b41fe0(owner->name), 0);
    uint32_t a = value08;
    uint32_t newSize = writer->size + 4;
    if (newSize > writer->capacity)
        FUN_140d0a110(writer, newSize);
    *(uint32_t*)(writer->data + writer->size) = a;
    writer->size = newSize;
    uint32_t b = value0c;
    newSize += 4;
    if (newSize > writer->capacity)
        FUN_140d0a110(writer, newSize);
    *(uint32_t*)(writer->data + writer->size) = b;
    writer->size = newSize;
}
}   // namespace f4m_1410c6b20

// @f4 0x1410c6bc0
namespace f4m_1410c6bc0 {
struct SaveStream_1410c6bc0;
struct Owner_1410c6bc0 { char pad[0x158]; void* handler; };
struct Thread_1410c6bc0;

struct Key_1410c6bc0 { void* v; };
void FUN_141b41ca0(Key_1410c6bc0* key);
void FUN_141b41e60(Key_1410c6bc0* key);
void FUN_140d06d40(SaveStream_1410c6bc0* stream, Key_1410c6bc0* key);
void FUN_140d06e20(SaveStream_1410c6bc0* stream, void* buffer, uint32_t size, uint32_t elementSize);

struct Handler_1410c6bc0;
void FUN_1410c00d0(Handler_1410c6bc0* h, Key_1410c6bc0* key, void* obj);

struct ThreadCtx_1410c6bc0 { char pad[0x158]; Handler_1410c6bc0* handler; };
extern __declspec(thread) ThreadCtx_1410c6bc0* DAT_146a8c8f0;

struct Saved_1410c6bc0 {
    void FUN_1410c6bc0(SaveStream_1410c6bc0* stream);
    char pad[8];
    float a;
    float b;
};

void Saved_1410c6bc0::FUN_1410c6bc0(SaveStream_1410c6bc0* stream)
{
    Key_1410c6bc0 key;
    FUN_141b41ca0(&key);
    FUN_140d06d40(stream, &key);
    FUN_1410c00d0(DAT_146a8c8f0->handler, &key, this);
    FUN_140d06e20(stream, &a, 4, 4);
    FUN_140d06e20(stream, &b, 4, 4);
    FUN_141b41e60(&key);
}
}   // namespace f4m_1410c6bc0

// @f4 0x1410c6c70
namespace f4m_1410c6c70 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410c6c70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c6c70

// @f4 0x1410c6cf0
namespace f4m_1410c6cf0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410c6cf0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c6cf0

// @f4 0x1410c6d80
namespace f4m_1410c6d80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1410c6d80(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410c6d80

// @f4 0x1410c6da0
namespace f4m_1410c6da0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1410c6da0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410c6da0

// @f4 0x1410c6df0
namespace f4m_1410c6df0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410c6df0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410c6df0

// @f4 0x1410c6e40
namespace f4m_1410c6e40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410c6e40(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410c6e40

// @f4 0x1410c6ea0
namespace f4m_1410c6ea0 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};



unsigned int FUN_1410c6ea0(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	v1->u8 = auiArg2;
	}
	}
	return r0;
}
}   // namespace f4m_1410c6ea0

// @f4 0x1410c6fb0
namespace f4m_1410c6fb0 {
class IProcedureTreeExecState;

class BGSProcedureTreeSimultaneousExecState {
public:
    struct ChildInfo {
        unsigned int iIndex;
        IProcedureTreeExecState* pExecState;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(this->data)[auiIndex];
    }
};

template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& arLeft, const T& arRight) const {
        if (arLeft.iIndex > arRight.iIndex) {
            return 1;
        }
        if (arRight.iIndex <= arLeft.iIndex) {
            return 0;
        }
        return -1;
    }
};

template <class T, class Functor, class Allocator, class Value>
unsigned int FUN_1410c6fb0(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor)
{
    unsigned int uiFound = 0xFFFFFFFFu;
    if (arArray.size == 0) {
        uiFound = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                uiFound = static_cast<unsigned int>(iMid);
            }
        }
        if (uiFound == 0xFFFFFFFFu) {
            uiFound = static_cast<unsigned int>(iLow);
        }
    }
    return uiFound;
}

// src: PC_PDB_2019 0x1410c6fb0
template unsigned int FUN_1410c6fb0<
    BGSProcedureTreeSimultaneousExecState::ChildInfo,
    ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>,
    BSTArrayHeapAllocator,
    BGSProcedureTreeSimultaneousExecState::ChildInfo>(
    const BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>& arArray,
    const BGSProcedureTreeSimultaneousExecState::ChildInfo& arValue,
    const ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>& arFunctor);
}   // namespace f4m_1410c6fb0
