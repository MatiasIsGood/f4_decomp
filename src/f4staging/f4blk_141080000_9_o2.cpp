// src/f4staging/f4blk_141080000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include <new>
#include <type_traits>

// @f4 0x141089050
namespace f4m_141089050 {
struct NiPointerActor;  // NiPointer<Actor>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024>>
struct NiPointerActorArraySmall1024 : BSTSmallArrayHeapAllocator<1024>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerActorArraySmall1024::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<Actor>) */);
}
}   // namespace f4m_141089050

// @f4 0x141089090
namespace f4m_141089090 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141089090(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141089090

// @f4 0x1410891b0
namespace f4m_1410891b0 {
// src: PC_PDB_2019 0x1410891b0
// void BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024> >::Clear(bool abFreeMemory)
// (Game/AI/Combat/CombatManager.cpp): releases the actors and, when asked, frees the storage.

class Actor : public TESObjectREFR
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

template void BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024> >::Clear(bool abFreeMemory);
}   // namespace f4m_1410891b0

// @f4 0x141089280
namespace f4m_141089280 {
void NiFree(void* p);
void* FUN_141b3d6c0(size_t bytes);      // NiAlloc

// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray() {}

    void FUN_141089280()
    {
        if (usedSize == size)
            return;

        if (usedSize != 0)
        {
            for (uint16_t i = 0, newIndex = 0; i < size; ++i)
            {
                if (base[i] != T(0))
                {
                    if (base[newIndex] != base[i])
                        base[newIndex] = base[i];
                    ++newIndex;
                }
            }
        }
        SetSize(usedSize);
    }

    void SetSize(uint16_t newSize)
    {
        T* saved = base;
        size = newSize;
        maxSize = newSize;
        if (newSize != 0)
        {
            base = (T*)FUN_141b3d6c0(newSize * sizeof(T));
            for (uint16_t i = 0; i < size; ++i)
                base[i] = saved[i];
        }
        else
        {
            base = 0;
        }
        NiFree(saved);
    }

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

class Item_141089280;

typedef NiTArray<Item_141089280*> NiTArray_141089280;
template class NiTArray<Item_141089280*>;
}   // namespace f4m_141089280

// @f4 0x141089390
namespace f4m_141089390 {
// src: PC_PDB_2019 0x141b10910
class BSReadWriteLock {
public:
    BSReadWriteLock() throw();

private:
    uint32_t owningThread; // src: reasoned from the lock's thread ownership
    volatile uint32_t lockCount;    // src: reasoned from the lock's count
};

// src: PC_PDB_2019 0x141089390
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
    static T* Create();
};

// src: PC_PDB_2019 0x141089390
template <class T, template <class> class Operation>
struct BSTSingletonSDM : Operation<T> {
    bool initialized; // src: reasoned from the singleton base layout
};

class CombatDialogueManager
    : public BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer> {
public:
    CombatDialogueManager() : Lock(BSReadWriteLock()) {}

    BSReadWriteLock Lock; // src: PC_PDB_2019 0x141089390
};

static_assert(offsetof(CombatDialogueManager, Lock) == 4, "Lock layout");

extern std::aligned_storage<sizeof(CombatDialogueManager), __alignof(CombatDialogueManager)>::type
    DAT_145ad83a0; // src: PC_PDB_2019 0x141089390, cBuffer
extern CombatDialogueManager* DAT_145a5c978; // src: PC_PDB_2019 0x141089390, pinstanceS

// src: PC_PDB_2019 0x141089390
template <>
CombatDialogueManager* BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>::Create() {
    CombatDialogueManager* instance = reinterpret_cast<CombatDialogueManager*>(&DAT_145ad83a0);
    DAT_145a5c978 = instance;
    new (instance) CombatDialogueManager;
    return instance;
}
}   // namespace f4m_141089390

// @f4 0x141089410
namespace f4m_141089410 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141089410(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141089410

// @f4 0x141089490
namespace f4m_141089490 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned __int64 DAT_145ad8330;
unsigned __int64 FUN_14106b680(void*);

void FUN_141089490(Object* apThis)
{
	unsigned __int64 r0 = FUN_14106b680(&apThis->k10);
	unsigned __int64 v0 = r0;
	DAT_145ad8330 = 0;
}
}   // namespace f4m_141089490

// @f4 0x141089500
namespace f4m_141089500 {
struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

class ElementBase
{
public:
    virtual ~ElementBase();
    uint8_t unknown008[0x18];
};

class RefCounter
{
public:
    virtual ~RefCounter();
    virtual void unknown008();

    void release()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            unknown008();
    }

    long refCount;
};

class Element : public ElementBase, public RefCounter
{
};

void FUN_141089500(ElementArray* object, uint32_t index, uint32_t count)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        Element* element = (Element*)*current;
        if (element)
            element->release();
        ++current;
    }
}
}   // namespace f4m_141089500

// @f4 0x141089630
namespace f4m_141089630 {
// One entry of the hash map: key, value, chain link.
struct Entry141089630 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry141089630* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable141089630 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry141089630* sentinel;   // 10 (end of chain)

    Entry141089630* FUN_141089630(Entry141089630* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry141089630* ScatterTable141089630::FUN_141089630(Entry141089630* entries, uint32_t hash, const uint32_t& key)
{
    Entry141089630* result = NULL;
    if (entries != NULL)
    {
        Entry141089630* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_141089630

// @f4 0x1410896b0
namespace f4m_1410896b0 {
void FUN_141b107a0(uint32_t& crc, uint32_t key, uint32_t seed);

struct ScatterEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0c;
    ScatterEntry* sentinel;
    void* unk18;
    ScatterEntry* entries;

    bool FUN_1410896b0(const uint32_t& key, void*& out);
};

// Looks the key up by its hash and copies the stored value out when found.
bool ScatterTable::FUN_1410896b0(const uint32_t& key, void*& out)
{
    uint32_t crc;
    FUN_141b107a0(crc, key, 0);
    ScatterEntry* found = 0;
    if (entries) {
        ScatterEntry* entry = &entries[crc & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool ok = found != 0;
    if (ok)
        out = found->value;
    return ok;
}
}   // namespace f4m_1410896b0

// @f4 0x141089760
namespace f4m_141089760 {
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, __int64>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215Int64Entry {
    uint32_t key;
    uint64_t value;
    BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>> and values __int64: the counts of a hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215Int64EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* GetNewEntry(BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* BSPointerHandleActorBSUntypedPointerHandle215Int64EntryKernel::GetNewEntry(BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* entries)
{
    BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141089760

// @f4 0x141089830
namespace f4m_141089830 {
extern unsigned char DAT_145ad8440[];
extern void* DAT_145ad73f0;
void* FUN_141004e60(void*);

void FUN_141089830()
{
    if (DAT_145ad73f0 == 0)
    {
        DAT_145ad73f0 = FUN_141004e60(DAT_145ad8440);
    }
}
}   // namespace f4m_141089830

// @f4 0x141089860
namespace f4m_141089860 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// The singleton guard.  src: reasoned name
extern "C" void* DAT_145a5c978;

// The object the guard points at.  src: reasoned name
extern "C" char DAT_145ad83a0[];

// The object's pointer field.  src: reasoned name
extern "C" char DAT_145ad83a4[];

// The field's default constructor.  src: traced callee
extern "C" void* FUN_141b10910(void* p);

// Builds the object on first use and returns its field.  src: reasoned name
#pragma warning(push)
#pragma warning(disable: 4715)
// BSTSingletonSDM<CombatDialogueManager,BSTSingletonSDMOpStaticBuffer>::InitSDM in the 2019 PC symbols; placeholder name kept (template: BSTSingletonSDM<CombatDialogueManager,BSTSingletonSDMOpStaticBuffer>::InitSDM)
void* FUN_141089860()
{
    if (!DAT_145a5c978)
    {
        DAT_145a5c978 = DAT_145ad83a0;
        void* p = *(void**)FUN_141b10910(DAT_145ad83a4);
        DAT_145a5c978 = DAT_145ad83a0;
        return p;
    }
}
#pragma warning(pop)
}   // namespace f4m_141089860

// @f4 0x1410898b0
namespace f4m_1410898b0 {
extern unsigned char DAT_145ad8500[];
extern void* DAT_145ad8330;
void* FUN_141054240(void*);

void FUN_1410898b0()
{
    if (DAT_145ad8330 == 0)
    {
        DAT_145ad8330 = FUN_141054240(DAT_145ad8500);
    }
}
}   // namespace f4m_1410898b0

// @f4 0x1410898e0
namespace f4m_1410898e0 {
extern unsigned char DAT_145ad8400[];
extern void* DAT_145a5c770;
void* FUN_1411de880(void*);

void FUN_1410898e0()
{
    if (DAT_145a5c770 == 0)
    {
        DAT_145a5c770 = FUN_1411de880(DAT_145ad8400);
    }
}
}   // namespace f4m_1410898e0

// @f4 0x141089910
namespace f4m_141089910 {
extern unsigned char DAT_145ad84c0[];
extern void* DAT_145a5cd58;
void* FUN_1408bf9a0(void*);

void FUN_141089910()
{
    if (DAT_145a5cd58 == 0)
    {
        DAT_145a5cd58 = FUN_1408bf9a0(DAT_145ad84c0);
    }
}
}   // namespace f4m_141089910

// @f4 0x141089940
namespace f4m_141089940 {
extern unsigned char DAT_145ad8480[];
extern void* DAT_145ad8390;
void* FUN_1410952d0(void*);

void FUN_141089940()
{
    if (DAT_145ad8390 == 0)
    {
        DAT_145ad8390 = FUN_1410952d0(DAT_145ad8480);
    }
}
}   // namespace f4m_141089940

// @f4 0x141089970
namespace f4m_141089970 {
extern unsigned char DAT_145ad83b0[];
extern void* DAT_1458d3478;
void* FUN_1410a7a60(void*);

void FUN_141089970()
{
    if (DAT_1458d3478 == 0)
    {
        DAT_1458d3478 = FUN_1410a7a60(DAT_145ad83b0);
    }
}
}   // namespace f4m_141089970

// @f4 0x1410899a0
namespace f4m_1410899a0 {
extern unsigned char DAT_145ad8440[];
extern void* DAT_145ad73f0;
void* FUN_141004e60(void*);

void FUN_1410899a0()
{
    if (DAT_145ad73f0 == 0)
    {
        DAT_145ad73f0 = FUN_141004e60(DAT_145ad8440);
    }
}
}   // namespace f4m_1410899a0

// @f4 0x1410899d0
namespace f4m_1410899d0 {
// The singleton guard.  src: reasoned name
extern "C" void* DAT_145a5c978;

// The object the guard points at.  src: reasoned name
extern "C" char DAT_145ad83a0[];

// The object's pointer field.  src: reasoned name
extern "C" char DAT_145ad83a4[];

// The field's default constructor.  src: traced callee
extern "C" void* FUN_141b10910(void* p);

// Builds the object on first use and returns its field.  src: reasoned name
#pragma warning(push)
#pragma warning(disable: 4715)
void* FUN_1410899d0()
{
    if (!DAT_145a5c978)
    {
        DAT_145a5c978 = DAT_145ad83a0;
        void* p = *(void**)FUN_141b10910(DAT_145ad83a4);
        DAT_145a5c978 = DAT_145ad83a0;
        return p;
    }
}
#pragma warning(pop)
}   // namespace f4m_1410899d0

// @f4 0x141089a20
namespace f4m_141089a20 {
extern unsigned char DAT_145ad8500[];
extern void* DAT_145ad8330;
void* FUN_141054240(void*);

void FUN_141089a20()
{
    if (DAT_145ad8330 == 0)
    {
        DAT_145ad8330 = FUN_141054240(DAT_145ad8500);
    }
}
}   // namespace f4m_141089a20

// @f4 0x141089a50
namespace f4m_141089a50 {
extern unsigned char DAT_145ad8400[];
extern void* DAT_145a5c770;
void* FUN_1411de880(void*);

void FUN_141089a50()
{
    if (DAT_145a5c770 == 0)
    {
        DAT_145a5c770 = FUN_1411de880(DAT_145ad8400);
    }
}
}   // namespace f4m_141089a50

// @f4 0x141089a80
namespace f4m_141089a80 {
extern unsigned char DAT_145ad84c0[];
extern void* DAT_145a5cd58;
void* FUN_1408bf9a0(void*);

void FUN_141089a80()
{
    if (DAT_145a5cd58 == 0)
    {
        DAT_145a5cd58 = FUN_1408bf9a0(DAT_145ad84c0);
    }
}
}   // namespace f4m_141089a80

// @f4 0x141089ab0
namespace f4m_141089ab0 {
extern unsigned char DAT_145ad8480[];
extern void* DAT_145ad8390;
void* FUN_1410952d0(void*);

void FUN_141089ab0()
{
    if (DAT_145ad8390 == 0)
    {
        DAT_145ad8390 = FUN_1410952d0(DAT_145ad8480);
    }
}
}   // namespace f4m_141089ab0

// @f4 0x141089ae0
namespace f4m_141089ae0 {
// CombatThreatMap constructor (FUN_1410a7a60) // src: PDB 1.10.155
void * __fastcall FUN_1410a7a60(void *buffer);

// Singleton instance pointer // src: PDB 1.10.155
extern void *DAT_1458d3478;

// Static buffer for CombatThreatMap // src: PDB 1.10.155
extern unsigned char DAT_145ad83b0[];

void __fastcall FUN_141089ae0(void)
{
	if (DAT_1458d3478 == nullptr) {
		DAT_1458d3478 = FUN_1410a7a60(DAT_145ad83b0);
	}
}
}   // namespace f4m_141089ae0

// @f4 0x141089b30
namespace f4m_141089b30 {
extern void* DAT_145ad73f0;
void FUN_141004eb0(void*);

void FUN_141089b30()
{
    if (DAT_145ad73f0 != 0)
    {
        FUN_141004eb0(DAT_145ad73f0);
        DAT_145ad73f0 = 0;
    }
}
}   // namespace f4m_141089b30

// @f4 0x141089b80
namespace f4m_141089b80 {
extern void* DAT_145ad8330;

void FUN_14106b680(void* ptr);

void FUN_141089b80()
{
    if (DAT_145ad8330)
    {
        FUN_14106b680((char*)DAT_145ad8330 + 0x10);
        DAT_145ad8330 = NULL;
    }
}
}   // namespace f4m_141089b80

// @f4 0x141089bb0
namespace f4m_141089bb0 {
extern void* DAT_145a5c770;
void FUN_1411de8d0(void*);

void FUN_141089bb0()
{
    if (DAT_145a5c770 != 0)
    {
        FUN_1411de8d0(DAT_145a5c770);
        DAT_145a5c770 = 0;
    }
}
}   // namespace f4m_141089bb0

// @f4 0x141089be0
namespace f4m_141089be0 {
extern void* DAT_145a5cd58;
void FUN_1408bf9f0(void*);

void FUN_141089be0()
{
    if (DAT_145a5cd58 != 0)
    {
        FUN_1408bf9f0(DAT_145a5cd58);
        DAT_145a5cd58 = 0;
    }
}
}   // namespace f4m_141089be0

// @f4 0x141089c10
namespace f4m_141089c10 {
extern void* DAT_145ad8390;
void FUN_141095320(void*);

void FUN_141089c10()
{
    if (DAT_145ad8390 != 0)
    {
        FUN_141095320(DAT_145ad8390);
        DAT_145ad8390 = 0;
    }
}
}   // namespace f4m_141089c10

// @f4 0x141089c40
namespace f4m_141089c40 {
extern void* DAT_1458d3478;
void FUN_1410a7ab0(void*);

void FUN_141089c40()
{
    if (DAT_1458d3478 != 0)
    {
        FUN_1410a7ab0(DAT_1458d3478);
        DAT_1458d3478 = 0;
    }
}
}   // namespace f4m_141089c40

// @f4 0x141089c70
namespace f4m_141089c70 {
// The static instance pointer of the CombatCoverMap singleton manager.
extern unsigned __int64 DAT_145ad73f0;

// CombatCoverMap::~CombatCoverMap  // src: PDB 1.10.155
extern void FUN_141004eb0(void* pInstance);

// BSTSingletonSDMBase<BSTSDMTraits<CombatCoverMap,
// BSTSingletonSDMOpStaticBuffer<CombatCoverMap> > >::KillSDM  // src: PDB 1.10.155
void FUN_141089c70()
{
    if (DAT_145ad73f0 != 0)
    {
        FUN_141004eb0((void*)DAT_145ad73f0);
        DAT_145ad73f0 = 0;
    }
}
}   // namespace f4m_141089c70

// @f4 0x141089cc0
namespace f4m_141089cc0 {
extern void* DAT_145ad8330;

void FUN_14106b680(void* ptr);

void FUN_141089cc0()
{
    if (DAT_145ad8330)
    {
        FUN_14106b680((char*)DAT_145ad8330 + 0x10);
        DAT_145ad8330 = NULL;
    }
}
}   // namespace f4m_141089cc0

// @f4 0x141089cf0
namespace f4m_141089cf0 {
extern void* DAT_145a5c770;
void FUN_1411de8d0(void*);

void FUN_141089cf0()
{
    if (DAT_145a5c770 != 0)
    {
        FUN_1411de8d0(DAT_145a5c770);
        DAT_145a5c770 = 0;
    }
}
}   // namespace f4m_141089cf0

// @f4 0x141089d20
namespace f4m_141089d20 {
extern void* DAT_145a5cd58;
void FUN_1408bf9f0(void*);

void FUN_141089d20()
{
    if (DAT_145a5cd58 != 0)
    {
        FUN_1408bf9f0(DAT_145a5cd58);
        DAT_145a5cd58 = 0;
    }
}
}   // namespace f4m_141089d20

// @f4 0x141089d50
namespace f4m_141089d50 {
extern void* DAT_145ad8390;
void FUN_141095320(void*);

void FUN_141089d50()
{
    if (DAT_145ad8390 != 0)
    {
        FUN_141095320(DAT_145ad8390);
        DAT_145ad8390 = 0;
    }
}
}   // namespace f4m_141089d50

// @f4 0x141089d80
namespace f4m_141089d80 {
struct Manager_141089d80;

void FUN_1410a7ab0(Manager_141089d80* manager); // destroys and frees the manager

extern Manager_141089d80* DAT_1458d3478;

// Static clean-up: destroys the manager if it exists.
void FUN_141089d80()
{
    if (DAT_1458d3478)
    {
        FUN_1410a7ab0(DAT_1458d3478);
        DAT_1458d3478 = NULL;
    }
}
}   // namespace f4m_141089d80

// @f4 0x141089dc0
namespace f4m_141089dc0 {
// Does nothing (an empty override or callback).
void FUN_141089dc0()
{
}
}   // namespace f4m_141089dc0

// @f4 0x141089dd0
namespace f4m_141089dd0 {
extern char DAT_145ad8440;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141089dd0() const;
};

const void* BGSProcedureRangeExecState::FUN_141089dd0() const
{
    return &DAT_145ad8440;
}
}   // namespace f4m_141089dd0

// @f4 0x141089de0
namespace f4m_141089de0 {
extern char DAT_145ad83a0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141089de0() const;
};

const void* BGSProcedureRangeExecState::FUN_141089de0() const
{
    return &DAT_145ad83a0;
}
}   // namespace f4m_141089de0

// @f4 0x141089df0
namespace f4m_141089df0 {
extern char DAT_145ad8500;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141089df0() const;
};

const void* BGSProcedureRangeExecState::FUN_141089df0() const
{
    return &DAT_145ad8500;
}
}   // namespace f4m_141089df0

// @f4 0x141089e00
namespace f4m_141089e00 {
extern char DAT_145ad8400;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141089e00() const;
};

const void* BGSProcedureRangeExecState::FUN_141089e00() const
{
    return &DAT_145ad8400;
}
}   // namespace f4m_141089e00

// @f4 0x141089e10
namespace f4m_141089e10 {
extern char DAT_145ad84c0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141089e10() const;
};

const void* BGSProcedureRangeExecState::FUN_141089e10() const
{
    return &DAT_145ad84c0;
}
}   // namespace f4m_141089e10

// @f4 0x141089e20
namespace f4m_141089e20 {
extern char DAT_145ad8480;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141089e20() const;
};

const void* BGSProcedureRangeExecState::FUN_141089e20() const
{
    return &DAT_145ad8480;
}
}   // namespace f4m_141089e20

// @f4 0x141089e30
namespace f4m_141089e30 {
extern char DAT_145ad83b0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141089e30() const;
};

const void* BGSProcedureRangeExecState::FUN_141089e30() const
{
    return &DAT_145ad83b0;
}
}   // namespace f4m_141089e30

// @f4 0x141089e60
namespace f4m_141089e60 {
extern char DAT_145ad8390;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141089e60() const;
};

const void* BGSProcedureRangeExecState::FUN_141089e60() const
{
    return &DAT_145ad8390;
}
}   // namespace f4m_141089e60

// @f4 0x141089e70
namespace f4m_141089e70 {
// FUN_141089e70: copy dword from arg1 to arg2, return arg2.
// src: reasoned â€” load/store/return-second shape (L42 companion).
int* FUN_141089e70(int* src, int* out) { *out = *src; return out; }
}   // namespace f4m_141089e70

// @f4 0x141089e80
namespace f4m_141089e80 {
// FUN_141089e80: copy dword from arg1 to arg2, return arg2.
// src: reasoned â€” load/store/return-second shape (L42 companion).
int* FUN_141089e80(int* src, int* out) { *out = *src; return out; }
}   // namespace f4m_141089e80

// @f4 0x141089e90
namespace f4m_141089e90 {
// src: reasoned - float at offset 0x90
float FUN_141089e90(void* self)
{
    return *(float*)((char*)self + 0x90);
}
}   // namespace f4m_141089e90

// @f4 0x141089ea0
namespace f4m_141089ea0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141089ea0(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141089ea0

// @f4 0x141089eb0
namespace f4m_141089eb0 {
struct Record_141089eb0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_141089eb0(const Record_141089eb0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_141089eb0

// @f4 0x141089ec0
namespace f4m_141089ec0 {
extern char DAT_1437c98e8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141089ec0() const;
};

const void* BGSProcedureRangeExecState::FUN_141089ec0() const
{
    return &DAT_1437c98e8;
}
}   // namespace f4m_141089ec0

// @f4 0x141089ed0
namespace f4m_141089ed0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141089ed0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141089ed0

// @f4 0x141089ee0
namespace f4m_141089ee0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141089ee0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141089ee0

// @f4 0x141089ef0
namespace f4m_141089ef0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_14108a110(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_141089ef0();
};

void BSTScatterTable::FUN_141089ef0() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_14108a110(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_141089ef0
