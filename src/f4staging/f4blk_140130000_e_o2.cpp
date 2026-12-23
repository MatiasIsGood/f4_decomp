// src/f4staging/f4blk_140130000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include <string.h>
#include <cstring>
#include <xmmintrin.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x14013e040
namespace f4m_14013e040 {
struct Guard{CRITICAL_SECTION* section;Guard* FUN_14013e040(CRITICAL_SECTION*);};Guard* Guard::FUN_14013e040(CRITICAL_SECTION* value){section=value;EnterCriticalSection(section);return this;}
}   // namespace f4m_14013e040

// @f4 0x14013e070
namespace f4m_14013e070 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14013e070(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14013e070

// @f4 0x14013e0c0
namespace f4m_14013e0c0 {
class TESObjectREFR;
template <uint32_t IndexBits, uint32_t AgeBits> class BSUntypedPointerHandle;
template <class Object, class Handle> class BSPointerHandle;
template <class Key, class Value> class NiTMapItem;
template <class Item> class DFALL;

void FUN_14013ee70(void* map);
void* FUN_141b3d6c0(uint32_t size);
void FUN_141b3d920(void* buckets);

template <class Allocator, class Key, class Value>
class NiTMapBase
{
public:
    NiTMapBase(uint32_t capacity)
    {
        bucketCount = capacity;
        itemCount = 0;
        buckets = static_cast<NiTMapItem<Key, Value>**>(FUN_141b3d6c0(capacity * 8));
        memset(buckets, 0, static_cast<size_t>(bucketCount) * 8);
    }

    virtual ~NiTMapBase()
    {
        FUN_14013ee70(this);
        FUN_141b3d920(buckets);
    }

protected:
    uint32_t bucketCount;
    NiTMapItem<Key, Value>** buckets;
    uint32_t itemCount;
};

template <class Key, class Value>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<Key, Value> >, Key, Value>
{
public:
    NiTMap(uint32_t capacity) : NiTMapBase<DFALL<NiTMapItem<Key, Value> >, Key, Value>(capacity) {}

    NiTMap* FUN_14013e0c0(uint32_t capacity)
    {
        this->NiTMap::NiTMap(capacity);
        return this;
    }
};

template class NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, uint32_t>;
}   // namespace f4m_14013e0c0

// @f4 0x14013e120
namespace f4m_14013e120 {
struct HandleMapEntry;

struct HandleMap
{
    const void* const* dispatch;
    uint32_t bucketCount;
    HandleMapEntry** buckets;
    uint32_t itemCount;
};

extern const void* const DAT_142c57fd8[];
void* FUN_141b3d6c0(uint32_t bytes);

HandleMap* FUN_14013e120(HandleMap* map, uint32_t bucketCount)
{
    map->dispatch = DAT_142c57fd8;
    map->bucketCount = bucketCount;
    map->itemCount = 0;
    map->buckets = static_cast<HandleMapEntry**>(
        FUN_141b3d6c0(bucketCount * static_cast<uint32_t>(sizeof(*map->buckets))));
    std::memset(map->buckets, 0, static_cast<size_t>(map->bucketCount) * sizeof(*map->buckets));
    return map;
}
}   // namespace f4m_14013e120

// @f4 0x14013e190
namespace f4m_14013e190 {
struct Section:CRITICAL_SECTION{Section* FUN_14013e190();};Section* Section::FUN_14013e190(){InitializeCriticalSection(this);return this;}
}   // namespace f4m_14013e190

// @f4 0x14013e1b0
namespace f4m_14013e1b0 {
struct CachedStringStorage {
  const char *entry;
};
extern void FUN_141b41ca0(CachedStringStorage *string);

struct CachedEntryState {
  CachedEntryState();
  bool selected;
  bool loaded;
  bool enabled;
  uint32_t flags;
  void *first;
  void *second;
  uint32_t count;
  void *owner;
  CachedStringStorage name;
};

// src: reasoned initialization of entry state and a cached default string.
CachedEntryState::CachedEntryState()
    : selected(false), loaded(false), enabled(false), flags(0), first(0), second(0), count(0), owner(0) {
  FUN_141b41ca0(&name);
}
}   // namespace f4m_14013e1b0

// @f4 0x14013e220
namespace f4m_14013e220 {
struct LockOwner
{
    CRITICAL_SECTION* criticalSection;
};

void FUN_14013e220(LockOwner* owner)
{
    CRITICAL_SECTION* criticalSection = owner->criticalSection;
    if (criticalSection != NULL)
        LeaveCriticalSection(criticalSection);
}
}   // namespace f4m_14013e220

// @f4 0x14013e240
namespace f4m_14013e240 {
// Does nothing (an empty override or callback).
void FUN_14013e240()
{
}
}   // namespace f4m_14013e240

// @f4 0x14013e250
namespace f4m_14013e250 {
struct NiNode;  // NiNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NiNode*, BSTArrayHeapAllocator>
struct NiNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14013e250();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiNodePtrArray::FUN_14013e250()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14013e250

// @f4 0x14013e2a0
namespace f4m_14013e2a0 {
// NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_unsignedint {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142c58018[];
extern const void* const DAT_142c57fd8[];
// RemoveAll of this map type
void FUN_14013ee70(NiTMap_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_unsignedint* map);
// NiFree
void FUN_141b3d920(void* memory);

// src: RTTI: destructor of NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int> (NiTMapBase destructor inlined)
void DestroyNiTMap_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_unsignedint(NiTMap_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_unsignedint* map)
{
    map->vtable = DAT_142c58018;
    FUN_14013ee70(map);
    map->vtable = DAT_142c57fd8;
    FUN_14013ee70(map);
    FUN_141b3d920(map->m_ppkHashTable);
}
}   // namespace f4m_14013e2a0

// @f4 0x14013e2e0
namespace f4m_14013e2e0 {
extern "C" {
    void* DAT_142c57fd8[];
    void FUN_14013ee70(void* self);
    void FUN_141b3d920(void* ptr);
}

struct NiTMapBase_14013e2e0 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void FUN_14013e2e0(NiTMapBase_14013e2e0* self)
{
    self->vtable = DAT_142c57fd8;
    FUN_14013ee70(self);
    FUN_141b3d920(self->unk10);
}
}   // namespace f4m_14013e2e0

// @f4 0x14013e310
namespace f4m_14013e310 {
extern void (*DAT_142c17318)(void);

void FUN_14013e310(void)
{
    DAT_142c17318();
    return;
}
}   // namespace f4m_14013e310

// @f4 0x14013e320
namespace f4m_14013e320 {
void FUN_1402f7c20(void* apThis);

void* FUN_14013e320(void* apThis)
{
	FUN_1402f7c20(apThis);
	return apThis;
}
}   // namespace f4m_14013e320

// @f4 0x14013e380
namespace f4m_14013e380 {
struct NiPoint4 {
    NiPoint4() {}
    __m128 Packed() const { return _mm_load_ps(&x); }
    NiPoint4& operator=(const NiPoint4& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        w = arOther.w;
        return *this;
    }

    float x;   // 0x0
    float y;   // 0x4
    float z;   // 0x8
    float w;   // 0xc
};

class __declspec(align(16)) NiMatrix3 {
public:
    NiMatrix3() {}
    NiMatrix3(const __m128& arRow0, const __m128& arRow1, const __m128& arRow2)
    {
        _mm_store_ps(&m_pEntry[0].x, arRow0);
        _mm_store_ps(&m_pEntry[1].x, arRow1);
        _mm_store_ps(&m_pEntry[2].x, arRow2);
    }

    NiMatrix3 operator*(const NiMatrix3& mat) const;

    NiPoint4 m_pEntry[3];   // 0x0
};

// src: PC_PDB_2019 0x14013e380
NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const
{
    __m128 row0 = mat.m_pEntry[0].Packed();
    __m128 axis0 = m_pEntry[0].Packed();
    __m128 axis1 = m_pEntry[1].Packed();
    __m128 axis2 = m_pEntry[2].Packed();
    __m128 row1 = mat.m_pEntry[1].Packed();
    __m128 out0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x55), axis1), _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x00), axis0)), _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0xaa), axis2));
    __m128 row2 = mat.m_pEntry[2].Packed();
    __m128 out1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x55), axis1), _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x00), axis0)), _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0xaa), axis2));
    __m128 out2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x55), axis1), _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x00), axis0)), _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0xaa), axis2));
    return NiMatrix3(out0, out1, out2);
}
}   // namespace f4m_14013e380

// @f4 0x14013e430
namespace f4m_14013e430 {
void FUN_14013ee70(void* map);
void FUN_141b3d920(void* storage);
extern const void* const DAT_142c58018[];
extern const void* const DAT_142c57fd8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UnsignedInt; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UnsignedInt(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c58018;
    FUN_14013ee70(object);
    *static_cast<const void* const**>(object) = DAT_142c57fd8;
    FUN_14013ee70(object);
    FUN_141b3d920(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14013e430

// @f4 0x14013e4b0
namespace f4m_14013e4b0 {
class TESObjectREFR;
template <uint32_t IndexBits, uint32_t AgeBits> class BSUntypedPointerHandle;
template <class Object, class Handle> class BSPointerHandle;
template <class Key, class Value> class NiTMapItem;
template <class Item> class DFALL;

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14013ee70(void* map);
void FUN_141b3d920(void* buckets);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

template <class Allocator, class Key, class Value>
class NiTMapBase
{
public:
    virtual ~NiTMapBase()
    {
        FUN_14013ee70(this);
        FUN_141b3d920(buckets);
    }

private:
    uint32_t bucketCount;
    uint32_t itemCount;
    NiTMapItem<Key, Value>** buckets;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;
typedef NiTMapItem<ReferenceHandle, uint32_t> ReferenceMapItem;
typedef NiTMapBase<DFALL<ReferenceMapItem>, ReferenceHandle, uint32_t> ReferenceMap;

ReferenceMap* FUN_14013e4b0(ReferenceMap* map, uint32_t flags)
{
    map->ReferenceMap::~ReferenceMap();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, map, false);
    }
    return map;
}
}   // namespace f4m_14013e4b0

// @f4 0x14013e520
namespace f4m_14013e520 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142c57f98[];
    extern char DAT_142c4bf38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_1401395d0(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct FUN_14013e520 {
    void* vptr;

    FUN_14013e520(int flag);
};

FUN_14013e520::FUN_14013e520(int flag)
{
    vptr = DAT_142c57f98;
    FUN_1401395d0(this);
    vptr = DAT_142c4bf38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_14013e520

// @f4 0x14013e590
namespace f4m_14013e590 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140139450(void* object);

void* FUN_14013e590(void* object, unsigned int flags)
{
    FUN_140139450(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14013e590

// @f4 0x14013e5f0
namespace f4m_14013e5f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
    unsigned char m28; // +0x28
};

struct Object2
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void* FUN_14013e5f0(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf0(1);
    }
    FUN_141b41e60(&apArg1->m28);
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
}   // namespace f4m_14013e5f0

// @f4 0x14013e6a0
namespace f4m_14013e6a0 {
struct NiNode;  // NiNode

// BSTArray<NiNode*, BSTArrayHeapAllocator>
struct NiNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14013e6a0(NiNode* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NiNodePtrArray::FUN_14013e6a0(NiNode* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NiNode*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiNode**>(data)[index]) NiNode*(item);
    }
    return index;
}
}   // namespace f4m_14013e6a0

// @f4 0x14013e700
namespace f4m_14013e700 {
struct NiNode;  // NiNode

// BSTArray<NiNode*, BSTArrayHeapAllocator>
struct NiNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiNode*));
}
}   // namespace f4m_14013e700

// @f4 0x14013e740
namespace f4m_14013e740 {
struct BSTTupleBGSExplosionFloat;  // BSTTuple<BGSExplosion*,float>
class ScrapHeap;

// BSTArray<BSTTuple<BGSExplosion*,float>, BSScrapArrayAllocator>
struct BSTTupleBGSExplosionFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSExplosionFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BGSExplosion*,float>) */);
}
}   // namespace f4m_14013e740

// @f4 0x14013e780
namespace f4m_14013e780 {
extern "C" void FUN_141b0f450(void* self, void* a);
extern "C" void* FUN_141b0efd0(void* self, uint32_t size, uint32_t alignment, uint32_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* FUN_14013e780(void* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    uint32_t r9 = 0;
    uint32_t r8 = 0;
    uint32_t size = r9 + 0x10;
    void* result = FUN_141b0efd0(&DAT_1438cc980, size, r8, 0);

    if (result != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 8) = 0;
        return result;
    }
    return nullptr;
}
}   // namespace f4m_14013e780

// @f4 0x14013e7d0
namespace f4m_14013e7d0 {
struct NiNode;  // NiNode

// BSTArray<NiNode*, BSTArrayHeapAllocator>
struct NiNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14013e7d0

// @f4 0x14013e800
namespace f4m_14013e800 {
// Does nothing (an empty override or callback).
void FUN_14013e800()
{
}
}   // namespace f4m_14013e800

// @f4 0x14013e810
namespace f4m_14013e810 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

struct Child_14013e810
{
    Child_14013e810() throw() : a(0), b(0), c(0), d(0), e(0), f(0) {}

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    uint32_t a;         // 0x00
    uint16_t b;         // 0x04
    void* c;            // 0x08
    void* d;            // 0x10
    uint32_t e;         // 0x18
    void* f;            // 0x20
};

class Owner_14013e810
{
public:
    void FUN_14013e810();

    char pad00[8];
    Child_14013e810* child;     // 0x08
};

void Owner_14013e810::FUN_14013e810()
{
    if (!child)
        child = new Child_14013e810();
}
}   // namespace f4m_14013e810

// @f4 0x14013e890
namespace f4m_14013e890 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_14013e890(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14013e890

// @f4 0x14013e8d0
namespace f4m_14013e8d0 {
struct MemoryManager;
struct AllocationOwner;

struct AllocationBlock
{
    void* data;
    uint32_t capacity;
    uint32_t count;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

void FUN_14013e8d0(AllocationOwner*, AllocationBlock* block)
{
    block->count = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14013e8d0

// @f4 0x14013e960
namespace f4m_14013e960 {
// FUN_14013e960: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_14013e960 {
    uint64_t* data;  // 00

    uint64_t* FUN_14013e960(uint32_t a_index);
};

uint64_t* Object_14013e960::FUN_14013e960(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_14013e960

// @f4 0x14013e970
namespace f4m_14013e970 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14013e9e0(void*);

void FUN_14013e970(Object* apArg1)
{
    FUN_14013e9e0(&apArg1->m8);
}
}   // namespace f4m_14013e970

// @f4 0x14013e980
namespace f4m_14013e980 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14013e980(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14013e980(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14013e980

// @f4 0x14013e9e0
namespace f4m_14013e9e0 {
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

bool FUN_14013e9e0(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_14013e9e0

// @f4 0x14013eb60
namespace f4m_14013eb60 {
// Reference: saved FNV bscriticalsection_console.inl iterator-advance body; misleading lock names not adopted. Target hash callback takes a temporary key reference.
struct Node {Node* next;unsigned key,value;unsigned GetKey()const{return key;}};
struct Map {virtual void slot0();virtual unsigned Hash(const unsigned&);unsigned bucketCount,fieldc;Node** buckets;void FUN_14013eb60(Node**,unsigned*,unsigned*);};
void Map::FUN_14013eb60(Node** entry,unsigned* key,unsigned* value){unsigned index;Node* current=*entry;*key=current->GetKey();*value=current->value;if(current->next){*entry=current->next;}else{index=Hash(current->GetKey());++index;for(;index<bucketCount;++index){current=buckets[index];if(current){*entry=current;return;}}*entry=0;}}
}   // namespace f4m_14013eb60

// @f4 0x14013ec10
namespace f4m_14013ec10 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_14013ec10 { uint64_t key; void* value; Entry_14013ec10* next; };

struct Table_14013ec10 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_14013ec10* sentinel;
    uint8_t pad18[0x8];
    Entry_14013ec10* entries;

    __forceinline Entry_14013ec10* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_14013ec10* result = 0;
        if (entries) {
            Entry_14013ec10* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_14013ec10 {
    uint8_t pad0[0x78];
    Table_14013ec10 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_14013ec10(Owner_14013ec10* table, const uint64_t& key)
{
    void* value = 0;
    Entry_14013ec10* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_14013ec10

// @f4 0x14013ed10
namespace f4m_14013ed10 {
struct Self14013ed10 {
    int value;
};

// src: reasoned — compare the dwords behind the two pointer arguments
bool FUN_14013ed10(void* self, Self14013ed10* a, Self14013ed10* b)
{
    return a->value == b->value;
}
}   // namespace f4m_14013ed10

// @f4 0x14013ed20
namespace f4m_14013ed20 {
struct HashTable {
    uint64_t unk00;
    uint32_t capacity;
};

// FUN_14013ed20: maps the key behind a pointer to a bucket index.  src: reasoned name (placeholder kept)
uint32_t FUN_14013ed20(HashTable* table, const uint32_t* key)
{
    return (uint32_t)((uint64_t)*key % table->capacity);
}
}   // namespace f4m_14013ed20

// @f4 0x14013ed30
namespace f4m_14013ed30 {
extern void (*DAT_142c17538)(void);

void FUN_14013ed30(void)
{
    DAT_142c17538();
    return;
}
}   // namespace f4m_14013ed30

// @f4 0x14013ed40
namespace f4m_14013ed40 {
extern void (*DAT_142c17538)(void);

void FUN_14013ed40(void)
{
    DAT_142c17538();
    return;
}
}   // namespace f4m_14013ed40

// @f4 0x14013ed50
namespace f4m_14013ed50 {
extern "C" void FUN_141b0f450(void* self, void* a);
extern "C" void* FUN_141b0efd0(void* self, uint32_t size, uint32_t alignment, uint32_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* FUN_14013ed50(void* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    uint32_t r9 = 0;
    uint32_t r8 = 0;
    uint32_t size = r9 + 0x10;
    void* result = FUN_141b0efd0(&DAT_1438cc980, size, r8, 0);

    if (result != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 8) = 0;
        return result;
    }
    return nullptr;
}
}   // namespace f4m_14013ed50

// @f4 0x14013ee70
namespace f4m_14013ee70 {
// src: New Vegas Hash-map clear / remove all entries reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10(MapEntry*);
    virtual void vf14();
    virtual void vf18(MapEntry*);

    unsigned int unk04;
    MapEntry** unk08;
    int unk0C;

    void __thiscall RemoveAll();
};
void __thiscall PointerMap::RemoveAll()
{
    unsigned int index;

    for (index = 0; index < this->unk04; ++index)
    {
        while (this->unk08[index] != 0)
        {
            MapEntry* item = this->unk08[index];
            this->unk08[index] = this->unk08[index]->next;
            this->vf10(item);
            this->vf18(item);
        }
    }

    this->unk0C = 0;
}
}   // namespace f4m_14013ee70

// @f4 0x14013ef20
namespace f4m_14013ef20 {
struct MapKey{unsigned value;MapKey(const MapKey& k):value(k.value){}};
struct RMapItem
{
    RMapItem* m_pkNext;
    MapKey m_key;
};

class RMapBase
{
  public:
    virtual void v00();
    virtual unsigned int KeyToHashIndex(MapKey key);
    virtual bool IsKeysEqual(MapKey key1, MapKey key2);
    virtual void v0C();
    virtual void ClearValue(RMapItem* pkItem);
    virtual void v14();
    virtual void DeleteItem(RMapItem* pkItem);

    unsigned int m_uiHashSize;
    RMapItem** m_ppkHashTable;
    unsigned int m_uiCount;

    bool FUN_14013ef20(const MapKey& key);
};

bool RMapBase::FUN_14013ef20(const MapKey& key)

{

    unsigned int uiIndex = KeyToHashIndex(key);

    RMapItem* pkItem = m_ppkHashTable[uiIndex];

    if (pkItem)

    {

        if (IsKeysEqual(key, pkItem->m_key))

        {

            m_ppkHashTable[uiIndex] = pkItem->m_pkNext;

            ClearValue(pkItem);

            DeleteItem(pkItem);

            m_uiCount--;

            return true;

        }

        else

        {

            RMapItem* pkPrev = pkItem;

            RMapItem* pkCurr = pkPrev->m_pkNext;

            while (pkCurr && !IsKeysEqual(key, pkCurr->m_key))

            {

                pkPrev = pkCurr;

                pkCurr = pkCurr->m_pkNext;

            }

            if (pkCurr)

            {

                pkPrev->m_pkNext = pkCurr->m_pkNext;

                ClearValue(pkCurr);

                DeleteItem(pkCurr);

                m_uiCount--;

                return true;

            }

        }

    }

    return false;

}
}   // namespace f4m_14013ef20
