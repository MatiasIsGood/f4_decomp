// src/f4staging/f4blk_1426e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1426e90f0
namespace f4m_1426e90f0 {
struct Object_1426e90f0 {
    char pad00[8];
    bool flag;  // 08
};
void FUN_141b41d70(Object_1426e90f0* object);

// Initializes through FUN_141b41d70 and clears the flag at +8.
Object_1426e90f0* FUN_1426e90f0(Object_1426e90f0* object)
{
    FUN_141b41d70(object);
    object->flag = false;
    return object;
}
}   // namespace f4m_1426e90f0

// @f4 0x1426e91c0
namespace f4m_1426e91c0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_1426e91c0(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_1426e91c0

// @f4 0x1426e92f0
namespace f4m_1426e92f0 {
struct ValueHandle_1426e77e0;

// One chained hash-map slot.  src: reasoned name
struct MapEntry_1426e92f0
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry_1426e92f0* next;       // 0x18
};

// src: reasoned name
struct HashMap_1426e92f0
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_1426e92f0* buckets;    // 0x20
};

void FUN_140cf8360(ValueHandle_1426e77e0* value);
void FUN_141b14580(void* allocator, void* memory);
void FUN_141b41e60(MapEntry_1426e92f0* entry);
void FUN_1426eaa40(MapEntry_1426e92f0* entry, uint64_t* value);

void FUN_1426e92f0(HashMap_1426e92f0* map)
{
    MapEntry_1426e92f0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_1426eaa40(entry, &entry->value);
                    entry->next = 0;
                    FUN_140cf8360((ValueHandle_1426e77e0*)&entry->value);
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_1426e92f0

// @f4 0x1426e93b0
namespace f4m_1426e93b0 {
extern "C" void FUN_1426ff320(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1426e93b0 {
    uint8_t unk00[8];
    void* unk08;
};

struct RefCounted_1426e93b0 {
    volatile long refCount;
};

extern "C" void FUN_1426e93b0(Cls_1426e93b0* self)
{
    void* rbx = self->unk08;
    if (rbx != nullptr) {
        RefCounted_1426e93b0* rc = static_cast<RefCounted_1426e93b0*>(rbx);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            FUN_1426ff320(rbx);
            FUN_141b41e60(static_cast<uint8_t*>(rbx) + 8);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
        }
    }
    FUN_141b41e60(self);
}
}   // namespace f4m_1426e93b0

// @f4 0x1426e9420
namespace f4m_1426e9420 {
struct FixedString1426e9420 {
    const char* data;
};
// BSFixedString destructor.
void FUN_141b41e60(FixedString1426e9420* string);
// Destructor of the member at +8.
void FUN_140cf8360(void* member);

// A named entry: the name, then its data.
struct NamedEntry1426e9420 {
    FixedString1426e9420 name;  // 00
    char data[8];               // 08

    void FUN_1426e9420();
};

// Destructor: destroy the data, then the name.
void NamedEntry1426e9420::FUN_1426e9420()
{
    FUN_140cf8360(data);
    FUN_141b41e60(&name);
}
}   // namespace f4m_1426e9420

// @f4 0x1426e9450
namespace f4m_1426e9450 {
extern "C" {
    void FUN_140cf8360(void* param);
    void FUN_141b41e60(void* self);
}

struct BSFixedStringTarget {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint64_t unk_field_10;
    uint64_t unk_field_18;
};

void FUN_1426e9450(BSFixedStringTarget* self) {
    self->unk_field_18 = 0;

    void* arg_rcx = static_cast<void*>(reinterpret_cast<uint8_t*>(self) + 0x8);
    FUN_140cf8360(arg_rcx);

    FUN_141b41e60(self);
}
}   // namespace f4m_1426e9450

// @f4 0x1426e9520
namespace f4m_1426e9520 {
void FUN_1412dcc10(uint64_t, uint64_t);
void FUN_141324470(uint64_t, uint64_t);

int * FUN_1426e9520(int *arg1,int *arg2)
{
  int *value1;
  
  if (*arg2 == 1) {
    if (*arg1 == 1) {
      FUN_1412dcc10((uint64_t)(arg1 + 2), (uint64_t)(arg2 + 2));
      *arg1 = *arg2;
      return arg1;
    }
    if (arg1 + 2 != (int *)0x0) {
      *(uint64_t *)(arg1 + 2) = *(uint64_t *)(arg2 + 2);
      value1 = *(int **)(arg2 + 2);
      if (value1 != (int *)0x0) {
        _InterlockedIncrement((long *)(value1));
      }
    }
  }
  else {
    if (*arg1 == 1) {
      FUN_141324470((uint64_t)(arg1 + 2), (uint64_t)(0));
    }
    *(uint64_t *)(arg1 + 2) = *(uint64_t *)(arg2 + 2);
  }
  *arg1 = *arg2;
  return arg1;
}
}   // namespace f4m_1426e9520

// @f4 0x1426e95b0
namespace f4m_1426e95b0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

struct SharedData;
struct SharedMember;

void FUN_1426ff320(SharedData* data) throw();
void FUN_141b41e60(SharedMember* member) throw();

// Member at 0x08 of the shared data, torn down by its destructor.
struct SharedMember
{
    uint8_t memberData[0x10];

    ~SharedMember() { FUN_141b41e60(this); }
};

// Shared data with its reference count first.
struct SharedData
{
    long refCount;
    uint32_t pad04;
    SharedMember member;  // 0x08

    ~SharedData() { FUN_1426ff320(this); }

    static void operator delete(void* memory) { GameHeapFree(memory); }
};

// Counted pointer to shared data; the last release destroys and frees it.
struct SharedDataPointer
{
    SharedData* data;

    SharedDataPointer& FUN_1426e95b0(SharedData* newData);
};

// Assignment: takes a reference on the new data, then releases the old data.
SharedDataPointer& SharedDataPointer::FUN_1426e95b0(SharedData* newData)
{
    SharedData* oldData = data;
    if (newData != oldData)
    {
        if (newData)
            _InterlockedIncrement(&newData->refCount);
        data = newData;
        if (oldData && _InterlockedDecrement(&oldData->refCount) == 0)
            delete oldData;
    }
    return *this;
}
}   // namespace f4m_1426e95b0

// @f4 0x1426e9760
namespace f4m_1426e9760 {
void FUN_1426e9520(void*, void*);

bool FUN_1426e9760(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1426e9520(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_1426e9760

// @f4 0x1426e9790
namespace f4m_1426e9790 {
struct V { int type; long* ptr; };
void FUN_1426ea030(V* v);
void FUN_141324470(long** p, void* x);
int FUN_1426e9790(void* a, void* b, V* src) { V v; v.type = src->type; if (v.type == 1) { v.ptr = src->ptr; if (v.ptr) _InterlockedIncrement(v.ptr); } else v.ptr = src->ptr; FUN_1426ea030(&v); if (v.type == 1) FUN_141324470(&v.ptr, 0); return 1; }
}   // namespace f4m_1426e9790

// @f4 0x1426e97e0
namespace f4m_1426e97e0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*);
};

extern __declspec(thread) int DAT_146a8c9c0;

int FUN_1426e97e0(Object* apArg1, void* apArg2)
{
    if (apArg2 != apArg1->m8)
    {
        int value = DAT_146a8c9c0;
        DAT_146a8c9c0 = 0x16;
        apArg1->m0->vf5(apArg2);
        DAT_146a8c9c0 = value;
    }
    return 1;
}
}   // namespace f4m_1426e97e0

// @f4 0x1426e9840
namespace f4m_1426e9840 {
// Callback: runs FUN_1426e39a0 on the captured object; returns 1 (continue).

struct CallbackTarget
{
	void FUN_1426e39a0();
};

struct CallbackContext
{
	uint32_t FUN_1426e9840();

	CallbackTarget* target;  // 00
};

uint32_t CallbackContext::FUN_1426e9840()
{
	target->FUN_1426e39a0();
	return 1;
}
}   // namespace f4m_1426e9840

// @f4 0x1426e98e0
namespace f4m_1426e98e0 {
// Inside the thread's memory context 0x16: finds the slot for the owner's object (FUN_1426eb1e0) and, if there is
// one, stores the value in it; returns 1. The previous context is restored afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope1426e98e0
{
    MemoryContextScope1426e98e0(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope1426e98e0() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Object1426e98e0;
void** FUN_1426eb1e0(Object1426e98e0* object) throw();

struct Owner1426e98e0
{
    int SetValue(void* value);

    Object1426e98e0* object;   // 00
};

int Owner1426e98e0::SetValue(void* value)
{
    MemoryContextScope1426e98e0 scope(0x16);
    if (void** slot = FUN_1426eb1e0(object))
        *slot = value;
    return 1;
}
}   // namespace f4m_1426e98e0

// @f4 0x1426e9940
namespace f4m_1426e9940 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSTSmartPointerIntrusiveRefCount {};

namespace BSScript {

class BoundScript
{
public:
    char pad00[0x10];
    uint32_t uiFlags;               // 0x10
};

template <class T, class Policy>
class BSTSmartPointerT
{
public:
    T* pPtr;
};

}

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSScript {

class IFindBoundObjectFunctor
{
public:
    virtual ~IFindBoundObjectFunctor();
    virtual bool Visit(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& akObj) const;
};

namespace ObjBindPolicyInternal {

class FindBoundObjectOnChildFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& akObj);

    const IFindBoundObjectFunctor& kFunctor;    // 0x00
    bool bFound;                                // 0x08
};

// src: PC_PDB_2019 0x1426e9940
BSContainer::ForEachResult FindBoundObjectOnChildFunctor::operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& akObj)
{
    bFound = bFound || (akObj.pPtr && (akObj.pPtr->uiFlags & 7) != 3 && kFunctor.Visit(akObj));
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
}

}
}
}   // namespace f4m_1426e9940

// @f4 0x1426e99a0
namespace f4m_1426e99a0 {
namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (BSFixedString: one pooled string entry)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    const void* pData;
};

// src: PC_PDB_2019 (BSTSmartPointer: one intrusive pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTSmallSharedArray<T>: one element in place, else a shared buffer)
template <class T>
class BSTSmallSharedArray
{
public:
    unsigned int GetSize() const { return uiSize; }
    const T* GetData() const { return uiSize > 1 ? (const T*)pBuffer : (const T*)&pBuffer; }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        const T* pData = GetData();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (unsigned int i = 0; i < uiSize && eResult == BSContainer::kContinue; ++i)
            eResult = arFunctor(pData[i]);
        return eResult;
    }

    unsigned int uiSize;    // 00
    void* pBuffer;          // 08 (or the single element, in place)
};

namespace BSScript {

// src: PC_PDB_2019 (BSScript::BoundScript: the script name at +8, the state in the low bits at +0x10)
class BoundScript
{
public:
    enum State { kDeleted = 3 };

    bool IsDeleted() const { return (uiFlags & 7) == kDeleted; }

    void* pVTable;              // 00
    BSFixedString sName;        // 08
    unsigned int uiFlags;       // 10
};

// src: PC_PDB_2019 (BSScript::IFindBoundObjectFunctor)
class IFindBoundObjectFunctor
{
public:
    virtual ~IFindBoundObjectFunctor();
    virtual bool operator()(const BSTSmartPointer<BoundScript>& akObj) const = 0;
};

namespace ObjBindPolicyInternal {

// src: reasoned (local search functor: any deleted child script stops the search)
struct FindDeletedChildFunctor
{
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript>& akChild)
    {
        bFound = bFound || (akChild && akChild->IsDeleted());
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    BSFixedString sName;
    bool bFound;
};

// src: PC_PDB_2019
class FindBoundObjectOnParentFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript>& akObj);

    const BSTSmallSharedArray<BSTSmartPointer<BoundScript> >& rChildScripts;  // 00
    const IFindBoundObjectFunctor& kFunctor;                                // 08
    bool bFound;                                                            // 10
};

// src: PC_PDB_2019 0x1426e99a0
BSContainer::ForEachResult FindBoundObjectOnParentFunctor::operator()(const BSTSmartPointer<BoundScript>& akObj)
{
    if (!bFound && akObj && !akObj->IsDeleted() && kFunctor(akObj))
    {
        FindDeletedChildFunctor kChildFunctor = { akObj->sName, false };
        rChildScripts.ForEach(kChildFunctor);
        bFound = !kChildFunctor.bFound;
    }
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
}

}
}
}   // namespace f4m_1426e99a0

// @f4 0x1426e9ad0
namespace f4m_1426e9ad0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426e93b0(void*, int);

void* FUN_1426e9ad0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_1426e93b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1426e9ad0

// @f4 0x1426e9b30
namespace f4m_1426e9b30 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_140cf8360(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void* FUN_1426e9b30(Object* apArg1, int apArg2)
{
    apArg1->m18 = 0;
    FUN_140cf8360(&apArg1->m8, apArg2);
    FUN_141b41e60(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1426e9b30

// @f4 0x1426e9ba0
namespace f4m_1426e9ba0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

namespace BSScript
{
    class IFindBoundObjectFunctor
    {
    public:
        virtual ~IFindBoundObjectFunctor() {}

        IFindBoundObjectFunctor* FUN_1426e9ba0(uint8_t deleteFlags);
    };

    IFindBoundObjectFunctor* IFindBoundObjectFunctor::FUN_1426e9ba0(uint8_t deleteFlags)
    {
        this->IFindBoundObjectFunctor::~IFindBoundObjectFunctor();
        if (deleteFlags & 1)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, this, 0);
        }
        return this;
    }
}
}   // namespace f4m_1426e9ba0

// @f4 0x1426e9bf0
namespace f4m_1426e9bf0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430797e8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1426e9bf0(void** self, uint32_t flags) {
    *self = DAT_1430797e8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1426e9bf0

// @f4 0x1426e9c40
namespace f4m_1426e9c40 {
// The same machine code as BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Add(BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>&) (0x1427a82e0); the declarations below are named after that copy's types.

// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace BSScript {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class PropertyGroupInfo : public BSIntrusiveRefCounted {
};
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount> BSScript_PropertyGroupInfoPtr;
class ScrapHeap;

// BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSScript_PropertyGroupInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t FUN_1426e9c40(const BSScript_PropertyGroupInfoPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSScript_PropertyGroupInfoPtrArrayScrap::FUN_1426e9c40(const BSScript_PropertyGroupInfoPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_PropertyGroupInfoPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSScript_PropertyGroupInfoPtr*>(data)[index]) BSScript_PropertyGroupInfoPtr(item);
    }
    return index;
}
}   // namespace f4m_1426e9c40

// @f4 0x1426e9cb0
namespace f4m_1426e9cb0 {
struct Object;
struct Arg1;
struct Elem2_8;
struct Type3_0;
struct Type4_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	Type3_0* p0;
	Type4_8* p8;
};

struct Elem2_8
{
	Type3_0* p0;
	Type4_8* p8;
};

struct Type3_0
{
	volatile long u0;
};

struct Type4_8
{
	volatile long u0;
};



unsigned int FUN_1426e9cb0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_8* v2 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u0);
	}
	v2->p8 = apArg1->p8;
	Type4_8* v4 = (Type4_8*)apArg1->p8;
	if (v4)
	{
	_InterlockedIncrement(&v4->u0);
	}
	}
	}
	return v1;
}
}   // namespace f4m_1426e9cb0

// @f4 0x1426e9d40
namespace f4m_1426e9d40 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_1426eb1e0(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_1426e9d40(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_1426eb1e0(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1426e9d40

// @f4 0x1426e9d70
namespace f4m_1426e9d70 {
// The allocator a scratch array takes its blocks from: block, count and capacity, then two more words.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator
{
public:
    void* data;         // 0x00
    uint32_t count;     // 0x08
    uint32_t unk0C;     // 0x0C
    uint32_t capacity;  // 0x10
    uint32_t unk14;     // 0x14
};

// An array of 8-byte items grown on demand; the element count lives in its base.
class ItemArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;  // 0x18
};

// Adds one uninitialised element and returns its index.
uint32_t FUN_1426e9d70(ItemArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1426e9d70

// @f4 0x1426e9db0
namespace f4m_1426e9db0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1426e9db0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1426e9db0

// @f4 0x1426e9ee0
namespace f4m_1426e9ee0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_1426e9ee0(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_1426e9ee0
