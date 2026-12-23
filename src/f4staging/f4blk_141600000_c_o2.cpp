// src/f4staging/f4blk_141600000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x14160c050
namespace f4m_14160c050 {
extern void FUN_1400390c0(void* elem);
extern void FUN_141b114b0(void* self);
extern void FUN_141b10fc0(void* base);

void FUN_14160c050(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_1400390c0(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        FUN_141b114b0(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    FUN_141b10fc0(base + 0x18);
}
}   // namespace f4m_14160c050

// @f4 0x14160c0b0
namespace f4m_14160c0b0 {
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b114b0(uint64_t);
extern void FUN_141b41e60(uint64_t);

void FUN_14160c0b0(int64_t argument1)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(argument1 + 8);
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        FUN_141b41e60((uint64_t)(value1 + 8));
        FUN_141b41e60((uint64_t)(value1));
        value1 = value1 + 0x10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b114b0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace f4m_14160c0b0

// @f4 0x14160c120
namespace f4m_14160c120 {
extern void FUN_1400390c0(void* elem);
extern void FUN_141b114b0(void* self);
extern void FUN_141b10fc0(void* base);

void FUN_14160c120(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_1400390c0(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        FUN_141b114b0(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    FUN_141b10fc0(base + 0x18);
}
}   // namespace f4m_14160c120

// @f4 0x14160c180
namespace f4m_14160c180 {
class RefCounted {
public:
    virtual void DeleteThis(int32_t flags);  // vtable slot 0

    long m_count;  // +0x08
};
struct SmallArray {
    uint32_t m_flags;   // +0x00
    uint32_t m_pad04;
    union {
        void* m_pData;     // +0x08 (heap block when not inline)
        void* m_inline[1]; // +0x08 (inline element)
    };
    uint32_t m_size;    // +0x10

    // Returns the element block, inline or heap.  src: reasoned name
    inline void** GetData()
    {
        return (m_flags >> 31) != 0 ? (void**)&m_pData : (void**)m_pData;
    }
};
// Releases the array's backing storage.  src: reasoned name
extern "C" void FUN_141b11be0(void* array);
// The shared array base teardown.  src: reasoned name
extern "C" void FUN_141b10fc0(void* base);

// Drops the elements' references and tears down the array.  src: reasoned name
void DestroySmallArray(SmallArray* self)
{
    void** data = self->GetData();
    if (data != NULL) {
        uint32_t count = self->m_size;
        void** element = self->GetData();
        if (count != 0) {
            size_t remaining = count;
            do {
                RefCounted* ref = (RefCounted*)*element;
                if (ref != NULL && _InterlockedDecrement(&ref->m_count) == 0)
                    ref->DeleteThis(1);
                ++element;
            } while (--remaining);
        }
        FUN_141b11be0(self);
        self->m_size = 0;
    }
    FUN_141b10fc0(&self->m_size);
}
}   // namespace f4m_14160c180

// @f4 0x14160c210
namespace f4m_14160c210 {
typedef uint64_t code_t(...);


void FUN_141b10fc0(uint64_t);
void FUN_141b111f0(uint64_t) throw();
void FUN_141b11250(uint64_t);

void FUN_14160c210(uint64_t *a1)
{
  int * __restrict pi1;
  uint64_t *pu3;
  uint64_t *pu2;
  uint64_t u4;
  
  pu3 = (uint64_t *)*a1;
  if (pu3 != (uint64_t *)0x0) {
    if (*(uint32_t *)(0x2 + a1) != 0) {
      u4 = (uint64_t)*(uint32_t *)(a1 + 2);
      do {
        *pu3 = *pu3 & 0xfffffffffffffffe;
        pu2 = (uint64_t *)*pu3;
        if (*pu3 != 0) {
          pi1 = (int *)(pu2 + 1); if (_InterlockedDecrement((long *)pi1) == 0) {
            (**(code_t **)*pu2)(pu2,1);
          }
        }
        u4 = u4 - 1;
        pu3 = pu3 + 1;
      } while (u4);
    }
    FUN_141b111f0((uint64_t)(a1));
    *(uint32_t *)(a1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(a1 + 2));
  FUN_141b11250((uint64_t)(a1));
  return;
}
}   // namespace f4m_14160c210

// @f4 0x14160c310
namespace f4m_14160c310 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry_14160c310 {
    BSFixedString key;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void FUN_14160d3b0(Entry_14160c310* entry, uint64_t* out);

struct Map_14160c310 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[25];
    Entry_14160c310* items;

    void FUN_14160c310();
};

void Map_14160c310::FUN_14160c310() {
    Entry_14160c310* cur = items;
    if (cur != nullptr) {
        uint32_t n = count;
        if (n != 0) {
            do {
                --n;
                if (cur->ptr10 != nullptr) {
                    FUN_14160d3b0(cur, &cur->unk08);
                    cur->ptr10 = nullptr;
                    cur->key.~BSFixedString();
                }
                ++cur;
            } while (n != 0);
        }
        count = 0;
        unk08 = 0;
        items = nullptr;
        unk0c = 0;
    } else {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace f4m_14160c310

// @f4 0x14160c420
namespace f4m_14160c420 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14160c420 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14160c420 {
    RefCounted14160c420* object;

    SmartPointer14160c420* FUN_14160c420(const SmartPointer14160c420& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14160c420* SmartPointer14160c420::FUN_14160c420(const SmartPointer14160c420& other)
{
    RefCounted14160c420* newObject = other.object;
    RefCounted14160c420* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14160c420

// @f4 0x14160c610
namespace f4m_14160c610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1400390c0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14160c610(void* apArg1, int apArg2)
{
    FUN_1400390c0(apArg1, apArg2);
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
}   // namespace f4m_14160c610

// @f4 0x14160c670
namespace f4m_14160c670 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14160c670(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_14160c670

// @f4 0x14160c6d0
namespace f4m_14160c6d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141607c90(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14160c6d0(void* apArg1, int apArg2)
{
    FUN_141607c90(apArg1, apArg2);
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
}   // namespace f4m_14160c6d0

// @f4 0x14160c730
namespace f4m_14160c730 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_14160c730)(void*, int);

struct RefCounted_14160c730 {
    void** vtable;
    volatile long refCount;
};

extern "C" void* FUN_14160c730(uint64_t* self, int flags)
{
    *self &= 0xFFFFFFFFFFFFFFFEULL;
    RefCounted_14160c730* obj = reinterpret_cast<RefCounted_14160c730*>(*self);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR_14160c730 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_14160c730>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14160c730

// @f4 0x14160c7c0
namespace f4m_14160c7c0 {
// The engine's fixed string; only its copy constructor is needed here.
// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& rhs) throw();

    void* m_pData;  // 0x00
};

// The element stored in the array.  src: reasoned name
struct NamePair
{
    BSFixedString m_kFirst;   // 0x00
    BSFixedString m_kSecond;  // 0x08
};

// The scrap-backed allocator embedded in the array.  src: reasoned name
struct ScrapAllocator
{
    void* m_pHeap;        // 0x00
    void* m_pData;        // 0x08
    uint32_t m_uCapacity; // 0x10
};

// The array itself: allocator followed by the element count.  src: reasoned name
struct NamePairArray
{
    ScrapAllocator m_kAllocator;  // 0x00
    BSTArrayBase m_kBase;         // 0x18
};

// The stack functor used for one insertion.  src: reasoned name
struct ScrapFunctor
{
    void* m_pVtable;      // 0x00
    ScrapAllocator* m_pAllocator;  // 0x08
};

extern "C" char DAT_142c49db8[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern "C" char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vtable

// src: reasoned name — appends a copy of the pair to the array.
uint32_t FUN_14160c7c0(NamePairArray* self, const NamePair* value)
{
    uint32_t capacity = self->m_kAllocator.m_uCapacity;

    ScrapFunctor functor;
    functor.m_pAllocator = &self->m_kAllocator;
    functor.m_pVtable = DAT_142c49db8;

    uint32_t index = self->m_kBase.AddUninitialized(
        *(BSTArrayBase::IAllocatorFunctor*)&functor, capacity, sizeof(NamePair));

    functor.m_pVtable = DAT_142c496c8;

    if (index != 0xffffffffu)
    {
        NamePair* element = (NamePair*)((char*)self->m_kAllocator.m_pData + index * sizeof(NamePair));
        if (element)
            new (element) NamePair(*value);
    }

    return index;
}
}   // namespace f4m_14160c7c0

// @f4 0x14160c870
namespace f4m_14160c870 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14160c870Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pair of strings.
struct Unknown14160c870Item {
    BSFixedString unk00;
    BSFixedString unk08;
};

static const uint32_t kUnknown14160c870ItemSize = 16;

// A BSTArray of string pairs on the heap allocator.
class Unknown14160c870Array {
public:
    Unknown14160c870Item* Data() const { return static_cast<Unknown14160c870Item*>(allocator.data); }

    uint32_t Push(const Unknown14160c870Item& item);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of the item and returns its index, or -1 when the array could not grow.
uint32_t Unknown14160c870Array::Push(const Unknown14160c870Item& item)
{
    Unknown14160c870Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown14160c870ItemSize);
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (&Data()[index]) Unknown14160c870Item(item);
    }
    return index;
}
}   // namespace f4m_14160c870

// @f4 0x14160c920
namespace f4m_14160c920 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// An object with an intrusive reference count at +8.
struct RefCountedEntry8 {
    void* m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer8 {
    RefCountedEntry8* m_object;

    EntryPointer8(const EntryPointer8& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A scrap array of smart pointers.
struct EntryPointerScrapArray_14160c920 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t FUN_14160c920(const EntryPointer8& a_item);
};

// Appends a copy of a_item; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t EntryPointerScrapArray_14160c920::FUN_14160c920(const EntryPointer8& a_item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(EntryPointer8));
    if (index != 0xFFFFFFFF)
        new (&static_cast<EntryPointer8*>(data)[index]) EntryPointer8(a_item);
    return index;
}
}   // namespace f4m_14160c920

// @f4 0x14160c990
namespace f4m_14160c990 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_14160c990(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_14160c990

// @f4 0x14160ca00
namespace f4m_14160ca00 {
// The heap block of a small array: up to N bytes are kept inside the object (the top bit of the capacity word says so),
// more go to the heap.  src: RTTI (class key and size from BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char inlineData[N];
    } data;
};

// An object with an intrusive reference count at +8.
struct RefCountedEntry8 {
    void* m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer8 {
    RefCountedEntry8* m_object;

    EntryPointer8(const EntryPointer8& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A small array of smart pointers (8 bytes inside the object).
struct EntryPointerSmallArray_14160ca00 : BSTSmallArrayHeapAllocator<8> {
    BSTArrayBase base;

    uint32_t FUN_14160ca00(const EntryPointer8& a_item);
};

// Appends a copy of a_item; returns its index, or -1 when the array could not grow.
uint32_t EntryPointerSmallArray_14160ca00::FUN_14160ca00(const EntryPointer8& a_item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(EntryPointer8));
    if (index != 0xFFFFFFFF) {
        EntryPointer8* items = local ? reinterpret_cast<EntryPointer8*>(data.inlineData) : static_cast<EntryPointer8*>(data.heap);
        new (&items[index]) EntryPointer8(a_item);
    }
    return index;
}
}   // namespace f4m_14160ca00

// @f4 0x14160ca80
namespace f4m_14160ca80 {
class BGSKeyword;
class ScrapHeap;

// BSTTuple<BGSKeyword*, uint>
struct BSTTupleBGSKeywordUint {
    BGSKeyword* first;   // 0x00
    uint32_t second;     // 0x08
};

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
};

// Makes room for one more item at the end, growing the block when needed;
// returns its index, or -1.
uint32_t FUN_14160ca80(BSTTupleBGSKeywordUintArrayScrap* array)
{
    uint32_t currentCapacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    return array->AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordUint));
}
}   // namespace f4m_14160ca80

// @f4 0x14160cac0
namespace f4m_14160cac0 {
// Small inline storage for seven pointers followed by the growable array.  // src: RTTI
template <int N>
class BSTSmallArrayHeapAllocator {
public:
    void* data[N - 1];
    uint32_t capacity;
};

struct SmallPtrArray {
    uint32_t count;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    BSTArrayBase items;
};

// Appends one uninitialized slot to the small array.  // src: RTTI
uint32_t FUN_14160cac0(SmallPtrArray* self)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > alloc(
        reinterpret_cast<BSTSmallArrayHeapAllocator<8>*>(self));
    return self->items.AddUninitialized(alloc, self->count & ~(1u << 31), 8);
}
}   // namespace f4m_14160cac0

// @f4 0x14160cb00
namespace f4m_14160cb00 {
struct BSAnimationGraphManager_DependentManagerSmartPtr;  // BSAnimationGraphManager::DependentManagerSmartPtr

// BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>
struct BSAnimationGraphManager_DependentManagerSmartPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSAnimationGraphManager_DependentManagerSmartPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSAnimationGraphManager::DependentManagerSmartPtr) */);
}
}   // namespace f4m_14160cb00

// @f4 0x14160cb40
namespace f4m_14160cb40 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_14160cb40(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_14160cb40

// @f4 0x14160cbc0
namespace f4m_14160cbc0 {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSActiveGraphIfInactiveEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14160cbc0

// @f4 0x14160cbf0
namespace f4m_14160cbf0 {
void FUN_141b41e60(uint64_t);
void FUN_141b114b0(uint64_t);

void FUN_14160cbf0(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *(int64_t *)(argument1 + 8);
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        FUN_141b41e60((uint64_t)(value1 + 8));
        FUN_141b41e60((uint64_t)(value1));
        value1 = value1 + 0x10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b114b0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_14160cbf0

// @f4 0x14160cc70
namespace f4m_14160cc70 {
extern "C" void FUN_1400390c0(void*);
extern "C" void FUN_141b114b0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_14160cc70(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_1400390c0(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b114b0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_14160cc70

// @f4 0x14160cce0
namespace f4m_14160cce0 {
// A reference-counted object.  src: modding community (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// A counted pointer whose release deletes the object.
struct RefPtr {
    ~RefPtr() {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    NiRefObject* object;
};

struct RefPtrArray;
void FUN_141b11be0(RefPtrArray* array);

// A BSTSmallArray<RefPtr, 1>.  src: modding community (BSTSmallArray)
struct RefPtrArray {
    RefPtr* GetData() { return (capacity >> 31) ? reinterpret_cast<RefPtr*>(&local) : static_cast<RefPtr*>(heap); }

    void FUN_14160cce0(bool freeMemory);

    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        NiRefObject* local;
    };
    uint32_t size;
};

// Releases every pointer, optionally frees the block, and empties the array.
void RefPtrArray::FUN_14160cce0(bool freeMemory) {
    if (GetData()) {
        uint32_t count = size;
        RefPtr* entry = GetData();
        if (count) {
            size_t remaining = count;
            do {
                entry->~RefPtr();
                ++entry;
            } while (--remaining);
        }
        if (freeMemory) {
            FUN_141b11be0(this);
        }
        size = 0;
    }
}
}   // namespace f4m_14160cce0

// @f4 0x14160cd70
namespace f4m_14160cd70 {
// src: reasoned name (BSTArray<T>::Clear(bool freeMemory) shape): releases every tagged smart pointer in the array
// (low bit = tag, cleared first), optionally frees the block, and empties it.

class TaggedObject14160cd70
{
public:
    virtual ~TaggedObject14160cd70();

    volatile long refCount;   // 08
};

// A smart pointer whose low bit carries a flag.
struct TaggedPtr14160cd70
{
    ~TaggedPtr14160cd70()
    {
        bits &= ~(uintptr_t)1;
        TaggedObject14160cd70* object = (TaggedObject14160cd70*)bits;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    uintptr_t bits;
};

class TaggedPtrArray14160cd70 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

void TaggedPtrArray14160cd70::Clear(bool freeMemory)
{
    TaggedPtr14160cd70* items = (TaggedPtr14160cd70*)data;
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items->~TaggedPtr14160cd70();
            ++items;
        }
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_14160cd70

// @f4 0x14160cdf0
namespace f4m_14160cdf0 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

class BSFixedString;
struct BSTObjectArenaScrapAllocBase;
extern void FUN_141b13830(BSTObjectArenaScrapAllocBase*) throw();

struct BSTObjectArenaScrapAllocBase {
    ScrapHeap* scrapHeap;
    BSTObjectArenaScrapAllocBase() { FUN_141b13830(this); }
};
struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase {};

template<class T, class Allocator, unsigned N>
class BSTObjectArena : private Allocator {
    struct Page;
    Page* head;
    Page** next;
    Page* tail;
    Page* free;
    T* end;
    T* begin;
    unsigned size;
public:
    BSTObjectArena() : head(0), next(&head), tail(0), free(0), end(0), begin(0), size(0) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> StringArena;

template<>
// src: PC_PDB_2019 0x14160cdf0
void BSTArray<StringArena, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    StringArena* next = static_cast<StringArena*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) StringArena;
}
}   // namespace f4m_14160cdf0

// @f4 0x14160ce60
namespace f4m_14160ce60 {
extern "C" void FUN_14160ce60(void* self, uint32_t index, uint32_t count)
{
    uint8_t* base;
    if ((*reinterpret_cast<uint32_t*>(self) & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    }
    uint64_t* elem = reinterpret_cast<uint64_t*>(base + static_cast<uint64_t>(index) * 8);
    if (count != 0) {
        uint64_t n = count;
        do {
            if (elem != nullptr) {
                *elem = 0;
            }
            ++elem;
        } while (--n);
    }
}
}   // namespace f4m_14160ce60

// @f4 0x14160cea0
namespace f4m_14160cea0 {
void FUN_1416268c0();

void FUN_14160cea0(void)
{
    FUN_1416268c0();
    return;
}
}   // namespace f4m_14160cea0

// @f4 0x14160ceb0
namespace f4m_14160ceb0 {
// Does nothing (an empty override or callback).
void FUN_14160ceb0()
{
}
}   // namespace f4m_14160ceb0

// @f4 0x14160cec0
namespace f4m_14160cec0 {
void FUN_141b41e60(void*);

class TESObjectREFR {
public:
    void FUN_14160cec0();
};

void TESObjectREFR::FUN_14160cec0()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    FUN_141b41e60(this);
}
}   // namespace f4m_14160cec0

// @f4 0x14160ced0
namespace f4m_14160ced0 {
void FUN_141b41e60(void* member);

struct Entry_14160ced0
{
    void* unk00;
    void* unk08;
};

struct Owner_14160ced0
{
    void* unk00;
    Entry_14160ced0* entries;
};

void FUN_14160ced0(Owner_14160ced0* owner, uint32_t index, uint32_t count)
{
    Entry_14160ced0* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_141b41e60(&entry->unk08);
        FUN_141b41e60(&entry->unk00);
        ++entry;
    }
}
}   // namespace f4m_14160ced0

// @f4 0x14160cf20
namespace f4m_14160cf20 {
// The same machine code as BSTArray<OptWarpToMessage,BSScrapArrayAllocator>::DestructItems(uint,uint) (0x140f2ee50); the declarations below are named after that copy's types.

// OptWarpToMessage (64 bytes)
struct OptWarpToMessage {
    // OptWarpToMessage::~OptWarpToMessage  // src: modding community (Buffout 4 PDB)
    void FUN_1400390c0();

    uint8_t bytes[64];
};
class ScrapHeap;

// BSTArray<OptWarpToMessage, BSScrapArrayAllocator>
struct OptWarpToMessageArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_14160cf20(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void OptWarpToMessageArrayScrap::FUN_14160cf20(uint32_t start, uint32_t count)
{
    OptWarpToMessage* item = &static_cast<OptWarpToMessage*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_1400390c0();
        ++item;
    }
}
}   // namespace f4m_14160cf20

// @f4 0x14160cf60
namespace f4m_14160cf60 {
struct RefObj_140aaeec0 {
    virtual ~RefObj_140aaeec0();
    volatile long refCount;
};

struct SmartPtr_140aaeec0 {
    RefObj_140aaeec0* ptr;
    ~SmartPtr_140aaeec0() {
        RefObj_140aaeec0* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
};

struct InlineArr_140aaeec0 {
    uint32_t flags;
    uint32_t unk04;
    union {
        SmartPtr_140aaeec0* ptr;
        uint8_t inlineBuf[8];
    };
};

void target_140aaeec0(InlineArr_140aaeec0* self, uint32_t startIdx, uint32_t count) {
    SmartPtr_140aaeec0* base = (self->flags & 0x80000000u) ? (SmartPtr_140aaeec0*)self->inlineBuf : self->ptr;
    SmartPtr_140aaeec0* it = base + startIdx;
    if (count) {
        uint64_t n = count;
        do {
            it->~SmartPtr_140aaeec0();
            ++it;
        } while (--n);
    }
}
}   // namespace f4m_14160cf60

// @f4 0x14160cfc0
namespace f4m_14160cfc0 {
struct RefCountedObject
{
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct TaggedPointerArray_14160cfc0
{
    uint64_t* items;
};

void FUN_14160cfc0(TaggedPointerArray_14160cfc0* array, uint32_t startIndex, uint32_t count)
{
    uint64_t* slot = &array->items[startIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        *slot &= 0xfffffffffffffffeULL;
        RefCountedObject* object = (RefCountedObject*)*slot;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
        ++slot;
    }
}
}   // namespace f4m_14160cfc0
