// src/f4staging/f4blk_140060000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x140065150
namespace f4m_140065150 {
// addr: 0x140065150
// src: public symbol PC_PDB_2019 0x140065150

struct Node140065150 {
    char pad[0x30];
    Node140065150* next;
};

struct Block140065150 {
    char pad[0x30];
    Node140065150* slots[8];
    char pad2[0x68 - 0x70 + 0x40];
    unsigned int count;
};

struct Policy140065150 {
    void* arena;
    unsigned int size;
    int used;
    Block140065150* root;
    Node140065150* nodes;
};

struct NoOp140065150 {
};

extern "C" void FUN_140063590(Policy140065150* self, Node140065150** node, NoOp140065150& functor, bool freeMemory);
extern "C" void FUN_141b138c0(const Policy140065150* self, void* p);
extern "C" void FUN_141b13890(Policy140065150* self);

void FUN_140065150(Policy140065150* self)
{
    Block140065150* block = self->root;
    if (block) {
        NoOp140065150 functor;
        unsigned int n = *(unsigned int*)((char*)block + 0x68);
        if (n) {
            Node140065150** p = (Node140065150**)((char*)block + 0x30);
            do {
                FUN_140063590(self, p, functor, true);
                ++p;
                --n;
            } while (n);
            FUN_140063590(self, p, functor, true);
        }
        FUN_141b138c0(self, block);
        self->used += -6;
    }
    Node140065150** pp = (Node140065150**)&self->root;
    *pp = 0;
    Node140065150* node = self->nodes;
    while (node) {
        Node140065150* cur = node;
        node = node->next;
        FUN_141b138c0(self, cur);
    }
    self->size = 0;
    FUN_141b13890(self);
}
}   // namespace f4m_140065150

// @f4 0x140065230
namespace f4m_140065230 {
class TESObjectCELL;

class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
public:
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void Deallocate(void* apMemory, bool abAligned);
};
extern char DAT_1438cc980[];       // MemoryManager singleton buffer
extern uint32_t DAT_1438cce00;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

struct CellSetEntry {
    const TESObjectCELL* value;   // 00
    CellSetEntry* next;           // 08
};

class CellSetKernel {   // BSTScatterTableKernel<...TESObjectCELL const*...>
public:
    static void FUN_140066dc0(const TESObjectCELL* const& arKey, const TESObjectCELL* const& arValue);   // BSTScatterTableKernel<...>::NoOpFunctor
};

// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const*, TESObjectCELL const*, BSTSetKeyValuePolicy, ...>>
class CellSetBase {
public:
    ~CellSetBase();
    uint32_t pad00;
    uint32_t uiCapacity;    // 04
    uint32_t uiFree;        // 08
    uint32_t uiFreeIndex;   // 0c
    const void* pSentinel;  // 10
    uint64_t pad18;
    CellSetEntry* pEntries; // 20
};

CellSetBase::~CellSetBase() {
    if (pEntries) {
        CellSetEntry* pEntry = pEntries;
        uint32_t uiRemaining = uiCapacity;
        while (uiRemaining) {
            --uiRemaining;
            if (pEntry->next) {
                CellSetKernel::FUN_140066dc0(pEntry->value, pEntry->value);
                pEntry->next = 0;
            }
            ++pEntry;
        }
        void* pMemory = pEntries;
        GetMemoryManager().Deallocate(pMemory, false);
        uiCapacity = 0;
        uiFree = 0;
        pEntries = 0;
        uiFreeIndex = 0;
    } else {
        uiCapacity = 0;
        uiFree = 0;
        uiFreeIndex = 0;
    }
}
}   // namespace f4m_140065230

// @f4 0x1400653a0
namespace f4m_1400653a0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1400653a0)

struct hkMemoryAllocator_1400653a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1400653a0 {
    uint64_t f[12];
};

template <typename T>
struct hkArray_1400653a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1400653a0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1400653a0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1400653a0<Elem_1400653a0>;
}   // namespace f4m_1400653a0

// @f4 0x140065410
namespace f4m_140065410 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x140065410)

struct hkMemoryAllocator_140065410 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_140065410 {
    uint64_t f[12];
};

template <typename T>
struct hkArray_140065410 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_140065410() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_140065410*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_140065410<Elem_140065410>;
}   // namespace f4m_140065410

// @f4 0x140065470
namespace f4m_140065470 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_140065470 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_140065470();
};

hkRefPtr_140065470::~hkRefPtr_140065470() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_140065470

// @f4 0x140065550
namespace f4m_140065550 {
// addr: 0x140065550
// src: PC_PDB_2019 0x140065550
// src: RTTI hknpAllHitsCollector::~hknpAllHitsCollector


extern "C" const __m128 DAT_143828670;   // hkSimdReal max constant
extern void* DAT_142c4cec8[];             // hknpAllHitsCollector vftable
extern void* DAT_142c4a7c0[];             // hkBaseObject vftable

struct hkMemoryAllocator_140065550;

struct hkMemoryAllocatorVtbl_140065550
{
    void* slots[4];
    void (*BufFree)(hkMemoryAllocator_140065550* self, void* memory, int bytes);   // 0x20
};

struct hkMemoryAllocator_140065550
{
    hkMemoryAllocatorVtbl_140065550* vtbl;
    void BufFree(void* memory, int bytes) { vtbl->BufFree(this, memory, bytes); }
};

extern hkMemoryAllocator_140065550 DAT_14382a4d0;

struct hkBaseObject_140065550
{
    void* vftable;

    ~hkBaseObject_140065550()
    {
        vftable = DAT_142c4a7c0;
    }
};

struct hknpCollisionQueryCollector_140065550 : hkBaseObject_140065550
{
    uint32_t earlyOutThreshold;     // 0x08
    uint32_t pad0c;
    __m128 earlyOutDistance;        // 0x10
};

struct hkHitArray_140065550
{
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void* data;                 // 0x20
    int size;                   // 0x28
    int capacityAndFlags;       // 0x2c

    void clear() { size = 0; }
    int getCapacity() const { return capacityAndFlags & CAPACITY_MASK; }

    ~hkHitArray_140065550()
    {
        if ((capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            DAT_14382a4d0.BufFree(data, getCapacity() * 96);
        data = 0;
        capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

// hknpAllHitsCollector
struct hknpAllHitsCollector_140065550 : hknpCollisionQueryCollector_140065550
{
    hkHitArray_140065550 hits;  // 0x20

    void FUN_140065550();
};

void hknpAllHitsCollector_140065550::FUN_140065550()
{
    vftable = DAT_142c4cec8;
    _mm_store_ps((float*)&earlyOutDistance, DAT_143828670);
    hits.clear();
    hits.~hkHitArray_140065550();
    hkBaseObject_140065550::~hkBaseObject_140065550();
}
}   // namespace f4m_140065550

// @f4 0x1400655f0
namespace f4m_1400655f0 {
extern DWORD DAT_145b02960;

struct ThreadPoolState_1400655f0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct PoolInterface_1400655f0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void FUN_1400655f0(void* object)
{
    if (object == 0)
        return;
    ThreadPoolState_1400655f0* state = (ThreadPoolState_1400655f0*)TlsGetValue(DAT_145b02960);
    PoolInterface_1400655f0* pool = (PoolInterface_1400655f0*)state->unk58;
    pool->unk10(object, 0x3f0);
}
}   // namespace f4m_1400655f0

// @f4 0x140065630
namespace f4m_140065630 {
// The heap a thread frees its objects to.
class Heap_140065630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, int32_t bytes);
};

// The per-thread set of heaps; only the general heap is used here.
struct MemoryRouter_140065630 {
    uint8_t unk00[0x58];
    Heap_140065630* heap;
};

// The start of every object that records its own allocation size.
struct SizedObject_140065630 {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

// The thread-local slot that holds the current thread's memory router.
extern DWORD DAT_145b02960;

// Returns an object's block to the current thread's heap, using the size the object
// recorded when it has one and the caller's size otherwise.
void FUN_140065630(void* block, uint64_t bytes)
{
    SizedObject_140065630* object = static_cast<SizedObject_140065630*>(block);
    int32_t size = static_cast<int32_t>((object->memSize == 0xffff) ? bytes : object->memSize);
    MemoryRouter_140065630* router = static_cast<MemoryRouter_140065630*>(TlsGetValue(DAT_145b02960));
    router->heap->unk10(block, size);
}
}   // namespace f4m_140065630

// @f4 0x140065680
namespace f4m_140065680 {
// The heap a thread frees its objects to.
class Heap_140065680 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, int32_t bytes);
};

// The per-thread set of heaps; only the general heap is used here.
struct MemoryRouter_140065680 {
    uint8_t unk00[0x58];
    Heap_140065680* heap;
};

// The start of every object that records its own allocation size.
struct SizedObject_140065680 {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

// The thread-local slot that holds the current thread's memory router.
extern DWORD DAT_145b02960;

// Returns an object's block to the current thread's heap, using the size the object
// recorded when it has one and the caller's size otherwise.
void FUN_140065680(void* block, uint64_t bytes)
{
    SizedObject_140065680* object = static_cast<SizedObject_140065680*>(block);
    int32_t size = static_cast<int32_t>((object->memSize == 0xffff) ? bytes : object->memSize);
    MemoryRouter_140065680* router = static_cast<MemoryRouter_140065680*>(TlsGetValue(DAT_145b02960));
    router->heap->unk10(block, size);
}
}   // namespace f4m_140065680

// @f4 0x1400656d0
namespace f4m_1400656d0 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void FUN_1400656d0(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_1400656d0
