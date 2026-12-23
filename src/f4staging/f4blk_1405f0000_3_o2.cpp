// src/f4staging/f4blk_1405f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <cstdint>
#include <string.h>

// @f4 0x1405f3010
namespace f4m_1405f3010 {
struct Object;

struct Member8_Object
{
	char data[0x70];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
	unsigned char u98;
	char pad99[0x37];
	unsigned __int64 ud0;
};

unsigned __int64 FUN_14072a8d0(void*);
unsigned __int64 FUN_1405f7160(Object*);

void FUN_1405f3010(Object* apThis)
{
	unsigned __int64 r0 = FUN_14072a8d0(&apThis->k8);
	apThis->u80 = 0;
	apThis->u78 = 0;
	apThis->u90 = 0;
	apThis->u88 = 0;
	apThis->u98 = 0;
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_1405f7160(apThis);
	unsigned __int64 v1 = r1;
	apThis->ud0 = 0;
}
}   // namespace f4m_1405f3010

// @f4 0x1405f3070
namespace f4m_1405f3070 {
// src: PC_PDB_2019 0x1405f3070

extern "C" uint64_t DAT_1459da838;
extern "C" uint64_t DAT_1458e29a8;

template <uint32_t Bits = 21, uint32_t Gen = 5>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis(); // +0x08
    volatile long m_uiRefCount; // +0x08

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR {
public:
    uint8_t pad00[0x20];
    BSHandleRefObject m_refObj; // +0x20
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
};

class HandleManager;

template <class T, class Mgr = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& out);
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual void vfn1();
    virtual void vfn2();
    virtual const uint64_t* GetAliasType() const; // +0x18

    void UpdateLinkedAliases() const;
};

class BGSRefAlias : public BGSBaseAlias {
};

struct SmallHandleArray {
    uint32_t capacity; // +0x00 (bit 31 = inline)
    uint32_t pad04;
    union {
        uint32_t inlineData[2]; // +0x08
        uint32_t* heapData;     // +0x08
    };
    BSTArrayBase base; // +0x10

    uint32_t* Data() {
        return (capacity & 0x80000000u) ? inlineData : heapData;
    }
};

class TESQuest {
public:
    uint8_t pad00[0x70];
    BGSBaseAlias** m_aliases;       // +0x70
    uint8_t pad78[0x40];
    SmallHandleArray* m_aliasRefs;  // +0xB8
    uint8_t padC0[0x1F0];
    uint32_t m_activeRefCount;      // +0x2B0

protected:
    void ClearAliasFromRef(const BGSRefAlias& alias, TESObjectREFR& ref);

private:
    void ClearAliasAtIndex(uint32_t index);
};

void TESQuest::ClearAliasAtIndex(uint32_t index) {
    BGSBaseAlias* alias = m_aliases[index];
    BGSRefAlias* refAlias = 0;
    if (alias) {
        if (*alias->GetAliasType() == DAT_1459da838 || *alias->GetAliasType() == DAT_1458e29a8) {
            refAlias = static_cast<BGSRefAlias*>(alias);
        }
    }

    SmallHandleArray* arr = &m_aliasRefs[index];
    uint32_t sz = arr->base.size;
    if (sz) {
        BSPointerHandle<TESObjectREFR> h;
        h.handle.handle = (sz > 0 ? arr->Data()[0] : 0);
        NiPointer<TESObjectREFR> tmp;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(h, tmp);
        TESObjectREFR* refObj = tmp.m_pObject;
        if (refObj) {
            ClearAliasFromRef(*refAlias, *refObj);
        }

        SmallHandleArray& a = m_aliasRefs[index];
        uint32_t n = a.base.size;
        if (n == 1) {
            if (a.Data()) {
                a.base.size = 0;
            }
        } else {
            uint32_t count = n - 1;
            a.base.MoveItems(a.Data(), 0, 1, count, 4);
            a.base.size--;
        }

        m_activeRefCount--;
        refAlias->UpdateLinkedAliases();

        if (refObj) {
            refObj->m_refObj.DecRefCount();
        }
    }
}
}   // namespace f4m_1405f3070

// @f4 0x1405f3200
namespace f4m_1405f3200 {
// FUN_1405f3200: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_1405f3200(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_1405f3200(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1405f3200

// @f4 0x1405f3290
namespace f4m_1405f3290 {
extern void FUN_1405e5fa0(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1405f3290(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_1405e5fa0(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1405f3290

// @f4 0x1405f3330
namespace f4m_1405f3330 {
struct Element_1405f3330
{
    uint32_t unk00;   
    uint32_t unk04;   
    void* unk08;      
    void* unk10;      
    void* unk18;      
};

struct Container_1405f3330
{
    Element_1405f3330* data;   
};

void FUN_1405f3330(Container_1405f3330* container, uint32_t index, uint32_t count)
{
    Element_1405f3330* element = &container->data[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (element != 0)
        {
            element->unk00 = 0;
            element->unk08 = 0;
            element->unk10 = 0;
            element->unk18 = 0;
        }
        ++element;
    }
}
}   // namespace f4m_1405f3330

// @f4 0x1405f3370
namespace f4m_1405f3370 {
class TESObjectREFR;
template <unsigned int FreeListBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
    unsigned int value;
};

template <class T, class Handle>
class BSPointerHandle {
    Handle handle;
};

extern void FUN_141b10d00(BSTArrayBase* array) throw();

template <class T, unsigned int N> class BSTSmallArray {
    unsigned int capacityAndLocalFlag;
    union {
        T* heapStorage;
        unsigned char localStorage[sizeof(T) * N];
    };
    BSTArrayBase array;

public:
    BSTSmallArray() : capacityAndLocalFlag(0x80000000u) {
        FUN_141b10d00(&array);
    }
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1405f3370
void BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1> Item;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++item)
        new (item) Item;
}
}   // namespace f4m_1405f3370

// @f4 0x1405f3420
namespace f4m_1405f3420 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

class TESForm;

// TESQuest: a form class (0x2F0 bytes).
class TESQuest {
public:
    // TESQuest::TESQuest  // src: modding community (Buffout 4 PDB)
    TESForm* FUN_1405d4250();
};

// ConcreteFormFactory<TESQuest, 80>: makes the forms of type 80.
class TESQuestFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new TESQuest.
TESForm* TESQuestFormFactory::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x2F0, 0, false);  // sizeof(TESQuest)
    if (memory) {
        return static_cast<TESQuest*>(memory)->FUN_1405d4250();
    }
    return nullptr;
}
}   // namespace f4m_1405f3420

// @f4 0x1405f3470
namespace f4m_1405f3470 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1405f3470();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1405f3470()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_1405f3470

// @f4 0x1405f3480
namespace f4m_1405f3480 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1405f3480(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405f3480

// @f4 0x1405f34c0
namespace f4m_1405f34c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1405f34c0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405f34c0

// @f4 0x1405f3510
namespace f4m_1405f3510 {
void FUN_141b138c0(void);

void FUN_1405f3510(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_1405f3510

// @f4 0x1405f3550
namespace f4m_1405f3550 {
// Handle table entry: 16 bytes. The first word chains the free entries in bits 0-20, holds
// the generation of the handle that owns the entry in bits 21-25 and an in-use bit.
struct HandleEntry
{
    union
    {
        struct
        {
            uint32_t index : 21;
            uint32_t generation : 5;
            uint32_t allocated : 1;
            uint32_t reserved : 5;
        };
        uint32_t packed;
    };
    uint32_t unk04;     // 04
    void* object;       // 08
};

// Object a handle refers to: a virtual interface and a reference count word.
class HandleObject
{
public:
    virtual void Unused();
    virtual void DeleteThis();

    long refcount;  // 08
};

// The table the handles index into.
struct HandleTable
{
    volatile uint32_t lastFreed;        // 00
    volatile uint32_t freeListHead;     // 04
    BSSpinLock lock;            // 08
    HandleEntry entries[1];     // 10
};

extern HandleTable DAT_1438cd020;

void FUN_141b109b0(BSSpinLock* lock);
void FUN_141b10c00(BSSpinLock* lock);
extern "C" long _InterlockedDecrement(long* value);

void FUN_1405f3550(uint32_t* handle)
{
    if (*handle == 0)
        return;

    FUN_141b109b0(&DAT_1438cd020.lock);

    uint32_t id = *handle;
    uint32_t index = id & 0x1FFFFF;
    HandleEntry* entry = &DAT_1438cd020.entries[index];

    if ((entry->packed & 0x04000000) != 0 && ((entry->packed ^ id) & 0x03E00000) == 0)
    {
        ((HandleObject*)entry->object)->refcount &= 0x3FF;

        HandleObject* object = (HandleObject*)entry->object;
        if (object != 0)
        {
            entry->object = 0;
            if ((_InterlockedDecrement(&object->refcount) & 0x3FF) == 0)
                object->DeleteThis();
        }

        uint32_t head = DAT_1438cd020.freeListHead;
        entry->allocated = 0;
        if (head == 0xFFFFFFFF)
        {
            DAT_1438cd020.lastFreed = index;
        }
        else
        {
            DAT_1438cd020.entries[DAT_1438cd020.freeListHead].index = index;
        }

        entry->index = index;
        DAT_1438cd020.freeListHead = index;
    }

    *handle = 0;
    FUN_141b10c00(&DAT_1438cd020.lock);
}
}   // namespace f4m_1405f3550

// @f4 0x1405f3670
namespace f4m_1405f3670 {
// Does nothing (an empty override or callback).
void FUN_1405f3670()
{
}
}   // namespace f4m_1405f3670

// @f4 0x1405f3680
namespace f4m_1405f3680 {
// Does nothing (an empty override or callback).
void FUN_1405f3680()
{
}
}   // namespace f4m_1405f3680

// @f4 0x1405f3690
namespace f4m_1405f3690 {
// Does nothing (an empty override or callback).
void FUN_1405f3690()
{
}
}   // namespace f4m_1405f3690

// @f4 0x1405f36a0
namespace f4m_1405f36a0 {
// Does nothing (an empty override or callback).
void FUN_1405f36a0()
{
}
}   // namespace f4m_1405f36a0

// @f4 0x1405f36b0
namespace f4m_1405f36b0 {
// Does nothing (an empty override or callback).
void FUN_1405f36b0()
{
}
}   // namespace f4m_1405f36b0

// @f4 0x1405f36c0
namespace f4m_1405f36c0 {
// Does nothing (an empty override or callback).
void FUN_1405f36c0()
{
}
}   // namespace f4m_1405f36c0

// @f4 0x1405f36d0
namespace f4m_1405f36d0 {
// Does nothing (an empty override or callback).
void FUN_1405f36d0()
{
}
}   // namespace f4m_1405f36d0

// @f4 0x1405f36e0
namespace f4m_1405f36e0 {
// Does nothing (an empty override or callback).
void FUN_1405f36e0()
{
}
}   // namespace f4m_1405f36e0

// @f4 0x1405f36f0
namespace f4m_1405f36f0 {
// Does nothing (an empty override or callback).
void FUN_1405f36f0()
{
}
}   // namespace f4m_1405f36f0

// @f4 0x1405f3700
namespace f4m_1405f3700 {
// Does nothing (an empty override or callback).
void FUN_1405f3700()
{
}
}   // namespace f4m_1405f3700

// @f4 0x1405f3710
namespace f4m_1405f3710 {
// Does nothing (an empty override or callback).
void FUN_1405f3710()
{
}
}   // namespace f4m_1405f3710

// @f4 0x1405f3720
namespace f4m_1405f3720 {
// Does nothing (an empty override or callback).
void FUN_1405f3720()
{
}
}   // namespace f4m_1405f3720

// @f4 0x1405f3730
namespace f4m_1405f3730 {
extern void FUN_141b111f0(BSTArrayHeapAllocator*);
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            FUN_141b111f0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }

private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

class BGSLocation;
struct BGSLocationReferenceIDArray {
    BGSLocation* location;
    BSTArray<unsigned, BSTArrayHeapAllocator> referenceIDs;
};

template <>
// src: PC_PDB_2019 0x1405f3730
void BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    BGSLocationReferenceIDArray* next = static_cast<BGSLocationReferenceIDArray*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BGSLocationReferenceIDArray();
}
}   // namespace f4m_1405f3730

// @f4 0x1405f37c0
namespace f4m_1405f37c0 {
void FUN_141b11be0(void* allocator);
void FUN_141b10fc0(void* arrayBase);

struct ArrayItem_1405f37c0
{
    uint32_t flags;          
    uint32_t unk04;          
    void* data;              
    uint32_t size;           
    uint32_t unk14;          
};

struct ArrayOwner_1405f37c0
{
    ArrayItem_1405f37c0* items;  
};

void FUN_1405f37c0(ArrayOwner_1405f37c0* owner, uint32_t index, uint32_t count)
{
    ArrayItem_1405f37c0* item = &owner->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        void* data;
        if (item->flags & 0x80000000)
            data = &item->data;
        else
            data = item->data;

        if (data != 0)
        {
            FUN_141b11be0(item);
            item->size = 0;
        }
        FUN_141b10fc0(&item->size);
        ++item;
    }
}
}   // namespace f4m_1405f37c0

// @f4 0x1405f3840
namespace f4m_1405f3840 {
struct SmallU32Arr {
    uint32_t capacity;
    uint32_t pad04;
    union {
        uint32_t* ptr;
        uint32_t inlineData[2];
    };
    uint32_t size;

    const uint32_t& GetFirst() const {
        return (capacity & 0x80000000u) ? inlineData[0] : ptr[0];
    }
};

class TESQuest;
extern "C" uint32_t* FUN_1405f3840(const TESQuest* self, uint32_t* out, uint32_t aliasID);

class TESQuest {
    uint32_t GetAliasIndex(uint32_t aliasID) const;
public:
    uint8_t pad00[0xB8];
    SmallU32Arr* aliasHandles;

    friend struct HandleOut;
    friend uint32_t* FUN_1405f3840(const TESQuest* self, uint32_t* out, uint32_t aliasID);
};

extern "C" uint32_t DAT_1438cce04;
extern "C" uint32_t DAT_145aa4390;

extern "C" uint32_t* FUN_1405f3840(const TESQuest* self, uint32_t* out, uint32_t aliasID) {
    *out = DAT_1438cce04;
    if (aliasID == 0xFFFFFFFEu) {
        *out = DAT_145aa4390;
        return out;
    }
    uint32_t idx = self->GetAliasIndex(aliasID);
    if (idx != 0xFFFFFFFFu) {
        const SmallU32Arr& arr = self->aliasHandles[idx];
        const uint32_t& ref = (arr.size > 0) ? arr.GetFirst() : DAT_1438cce04;
        *out = ref;
    }
    return out;
}
}   // namespace f4m_1405f3840

// @f4 0x1405f39c0
namespace f4m_1405f39c0 {
extern void* DAT_145fff088;
void FUN_14018b7b0(void*);
void FUN_141ca39b0(void*, void*);

void FUN_1405f39c0(void* apArg1)
{
    FUN_14018b7b0(apArg1);
    FUN_141ca39b0(DAT_145fff088, apArg1);
}
}   // namespace f4m_1405f39c0

// @f4 0x1405f3af0
namespace f4m_1405f3af0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_1405f3af0(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1405f3af0

// @f4 0x1405f3b50
namespace f4m_1405f3b50 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_1405f3b50(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1405f3b50

// @f4 0x1405f3bb0
namespace f4m_1405f3bb0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_1405f3bb0(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1405f3bb0

// @f4 0x1405f3c10
namespace f4m_1405f3c10 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_1405f3c10(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1405f3c10

// @f4 0x1405f3cb0
namespace f4m_1405f3cb0 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_1405f3cb0(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_1405f3cb0

// @f4 0x1405f3dd0
namespace f4m_1405f3dd0 {
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" char DAT_142cbba48;

struct Cls_1405f3dd0 {
    uint8_t unk00[0x78];
    void* ptr78;
};

extern "C" bool FUN_1405f3dd0(Cls_1405f3dd0* self, char* buffer, uint32_t size, uint32_t id)
{
    void* obj = self->ptr78;
    void** vtable = *reinterpret_cast<void***>(obj);
    uint32_t value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x14);
    typedef const char* (__fastcall *GetNameFn)(void*);
    const char* name = reinterpret_cast<GetNameFn>(vtable[0x1d0 / 8])(obj);
    FUN_1400431d0(buffer, size, &DAT_142cbba48, name, value);
    return true;
}
}   // namespace f4m_1405f3dd0

// @f4 0x1405f3ea0
namespace f4m_1405f3ea0 {
extern "C" {
    extern uint64_t DAT_142c4bb83;
}

struct TargetStruct {
    uint8_t unk00[0x2b8];
    uint64_t unk2b8;
};

uint64_t FUN_1405f3ea0(TargetStruct* self) {
    uint64_t rdx = self->unk2b8;
    uint64_t rax = (uint64_t)&DAT_142c4bb83;

    if (rdx >= 1) {
        rax = rdx;
    }

    return rax;
}
}   // namespace f4m_1405f3ea0

// @f4 0x1405f3ec0
namespace f4m_1405f3ec0 {
struct Object
{
    uint8_t unknown000[0x2b8];
    const char* text;
    uint16_t wideChar;
};

uint64_t FUN_1405f3ec0(Object* object)
{
    uint16_t character = object->wideChar;
    if (character == 0xffff)
        return strlen(object->text);
    return character;
}
}   // namespace f4m_1405f3ec0

// @f4 0x1405f3ef0
namespace f4m_1405f3ef0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESQuest;

const ENUM_FORM_ID kQUST = static_cast<ENUM_FORM_ID>(0x50);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESQuest, kQUST>*)
{
    return kQUST;
}
}   // namespace f4m_1405f3ef0

// @f4 0x1405f3f00
namespace f4m_1405f3f00 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1405f3f00(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405f3f00

// @f4 0x1405f3f10
namespace f4m_1405f3f10 {
int64_t FUN_1405f3f10(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_1405f3f10

// @f4 0x1405f3f20
namespace f4m_1405f3f20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15;
};

unsigned int FUN_1405f3f20(UnkObject* self) {
    return self->unk15;
}
}   // namespace f4m_1405f3f20

// @f4 0x1405f3f30
namespace f4m_1405f3f30 {
struct Object_1405f3f30
{
    uint32_t FUN_1405f3f30() const;

    uint8_t unk00[0x1A];
    uint8_t unkBits : 3; // 0x1A
    uint8_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t Object_1405f3f30::FUN_1405f3f30() const
{
    return flag;
}
}   // namespace f4m_1405f3f30

// @f4 0x1405f3f40
namespace f4m_1405f3f40 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1405f3f40(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1405f3f40

// @f4 0x1405f3fa0
namespace f4m_1405f3fa0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1405f3fa0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1405f3fa0
