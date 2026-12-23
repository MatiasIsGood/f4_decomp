// src/f4staging/f4blk_141630000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14163c060
namespace f4m_14163c060 {
struct BShkNonTransformController;  // BShkNonTransformController

// BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>
struct BShkNonTransformControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BShkNonTransformController* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BShkNonTransformControllerPtrArray::Add(BShkNonTransformController* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BShkNonTransformController*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BShkNonTransformController**>(data)[index]) BShkNonTransformController*(item);
    }
    return index;
}
}   // namespace f4m_14163c060

// @f4 0x14163c0c0
namespace f4m_14163c0c0 {
struct Functor_14163c0c0 {
    void* m_o0;
    void* m_o8;
};

struct Obj_14163c0c0 {
    uint32_t m_o0;
    uint32_t m_o4;
    void* m_o8;
    uint64_t m_o10;
};

extern void* DAT_142c4b9d0;
extern void* DAT_142c496c8;
extern uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);
extern void FUN_1418843d0(void*, const void*);

uint32_t FUN_14163c0c0(Obj_14163c0c0* pThis, const void* arg2) {
    Functor_14163c0c0 functor;
    functor.m_o0 = &DAT_142c4b9d0;
    functor.m_o8 = pThis;
    uint32_t idx = FUN_141b10d80(&pThis->m_o10, &functor, pThis->m_o0 & 0x7FFFFFFF, 8);
    functor.m_o0 = &DAT_142c496c8;
    if (idx != (uint32_t)-1) {
        void** arr = (pThis->m_o0 & 0x80000000) ? (void**)&pThis->m_o8 : (void**)pThis->m_o8;
        void* slot = &arr[idx];
        if (slot) {
            FUN_1418843d0(slot, arg2);
        }
    }
    return idx;
}
}   // namespace f4m_14163c0c0

// @f4 0x14163c150
namespace f4m_14163c150 {
extern void* DAT_142c6ca70;
extern void* DAT_142c496c8;
extern "C" uint32_t __fastcall FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern "C" void __fastcall FUN_141b41d70(void* a1, void* a2);

struct Functor_14163c150 {
    void* vftable;
    void* allocator;
};

uint32_t __fastcall FUN_14163c150(char* a1, char* a2) {
    Functor_14163c150 functor;
    functor.vftable = &DAT_142c6ca70;
    functor.allocator = a1;
    uint32_t cap = *reinterpret_cast<uint32_t*>(a1) & 0x7FFFFFFF;
    uint32_t idx = FUN_141b10d80(a1 + 0x20, &functor, cap, 0x18);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* base = (*reinterpret_cast<uint32_t*>(a1) & 0x80000000) ? (a1 + 8) : *reinterpret_cast<char**>(a1 + 8);
        char* elem = base + static_cast<size_t>(idx) * 0x18;
        if (elem) {
            *reinterpret_cast<uint64_t*>(elem) = *reinterpret_cast<uint64_t*>(a2);
            FUN_141b41d70(elem + 8, a2 + 8);
            *reinterpret_cast<uint8_t*>(elem + 0x10) = *reinterpret_cast<uint8_t*>(a2 + 0x10);
        }
    }
    return idx;
}
}   // namespace f4m_14163c150

// @f4 0x14163c1f0
namespace f4m_14163c1f0 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

extern "C" uint32_t FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern "C" void FUN_141b41d70(void* a1, const void* a2);

struct Functor_14163c1f0 {
    void* vftable;
    void* m_o8;
    Functor_14163c1f0(void* a) : vftable(&DAT_142c49db8), m_o8(a) {}
    ~Functor_14163c1f0() { vftable = &DAT_142c496c8; }
};

struct Elem_14163c1f0 {
    uint64_t m_o0;
    uint32_t m_o8;
    uint8_t m_oc;
};

struct Obj_14163c1f0 {
    uint64_t m_o0;
    Elem_14163c1f0* m_o8;
    uint32_t m_o10;

    uint32_t FUN_14163c1f0(const Elem_14163c1f0* src);
};

uint32_t Obj_14163c1f0::FUN_14163c1f0(const Elem_14163c1f0* src) {
    uint32_t idx;
    {
        Functor_14163c1f0 f(this);
        idx = FUN_141b10d80(reinterpret_cast<char*>(this) + 0x18, &f, m_o10, 0x10);
    }
    if (idx != 0xFFFFFFFF) {
        Elem_14163c1f0* dst = reinterpret_cast<Elem_14163c1f0*>(reinterpret_cast<char*>(m_o8) + (static_cast<uint64_t>(idx) << 4));
        if (dst) {
            FUN_141b41d70(dst, src);
            dst->m_o8 = src->m_o8;
            dst->m_oc = src->m_oc;
        }
    }
    return idx;
}
}   // namespace f4m_14163c1f0

// @f4 0x14163c2a0
namespace f4m_14163c2a0 {
class BSScrapArrayAllocator;
uint64_t FUN_141629ea0(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t FUN_14163c2a0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocatorFunctor1(reinterpret_cast<BSScrapArrayAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 0x18))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0xfc));
    if (!(callResult571 == 0xffffffffu)) {
        FUN_141629ea0(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace f4m_14163c2a0

// @f4 0x14163c310
namespace f4m_14163c310 {
// The ragdoll-driver interface of the havok animation graph; its vtable is the graph's first member.
// src: PDB 1.10.155 (BShkbAnimationGraph_vtbl)
class BSIRagdollDriver
{
public:
    virtual ~BSIRagdollDriver();
};

// The engine's intrusive reference-count base; BShkbAnimationGraph keeps it right after the
// interface vtable, so the count sits at 0x08.  src: PDB 1.10.155
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

// The runtime havok animation graph.  src: PDB 1.10.155 (BShkbAnimationGraph : BSIRagdollDriver, BSIntrusiveRefCounted, ...)
class BShkbAnimationGraph : public BSIRagdollDriver, public BSIntrusiveRefCounted
{
};

// Reference policy of BSTSmartPointer: acquiring a reference bumps the pointee's count.  src: PDB 1.10.155
template <class T>
class BSTSmartPointerIntrusiveRefCount
{
public:
    static void Acquire(T* a_ptr)
    {
        _InterlockedIncrement(&a_ptr->uiRefCount);
    }
};

// The engine's intrusive smart pointer.  src: PDB 1.10.155
template <class T, template <class> class TAllocator>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs)
    {
        pPtr = a_rhs.pPtr;
        if (a_rhs.pPtr != nullptr)
        {
            TAllocator<T>::Acquire(a_rhs.pPtr);
        }
        return *this;
    }

    T* pPtr;
};

// The engine's dynamic array: the allocator (element buffer, capacity) first, then the size.  src: PDB 1.10.155 (BSTArray<T, Allocator> : Allocator, BSTArrayBase)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t FUN_14163c310(const T& aValue);
};

// BSTArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>,
// BSTArrayHeapAllocator>::Add: appends one element as uninitialized storage and copy-assigns the
// value into the new slot.  src: PDB 1.10.155
template <class T, class Allocator>
uint32_t BSTArray<T, Allocator>::FUN_14163c310(const T& aValue)
{
    unsigned int iAllocSize = this->capacity;
    BSTArrayAllocatorFunctor<Allocator> arFunctor(this);
    uint32_t result = this->AddUninitialized(arFunctor, iAllocSize, sizeof(T));
    if (result != UINT32_MAX)
    {
        T* pResult = (T*)this->data + result;
        if (pResult != nullptr)
        {
            *pResult = aValue;
        }
    }
    return result;
}

template class BSTArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>;
}   // namespace f4m_14163c310

// @f4 0x14163c380
namespace f4m_14163c380 {
struct Owned {
    __forceinline Owned(Owned& other) {
        void* moved = other.object;
        other.object = 0;
        object = moved;
    }
    void* object;
};

struct OwnedArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14163c380(Owned& value);
};

// Moves value onto the end of the array.
uint32_t OwnedArray::FUN_14163c380(Owned& value) {
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, cap, sizeof(Owned));
    if (index != 0xffffffff) {
        new (&static_cast<Owned*>(data)[index]) Owned(value);
    }
    return index;
}
}   // namespace f4m_14163c380

// @f4 0x14163c3f0
namespace f4m_14163c3f0 {
// src: PDB 1.10.155

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    union {
        struct {
            uint16_t m_memSizeAndRefCount;
            uint16_t m_refCount;
        } parts;
        long m_combined;
    } m_ref;

    __forceinline void addReference() {
        if (m_ref.parts.m_refCount != 0) {
            long cur;
            long next;
            do {
                cur = m_ref.m_combined;
                uint32_t diff = static_cast<uint32_t>((cur + 1) ^ cur);
                next = static_cast<long>((diff & 0xffffu) ^ static_cast<uint32_t>(cur));
            } while (_InterlockedCompareExchange(&m_ref.m_combined, next, cur) != cur);
        }
    }
};

class hkbEventPayload : public hkReferencedObject {};

template <class T>
class hkRefPtr {
public:
    T* m_pntr;
    __forceinline hkRefPtr(const hkRefPtr& o) {
        if (o.m_pntr) {
            o.m_pntr->addReference();
        }
        m_pntr = o.m_pntr;
    }
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[SIZE];
    } storage;
    __forceinline uint32_t GetCapacity() const { return capacity & 0x7fffffffu; }
    __forceinline void* GetData() { return (capacity & 0x80000000u) ? static_cast<void*>(storage.local) : storage.heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add_14163c3f0(const T& item);
};

template <>
uint32_t BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>::Add_14163c3f0(const hkRefPtr<hkbEventPayload>& item) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> func(this);
    uint32_t idx = AddUninitialized(func, GetCapacity(), sizeof(hkRefPtr<hkbEventPayload>));
    if (idx != 0xffffffffu) {
        ::new (static_cast<hkRefPtr<hkbEventPayload>*>(GetData()) + idx) hkRefPtr<hkbEventPayload>(item);
    }
    return idx;
}
}   // namespace f4m_14163c3f0

// @f4 0x14163c4a0
namespace f4m_14163c4a0 {
extern "C" void* FUN_1416450d0(void* self);
extern "C" void FUN_141b41d70(void* dst, void* src);

struct Cls_14163c4a0 {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t FUN_14163c4a0(Cls_14163c4a0* self, void* src)
{
    void* p = FUN_1416450d0(self);
    if (p != nullptr) {
        FUN_141b41d70(p, src);
        FUN_141b41d70(static_cast<uint8_t*>(p) + 8, static_cast<uint8_t*>(src) + 8);
    }
    return self->count - 1;
}
}   // namespace f4m_14163c4a0

// @f4 0x14163c690
namespace f4m_14163c690 {
// A 3x4 transform stored as three aligned rows.
struct __declspec(align(16)) Transform {
    __m128 rows[3];
};

typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> TransformAllocator;

// A growable array of transforms with room for the number of live elements.
struct TransformArray : BSTArrayHeapAllocator {
    uint32_t count;
};

bool FUN_141b10f40(uint32_t* count, TransformAllocator* allocator, uint32_t capacity, uint32_t requested,
                   uint32_t elementSize);

// Appends copies of the transform, returning the index of the first one, or -1 when growing fails.
uint32_t FUN_14163c690(TransformArray* array, const Transform* source, uint32_t copies)
{
    uint32_t firstIndex = array->count;
    TransformAllocator allocator(array);
    if (!FUN_141b10f40(&array->count, &allocator, array->capacity, firstIndex + copies, sizeof(Transform)))
        return static_cast<uint32_t>(-1);

    Transform* destination = static_cast<Transform*>(array->data) + array->count;
    if (copies)
    {
        size_t remaining = copies;
        do
        {
            new (destination) Transform(*source);
            ++destination;
            --remaining;
        } while (remaining);
    }
    array->count += copies;
    return firstIndex;
}
}   // namespace f4m_14163c690

// @f4 0x14163c750
namespace f4m_14163c750 {
struct BShkNonTransformController;  // BShkNonTransformController

// BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>
struct BShkNonTransformControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BShkNonTransformControllerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BShkNonTransformController*));
}
}   // namespace f4m_14163c750

// @f4 0x14163c790
namespace f4m_14163c790 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t FUN_14163c790(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace f4m_14163c790

// @f4 0x14163c7d0
namespace f4m_14163c7d0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t FUN_14163c7d0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_14163c7d0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_14163c7d0

// @f4 0x14163c810
namespace f4m_14163c810 {
struct BShkbUtils_SavedLayerData;  // BShkbUtils::SavedLayerData
class ScrapHeap;

// BSTArray<BShkbUtils::SavedLayerData, BSScrapArrayAllocator>
struct BShkbUtils_SavedLayerDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BShkbUtils_SavedLayerDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BShkbUtils::SavedLayerData) */);
}
}   // namespace f4m_14163c810

// @f4 0x14163c850
namespace f4m_14163c850 {
struct BShkbUtils_SavedLookAtModifierBoneData;  // BShkbUtils::SavedLookAtModifierBoneData
class ScrapHeap;

// BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>
struct BShkbUtils_SavedLookAtModifierBoneDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BShkbUtils_SavedLookAtModifierBoneDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 252  /* sizeof(BShkbUtils::SavedLookAtModifierBoneData) */);
}
}   // namespace f4m_14163c850

// @f4 0x14163c890
namespace f4m_14163c890 {
struct BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_14163c890

// @f4 0x14163c8d0
namespace f4m_14163c8d0 {
struct BSResource_RHandleTypeBSResource_EntryBSAnimationDBDataBSResource_EntryDBTraitsBShkbHkxDB_DBTraitsBSResource_EntryDBBShkbHkxDB_DBTraits_CArgsBSResource_EntryDBBShkbHkxDB_DBTraits;  // BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTraits>>

// BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>
struct BSResource_RHandleTypeBSResource_EntryBSAnimationDBDataBSResource_EntryDBTraitsBShkbHkxDB_DBTraitsBSResource_EntryDBBShkbHkxDB_DBTraits_CArgsBSResource_EntryDBBShkbHkxDB_DBTraitsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSResource_RHandleTypeBSResource_EntryBSAnimationDBDataBSResource_EntryDBTraitsBShkbHkxDB_DBTraitsBSResource_EntryDBBShkbHkxDB_DBTraits_CArgsBSResource_EntryDBBShkbHkxDB_DBTraitsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTraits>>) */);
}
}   // namespace f4m_14163c8d0

// @f4 0x14163c910
namespace f4m_14163c910 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t FUN_14163c910(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace f4m_14163c910

// @f4 0x14163c950
namespace f4m_14163c950 {
// src: PC_PDB_2019 0x14163c950

extern uint32_t DAT_145b02f18;
extern void* (*DAT_142c175d0)(uint32_t tlsIndex);
extern uint8_t DAT_142dbf218;
extern uint8_t DAT_142c630d0;

struct CharacterState_14163c950
{
    uint8_t unk00[0x1e];
    uint8_t animated;
};

struct AnimationGraph_14163c950
{
    virtual void Release(int flags) = 0;

    long refCount;
    uint8_t unk0c[0x1fc];
    CharacterState_14163c950* character;
};

struct Transform_14163c950
{
    uint8_t unk00[0x30];
};

void FUN_14161cd70(AnimationGraph_14163c950* graph, const Transform_14163c950& transform);

struct ProfileEntry_14163c950
{
    void* marker;
    uint32_t timestamp;
    uint32_t unk0c;
};

struct ThreadLog_14163c950
{
    uint64_t unk00;
    ProfileEntry_14163c950* current;
    uint64_t unk10;
    ProfileEntry_14163c950* end;
};

static inline void PushProfileEntry_14163c950(ThreadLog_14163c950* log, void* marker)
{
    ProfileEntry_14163c950* entry = log->current;
    if (entry < log->end)
    {
        entry->marker = marker;
        uint32_t* ts = &entry->timestamp;
        *ts = static_cast<uint32_t>(__rdtsc());
        log->current = entry + 1;
    }
}

static inline void ReleaseGraph_14163c950(AnimationGraph_14163c950* graph)
{
    if (_InterlockedDecrement(&graph->refCount) == 0)
        graph->Release(1);
}

struct AnimationState_14163c950
{
    uint8_t unk00[0x10];
    uint32_t activeCount;
    AnimationGraph_14163c950* activeGraphs[1];
    uint8_t unk20[0xe8];
    BSTArrayHeapAllocator pendingGraphs;
    uint32_t pendingCount;
    uint8_t unk11c[0xc];
    Transform_14163c950* transforms;
    uint8_t unk130[8];
    uint32_t transformCount;
};

void FUN_14163c950(AnimationState_14163c950* state)
{
    ThreadLog_14163c950* log = static_cast<ThreadLog_14163c950*>(DAT_142c175d0(DAT_145b02f18));
    PushProfileEntry_14163c950(log, &DAT_142dbf218);

    uint32_t pendingCount = state->pendingCount;

    for (uint32_t index = 0; index < state->activeCount; ++index)
    {
        AnimationGraph_14163c950* graph = state->activeGraphs[index];
        FUN_14161cd70(graph, state->transforms[index]);
        graph->character->animated = 0;
        AnimationGraph_14163c950* stored = state->activeGraphs[index];
        if (stored != 0)
        {
            state->activeGraphs[index] = 0;
            ReleaseGraph_14163c950(stored);
        }
    }

    for (uint32_t index = 0; index < pendingCount; ++index)
    {
        AnimationGraph_14163c950* graph = static_cast<AnimationGraph_14163c950**>(state->pendingGraphs.data)[index];
        FUN_14161cd70(graph, state->transforms[state->activeCount + index]);
        graph->character->animated = 0;
    }

    (&state->activeCount)[0] = 0;

    if (state->pendingGraphs.data != 0)
    {
        AnimationGraph_14163c950** slots = static_cast<AnimationGraph_14163c950**>(state->pendingGraphs.data);
        uint32_t count = state->pendingCount;
        if (count != 0)
        {
            for (size_t remaining = count; remaining != 0; --remaining)
            {
                AnimationGraph_14163c950* graph = *slots;
                if (graph != 0)
                    ReleaseGraph_14163c950(graph);
                ++slots;
            }
        }
        state->pendingGraphs.Deallocate();
        state->pendingCount = 0;
    }

    if (state->transforms != 0)
        state->transformCount = 0;

    PushProfileEntry_14163c950(log, &DAT_142c630d0);
}
}   // namespace f4m_14163c950

// @f4 0x14163cb10
namespace f4m_14163cb10 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  void timer(const char *name) throw() {
    if (m_end < m_capacityMinus16) {
      TimerCommand *entry = m_end;
      entry->name = name;
      entry->ticks = static_cast<unsigned>(__rdtsc());
      m_end = entry + 1;
    }
  }
  static hkMonitorStream &getInstance() throw() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }
};

extern const char DAT_142dbf1d0[];
extern const hkVector4f DAT_143828650, DAT_143828480;
class BShkbAnimationGraph {
public:
  struct DeferredMove {
    hkVector4f translation, rotation, scale;
  };
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  unsigned AddN(const T &, unsigned);
  T *begin() { return static_cast<T *>(data); }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
namespace {
class hkBSFinishGraphPhysicsUpdateTask : public hkReferencedObject {
  BShkbAnimationGraph *m_graph;
  BShkbAnimationGraph::DeferredMove *m_move;

public:
  hkBSFinishGraphPhysicsUpdateTask(BShkbAnimationGraph *graph,
                                   BShkbAnimationGraph::DeferredMove *move)
      : m_graph(graph), m_move(move) {}
  virtual void process();
};
} // namespace
struct hkTaskGraph {
  struct Task {
    hkRefPtr<hkReferencedObject> m_task;
    int m_multiplicity;
  };
  hkArray<Task> m_tasks;
};
class GraphPhysicsStepListener {
  void *m_world;
  unsigned m_numGraphs;
  BShkbAnimationGraph *m_graphs[30];
  BSTArray<BShkbAnimationGraph *, BSTArrayHeapAllocator> m_otherGraphs;
  void *m_graphState;
  BSTArray<BShkbAnimationGraph::DeferredMove, BSTArrayHeapAllocator>
      m_deferredMoves;

public:
  virtual void AfterWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
};
// src: PC_PDB_2019 0x14163cb10
void GraphPhysicsStepListener::AfterWholePhysicsUpdate_GenerateGraphImpl(
    int aiNumThreads, hkTaskGraph *apTaskGraphOut) {
  hkMonitorStream &stream = hkMonitorStream::getInstance();
  stream.timer(DAT_142dbf1d0);
  unsigned count = m_otherGraphs.size;
  BShkbAnimationGraph::DeferredMove identityMove;
  identityMove.translation.setZero();
  identityMove.rotation = DAT_143828650;
  identityMove.scale = DAT_143828480;
  m_deferredMoves.AddN(identityMove, m_numGraphs + count);
  for (unsigned i = 0; i < m_numGraphs; ++i) {
    hkReferencedObject *task = new hkBSFinishGraphPhysicsUpdateTask(
        m_graphs[i], m_deferredMoves.begin() + i);
    hkTaskGraph::Task &info = apTaskGraphOut->m_tasks.expandOne();
    info.m_task.setAndDontIncrementRefCount(task);
    info.m_multiplicity = 1;
  }
  for (unsigned i = 0; i < count; ++i) {
    hkReferencedObject *task = new hkBSFinishGraphPhysicsUpdateTask(
        m_otherGraphs[i], &m_deferredMoves[m_numGraphs + i]);
    hkTaskGraph::Task &info = apTaskGraphOut->m_tasks.expandOne();
    info.m_task.setAndDontIncrementRefCount(task);
    info.m_multiplicity = 1;
  }
  stream.timer(DAT_142c630d0);
}
}   // namespace f4m_14163cb10
