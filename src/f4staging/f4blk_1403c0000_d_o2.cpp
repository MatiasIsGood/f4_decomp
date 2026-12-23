// src/f4staging/f4blk_1403c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x1403cd030
namespace f4m_1403cd030 {
void* FUN_14012ad40();
void FUN_1401b9080(void*, void*);

uint32_t FUN_1403cd030(void*, void* object)
{
    FUN_1401b9080(FUN_14012ad40(), object);
    return 1;
}
}   // namespace f4m_1403cd030

// @f4 0x1403cd060
namespace f4m_1403cd060 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* FUN_141cade40(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* FUN_1403cd060()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_141cade40(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403cd060

// @f4 0x1403cd0c0
namespace f4m_1403cd0c0 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* FUN_141cade40(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* FUN_1403cd0c0()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_141cade40(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403cd0c0

// @f4 0x1403cd180
namespace f4m_1403cd180 {
// The reference-counted value that is installed.  src: reasoned name
struct RefValue
{
    void* m_pVtable;           // +0x00
    char pad08[0x20];
    volatile long m_refCount;  // +0x28
};

// The owner of the slot.  src: reasoned name
struct SlotOwner
{
    char pad0[0x38];
    int m_iField38;  // +0x38
};

RefValue** FUN_1403dd520(SlotOwner* aOwner, RefValue* aValue);

// Installs the value in the owner's slot.  src: reasoned name
int FUN_1403cd180(SlotOwner* self, RefValue* aValue)
{
    RefValue** slot = FUN_1403dd520(self, aValue);
    if (slot)
    {
        *slot = aValue;
        if (aValue)
            _InterlockedIncrement(&aValue->m_refCount);
    }
    return self->m_iField38 - 1;
}
}   // namespace f4m_1403cd180

// @f4 0x1403cd1c0
namespace f4m_1403cd1c0 {
extern "C" void* FUN_1403dd5b0(void* self);

struct FUN_14029e400_Struct {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct FUN_14029e400_Ref {
    void* unk00;
    volatile long refCount;
};

extern "C" uint32_t FUN_1403cd1c0(FUN_14029e400_Struct* self, void* value)
{
    void** slot = reinterpret_cast<void**>(FUN_1403dd5b0(self));
    if (slot != nullptr) {
        *slot = value;
        if (value != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<FUN_14029e400_Ref*>(value)->refCount);
        }
    }
    return self->unk38 - 1;
}
}   // namespace f4m_1403cd1c0

// @f4 0x1403cd200
namespace f4m_1403cd200 {
extern "C" void* FUN_1403dd640(void* self);

struct FUN_14029e400_Struct {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct FUN_14029e400_Ref {
    void* unk00;
    volatile long refCount;
};

extern "C" uint32_t FUN_1403cd200(FUN_14029e400_Struct* self, void* value)
{
    void** slot = reinterpret_cast<void**>(FUN_1403dd640(self));
    if (slot != nullptr) {
        *slot = value;
        if (value != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<FUN_14029e400_Ref*>(value)->refCount);
        }
    }
    return self->unk38 - 1;
}
}   // namespace f4m_1403cd200

// @f4 0x1403cd240
namespace f4m_1403cd240 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_1403cd240(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1403cd240

// @f4 0x1403cd2b0
namespace f4m_1403cd2b0 {
uint64_t FUN_1403dd760();
struct InterlockedWord4At28 {
    uint8_t precedingFields[40];
    volatile long value;
};

uint32_t FUN_1403cd2b0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult161 = FUN_1403dd760();
    if (!(callResult161 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult161) = arg2;
        if (!(arg2 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At28*>(arg2)->value);
        }
    }
    const uint32_t value381 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value381 - 1);
}
}   // namespace f4m_1403cd2b0

// @f4 0x1403cd2f0
namespace f4m_1403cd2f0 {
// addr: 0x140354cd0
// src: RTTI BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable, reasoned from disassembly

class BSScrapArrayAllocator;

struct BSHandleRefObject140354cd0
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;  // 0x08
};

struct TESForm140354cd0
{
    virtual void slot0();
    unsigned char pad08[0x18];
};

struct Projectile140354cd0 : public TESForm140354cd0, public BSHandleRefObject140354cd0
{
};

struct ProjectileSmartPtr140354cd0
{
    Projectile140354cd0* m_pObject;
};

struct ProjectileArray140354cd0
{
    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;             // 0x14
    BSTArrayBase base;          // 0x18
};

// BSTArray<NiPointer<Projectile>,BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<...> >
uint32_t FUN_1403cd2f0(ProjectileArray140354cd0* arr, ProjectileSmartPtr140354cd0* item)
{
    uint32_t capacity = arr->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(arr));
    uint32_t index = arr->base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        Projectile140354cd0* tmp = item->m_pObject;
        if (tmp)
            _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSHandleRefObject140354cd0*>(tmp)->m_uiRefCount));
        Projectile140354cd0** element = reinterpret_cast<Projectile140354cd0**>(arr->data) + index;
        if (element)
        {
            *element = tmp;
            if (tmp)
                _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSHandleRefObject140354cd0*>(tmp)->m_uiRefCount));
            *element = tmp;
        }
        if (tmp)
        {
            BSHandleRefObject140354cd0* ref = tmp;
            if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->m_uiRefCount)) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    if (item->m_pObject)
    {
        BSHandleRefObject140354cd0* ref = item->m_pObject;
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->m_uiRefCount)) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return index;
}
}   // namespace f4m_1403cd2f0

// @f4 0x1403cd480
namespace f4m_1403cd480 {
struct RefCount_1403cd480 {
    void** methods;
    volatile long references;

    void Release() {
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0) {
            typedef void (*Destroy)(void*);
            reinterpret_cast<Destroy>(methods[1])(this);
        }
    }
};

struct Ref_1403cd480 {
    char pad[0x20];
    RefCount_1403cd480 count;

    void AddRef() { _InterlockedIncrement(&count.references); }
    void Release() { count.Release(); }
};

class BSScrapArrayAllocator
{
public:
    void* heap;
    Ref_1403cd480** data;
    uint32_t capacity;
};

class ScrapArray_1403cd480 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;
};

struct RefPtr_1403cd480 { Ref_1403cd480* p; };

uint32_t FUN_1403cd480(ScrapArray_1403cd480* array, RefPtr_1403cd480* item)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        Ref_1403cd480* p = item->p;
        if (p)
            p->AddRef();
        Ref_1403cd480** slot = &array->data[index];
        if (slot)
            *slot = p;
        if (p)
            p->Release();
    }
    if (item->p)
        item->p->Release();
    return index;
}
}   // namespace f4m_1403cd480

// @f4 0x1403cd540
namespace f4m_1403cd540 {
extern "C" void* FUN_14024b470(void* self);

struct Cls_1403cd540 {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct RefCounted_1403cd540 {
    void* vtable;
    volatile long refCount;
};

extern "C" uint32_t FUN_1403cd540(Cls_1403cd540* self, void** out)
{
    void* rax = FUN_14024b470(self);
    if (rax != nullptr) {
        *static_cast<void**>(rax) = *out;
    }
    uint32_t ebx = self->unk38 - 1;
    RefCounted_1403cd540* rcx = static_cast<RefCounted_1403cd540*>(*out);
    if (rcx != nullptr) {
        rcx = reinterpret_cast<RefCounted_1403cd540*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long edx = _InterlockedExchangeAdd(&rcx->refCount, -1);
        if (((edx - 1) & 0x3ff) == 0) {
            void** vt = static_cast<void**>(rcx->vtable);
            typedef void (*Fn)(RefCounted_1403cd540*);
            Fn fn = reinterpret_cast<Fn>(vt[1]);
            fn(rcx);
        }
    }
    return ebx;
}
}   // namespace f4m_1403cd540

// @f4 0x1403cd600
namespace f4m_1403cd600 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1403cd600: hash a 64-bit value with the supplied seed.
uint32_t FUN_1403cd600(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1403cd600

// @f4 0x1403cd620
namespace f4m_1403cd620 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t FUN_1403cd620(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1403cd620

// @f4 0x1403cd640
namespace f4m_1403cd640 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1403cd640: hash a 64-bit value with the supplied seed.
uint32_t FUN_1403cd640(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1403cd640

// @f4 0x1403cd660
namespace f4m_1403cd660 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1403cd660(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1403cd660

// @f4 0x1403cd680
namespace f4m_1403cd680 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1403cd680: hash a 64-bit value with the supplied seed.
uint32_t FUN_1403cd680(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1403cd680

// @f4 0x1403cd6a0
namespace f4m_1403cd6a0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1403cd6a0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1403cd6a0

// @f4 0x1403cd6c0
namespace f4m_1403cd6c0 {
extern void FUN_1403cd720(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1403cd6c0(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_1403cd720(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0xa0);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1403cd6c0

// @f4 0x1403cd720
namespace f4m_1403cd720 {
struct Node_1403cd720 {
    uint8_t unk00[0xa0];
    union {
        Node_1403cd720* children[11];
        Node_1403cd720* next;
    };
    uint32_t count;
};

struct Tree_1403cd720;
extern "C" void FUN_141b138c0(Tree_1403cd720* self, void* node);

struct Tree_1403cd720 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1403cd720* root;
    Node_1403cd720* freeList;

    void FUN_1403cd720(Node_1403cd720*& nodeRef, void* scratch, bool releaseMem);
};

void Tree_1403cd720::FUN_1403cd720(Node_1403cd720*& nodeRef, void* scratch, bool releaseMem) {
    Node_1403cd720* node = nodeRef;
    if (node != nullptr) {
        uint32_t n = node->count;
        if (n != 0) {
            Node_1403cd720** p = node->children;
            do {
                FUN_1403cd720(*p, scratch, releaseMem);
                ++p;
            } while (--n != 0);
            FUN_1403cd720(*p, scratch, releaseMem);
        }
        if (releaseMem) {
            FUN_141b138c0(this, node);
            cap -= 10;
            nodeRef = nullptr;
            return;
        }
        node->next = freeList;
        node->count = 0;
        freeList = node;
        nodeRef = nullptr;
        return;
    }
    nodeRef = nullptr;
}
}   // namespace f4m_1403cd720

// @f4 0x1403cd910
namespace f4m_1403cd910 {
extern "C" int FUN_1403c9b10(void* ctx, uint64_t* item, bool* removeFlag);

struct UInt64Array_1403cd910 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint64_t* Data() const { return static_cast<uint64_t*>(data); }

    uint64_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint64_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint64_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint64_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt64EndIter_1403cd910 {
    uint64_t* ptr;
    UInt64EndIter_1403cd910(const UInt64Array_1403cd910* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt64EndIter_1403cd910() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt64Array_1403cd910::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint64_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt64EndIter_1403cd910(this).ptr && result == 1) {
        removeItem = false;
        result = FUN_1403c9b10(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1403cd910

// @f4 0x1403cda80
namespace f4m_1403cda80 {
extern "C" int FUN_1403c9db0(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_1403cda80 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_1403cda80 {
    uint32_t* ptr;
    UInt32EndIter_1403cda80(const UInt32Array_1403cda80* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_1403cda80() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array_1403cda80::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_1403cda80(this).ptr && result == 1) {
        removeItem = false;
        result = FUN_1403c9db0(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1403cda80

// @f4 0x1403cdbf0
namespace f4m_1403cdbf0 {
// src: PC_PDB_2019 0x1403cdbf0
struct RunAnimationsParams;
class TESObjectREFR;

// src: PC_PDB_2019 0x1403c7e30
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    BSUntypedPointerHandle(uint32_t handleValue) : value(0) { value = handleValue; }
    ~BSUntypedPointerHandle() { value = 0; }

    uint32_t value;
};

template <class Object, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle.value) {}
    Handle handle;
};

namespace CELLJobs {
int QueueRef(BSPointerHandle<TESObjectREFR> ref, const RunAnimationsParams& params);  // src: PC_PDB_2019 0x1403c7e30
}

class NiRTTI;
extern "C" const NiRTTI DAT_1458d4be0;

// src: reasoned names for the fields read when selecting and retrieving the animation controller.
class NiTimeController {
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;

public:
    void* animationData;
};

class NiObjectNET {
public:
    NiTimeController* GetController(const NiRTTI* type) const;  // src: PC_PDB_2019 0x141b97e00
};

struct RefAnimationState {
    uint64_t : 64, : 64, : 64, : 64;

    uint16_t flags;

    bool UsesSceneController() const { return ((flags >> 13) & 1) == 1; }
};

class TESObjectREFR {
    typedef NiObjectNET* (*Get3DFunction)(const TESObjectREFR*);

    const void* const* virtualFunctions;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64;

public:
    uint64_t : 64;
    RefAnimationState* animationState;

    NiObjectNET* Get3D() const {
        return reinterpret_cast<Get3DFunction>(virtualFunctions[140])(this);
    }
};

// src: PC_PDB_2019 0x1403cdbf0 (local type and array allocator).
struct AttachedRefData {
    struct AnimationJob {
        BSPointerHandle<TESObjectREFR> ref;
        int queueIndex;
    };

    AnimationJob* job;
    union {
        TESObjectREFR* ref;
        void* animationData;
    };
};

struct SelectAnimationJob {
    const RunAnimationsParams& params;

    bool operator()(AttachedRefData& entry) const {
        TESObjectREFR* ref = entry.ref;
        RefAnimationState* state = ref->animationState;
        const bool useSceneController = state ? state->UsesSceneController() : false;
        if (useSceneController) {
            NiTimeController* controller = ref->Get3D()->GetController(&DAT_1458d4be0);
            if (controller) {
                entry.animationData = controller->animationData;
                return false;
            }
        } else {
            entry.job->queueIndex = CELLJobs::QueueRef(entry.job->ref, params);
        }

        return true;
    }
};

class BSScrapArrayAllocator {
    class ScrapHeap* heap;

protected:
    AttachedRefData* data;

private:
    uint32_t capacity;
};

class BSTArrayIterator {
public:
    BSTArrayIterator(AttachedRefData* item = nullptr) : item(item) {}
    BSTArrayIterator(AttachedRefData* const& items, uint32_t count, uint32_t index)
        : item(count == 0 ? nullptr : items + index) {}

    ~BSTArrayIterator() {}

    bool operator!=(BSTArrayIterator other) const { return item != other.item; }
    AttachedRefData& operator*() const { return *item; }
    BSTArrayIterator& operator++() {
        ++item;
        return *this;
    }

    AttachedRefData* item;
};

class AttachedRefArray : BSScrapArrayAllocator, BSTArrayBase {
    AttachedRefData* FirstItem() const {
        return size == 0 ? nullptr : data;
    }

    bool HasMoreBefore(const BSTArrayIterator& pos, uint32_t stopIndex) const {
        return pos != (stopIndex <= size ? BSTArrayIterator(data, size, stopIndex).item : nullptr);
    }

public:
    void FUN_1403cdbf0(const SelectAnimationJob& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x1403cdbf0
void AttachedRefArray::FUN_1403cdbf0(const SelectAnimationJob& aFunctor, bool abRemoveFast) {
    BSTArrayIterator pos(FirstItem());
    while (HasMoreBefore(pos, size)) {
        if (!aFunctor(*pos)) {
            ++pos;
            continue;
        }

        AttachedRefData* items = data;
        const uint32_t index = static_cast<uint32_t>(pos.item - items);
        if (abRemoveFast) {
            const uint32_t tailCount = size - index - 1;
            const uint32_t moveCount = tailCount < 1 ? tailCount : 1;
            MoveItems(items, index, size - moveCount, moveCount, sizeof(AttachedRefData));
            if (--size == 0) {
                pos.item = nullptr;
                continue;
            }
        } else if (size == 1) {
            if (items) {
                size = 0;
                pos.item = nullptr;
                continue;
            }
        } else {
            MoveItems(items, index, index + 1, size - index - 1, sizeof(AttachedRefData));
            --size;
        }
        if (!abRemoveFast && size == 0) {
            pos.item = nullptr;
            continue;
        }
        pos.item = data + index;
    }
}
}   // namespace f4m_1403cdbf0

// @f4 0x1403cdd90
namespace f4m_1403cdd90 {
extern "C" int FUN_1403c9730(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_1403cdd90 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_1403cdd90 {
    uint32_t* ptr;
    UInt32EndIter_1403cdd90(const UInt32Array_1403cdd90* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_1403cdd90() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array_1403cdd90::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_1403cdd90(this).ptr && result == 1) {
        removeItem = false;
        result = FUN_1403c9730(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1403cdd90

// @f4 0x1403cdf00
namespace f4m_1403cdf00 {
struct RefObj_1403cdf00 {
    virtual ~RefObj_1403cdf00();
    volatile long refCount;
};

struct SmartPtr_1403cdf00 {
    RefObj_1403cdf00* ptr;
    __forceinline ~SmartPtr_1403cdf00() {
        RefObj_1403cdf00* p = ptr;
        if (p && (_InterlockedExchangeAdd(&p->refCount, -1) - 1) == 0) {
            delete p;
        }
    }
};

struct ScatterEntry_1403cdf00 {
    SmartPtr_1403cdf00 key;
    ScatterEntry_1403cdf00* next;
    __forceinline ~ScatterEntry_1403cdf00() { next = 0; }
};

struct AlwaysMatch_1403cdf00 {};

struct ScatterTable_1403cdf00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403cdf00* sentinel;
    bool ConditionalRemoveAt(ScatterEntry_1403cdf00* entries, uint32_t hash, const SmartPtr_1403cdf00* key, AlwaysMatch_1403cdf00* pred);
};

// src: PC_PDB_2019 0x1403cdf00
bool ScatterTable_1403cdf00::ConditionalRemoveAt(ScatterEntry_1403cdf00* entries, uint32_t hash, const SmartPtr_1403cdf00* key, AlwaysMatch_1403cdf00* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1403cdf00* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1403cdf00* prev = 0;
            do {
                if (cur->key.ptr == key->ptr) {
                    ScatterEntry_1403cdf00* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) prev->next = sentinel;
                        cur->~ScatterEntry_1403cdf00();
                    } else {
                        cur->~ScatterEntry_1403cdf00();
                        memcpy_s(cur, sizeof(ScatterEntry_1403cdf00), next, sizeof(ScatterEntry_1403cdf00));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1403cdf00
