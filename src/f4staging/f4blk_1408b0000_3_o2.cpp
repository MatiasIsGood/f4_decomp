// src/f4staging/f4blk_1408b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <atomic>
#include <stdint.h>

// @f4 0x1408b3020
namespace f4m_1408b3020 {
// src: PC_PDB_2019 0x1408b3020

extern char DAT_142c4cc38[];  // NiRefObject vtable
extern char DAT_142d08e20[];  // CombatObject vtable
extern char DAT_142d0e900[];  // CombatPathingSearchArea vtable
extern long DAT_145c08e70;

void FUN_141b10d00(BSTArrayBase* obj);  // BSTArrayBase::BSTArrayBase

struct CombatPathingSearchArea {
    void* vtable;         // 0x00
    uint32_t refCount;    // 0x08
    uint32_t reserved;    // 0x0c
    uint32_t flags;       // 0x10
    uint8_t pad[0x144];   // 0x14
    BSTArrayBase array;   // 0x158

    CombatPathingSearchArea();
};

CombatPathingSearchArea::CombatPathingSearchArea() {
    // NiRefObject base
    vtable = reinterpret_cast<void*>(&DAT_142c4cc38);
    refCount = 0;

    _InterlockedIncrement(&DAT_145c08e70);

    // CombatObject base
    vtable = reinterpret_cast<void*>(&DAT_142d08e20);
    // The flag lives 0x148 bytes before the array; address it from the array pointer.
    enum { kFlagWordsBeforeArray = 0x52 };
    uint32_t* flagsPtr = reinterpret_cast<uint32_t*>(&array) - kFlagWordsBeforeArray;
    *flagsPtr = 0x80000000u;

    // BSTArrayBase member
    FUN_141b10d00(&array);

    // Final derived vtable
    vtable = reinterpret_cast<void*>(&DAT_142d0e900);
}
}   // namespace f4m_1408b3020

// @f4 0x1408b3280
namespace f4m_1408b3280 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray140* FUN_1408b3280(SmallArray140* array)
{
    array->capacityAndFlag = 0x80000000;
    FUN_141b10d00(array);
    return array;
}
}   // namespace f4m_1408b3280

// @f4 0x1408b3370
namespace f4m_1408b3370 {
struct BSTTupleNiPoint3Float;  // BSTTuple<NiPoint3,float>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<NiPoint3,float>, BSScrapArrayAllocator>
struct BSTTupleNiPoint3FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1408b3370();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleNiPoint3FloatArrayScrap::FUN_1408b3370()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1408b3370

// @f4 0x1408b33a0
namespace f4m_1408b33a0 {
struct CombatNavmeshSearchNode;  // CombatNavmeshSearchNode
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>
struct CombatNavmeshSearchNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1408b33a0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CombatNavmeshSearchNodeArrayScrap::FUN_1408b33a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1408b33a0

// @f4 0x1408b33d0
namespace f4m_1408b33d0 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class CombatCoverSearchDebugData : public NiRefObject
{
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1408b33d0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

template BSTArray<BSTTuple<uint32_t, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_1408b33d0

// @f4 0x1408b3450
namespace f4m_1408b3450 {
struct BSTTupleFloatCombatController;  // BSTTuple<float,CombatController*>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,CombatController*>, BSTArrayHeapAllocator>
struct BSTTupleFloatCombatControllerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1408b3450();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatCombatControllerArray::FUN_1408b3450()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1408b3450

// @f4 0x1408b3490
namespace f4m_1408b3490 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1408b3490();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1408b3490()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1408b3490

// @f4 0x1408b34c0
namespace f4m_1408b34c0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1408b34c0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1408b34c0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1408b34c0

// @f4 0x1408b34f0
namespace f4m_1408b34f0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);      // frees the heap block of a small array
void FUN_141b10fc0(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void FUN_1408b34f0(SmallArray140* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        FUN_141b11be0(array);
        array->size = 0;
    }
    FUN_141b10fc0(array);
}
}   // namespace f4m_1408b34f0

// @f4 0x1408b3590
namespace f4m_1408b3590 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);      // frees the heap block of a small array
void FUN_141b10fc0(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void FUN_1408b3590(SmallArray140* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        FUN_141b11be0(array);
        array->size = 0;
    }
    FUN_141b10fc0(array);
}
}   // namespace f4m_1408b3590

// @f4 0x1408b3610
namespace f4m_1408b3610 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Object
{
    uint8_t unknown000[0x1d8];
    RefCounted* refCounted;
};

void FUN_1408638f0(Object* object);

void FUN_1408b3610(Object* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown008();
    FUN_1408638f0(object);
}
}   // namespace f4m_1408b3610

// @f4 0x1408b3640
namespace f4m_1408b3640 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedHeldObject {
public:
    virtual ~RefCountedHeldObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object that holds a counted reference at +0x1d8.
struct RefHolder1d8 {
    char pad00[0x1d8];               // 00
    RefCountedHeldObject* object;  // 1d8
};

void FUN_1408638f0(RefHolder1d8* holder);  // the rest of the teardown

// src: reasoned name (one instance of a teardown, written out as a free function). Releases the reference held at
// +0x1d8, then hands the object on to 0x1408638f0.
void FUN_1408b3640(RefHolder1d8* holder)
{
    RefCountedHeldObject* held = holder->object;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        held->DeleteThis();
    }
    FUN_1408638f0(holder);
}
}   // namespace f4m_1408b3640

// @f4 0x1408b3670
namespace f4m_1408b3670 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedHeldObject {
public:
    virtual ~RefCountedHeldObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object that holds a counted reference at +0x1d8.
struct RefHolder1d8 {
    char pad00[0x1d8];               // 00
    RefCountedHeldObject* object;  // 1d8
};

void FUN_1408638f0(RefHolder1d8* holder);  // the rest of the teardown

// src: reasoned name (one instance of a teardown, written out as a free function). Releases the reference held at
// +0x1d8, then hands the object on to 0x1408638f0.
void FUN_1408b3670(RefHolder1d8* holder)
{
    RefCountedHeldObject* held = holder->object;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        held->DeleteThis();
    }
    FUN_1408638f0(holder);
}
}   // namespace f4m_1408b3670

// @f4 0x1408b36c0
namespace f4m_1408b36c0 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedHeldObject {
public:
    virtual ~RefCountedHeldObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object that holds a counted reference at +0x1d8.
struct RefHolder1d8 {
    char pad00[0x1d8];               // 00
    RefCountedHeldObject* object;  // 1d8
};

void FUN_1408638f0(RefHolder1d8* holder);  // the rest of the teardown

// src: reasoned name (one instance of a teardown, written out as a free function). Releases the reference held at
// +0x1d8, then hands the object on to 0x1408638f0.
void FUN_1408b36c0(RefHolder1d8* holder)
{
    RefCountedHeldObject* held = holder->object;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        held->DeleteThis();
    }
    FUN_1408638f0(holder);
}
}   // namespace f4m_1408b36c0

// @f4 0x1408b3700
namespace f4m_1408b3700 {
// src: reasoned name. A part embedded at +0x80 that is cleared first.
class EmbeddedPart {
public:
    void FUN_140863bd0();
};

// src: reasoned name. An object that clears its embedded part and then its base state.
class PartedObject {
public:
    void FUN_1411e36f0();  // clears the base state
    void FUN_1408b3700();

    char unk00[0x80];
    EmbeddedPart part;  // 80
};

// Clears the part at +0x80, then the base state.
void PartedObject::FUN_1408b3700()
{
    part.FUN_140863bd0();
    FUN_1411e36f0();
}
}   // namespace f4m_1408b3700

// @f4 0x1408b3720
namespace f4m_1408b3720 {
struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
    uint8_t unknown081[0x3f];
    uint8_t unknown0c0[0x110];
};

void FUN_140863bd0(uint8_t* element);
void FUN_1424891c0(uint8_t* field);
void FUN_1411e36f0(Object* object);

void FUN_1408b3720(Object* object)
{
    uint8_t* element = &object->unknown0c0[0x110];
    for (int i = 1; i >= 0; --i)
    {
        element -= 0x88;
        FUN_140863bd0(element);
    }
    FUN_1424891c0(&object->unknown080);
    FUN_1411e36f0(object);
}
}   // namespace f4m_1408b3720

// @f4 0x1408b37a0
namespace f4m_1408b37a0 {
extern void* DAT_142d0efd8[];  // the vtable of this CombatPathT instance (src: RTTI .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@)

// src: RTTI (CombatPathT<...>, decorated .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@), seen as its vtable, its request state at +0x14 and the member
// destroyed at +0xd0.
struct CombatPathView_1408b37a0 {
    void** vtable;      // 00
    char unk08[0xc];    // 08
    uint32_t state;     // 14
    char unk18[0xb8];
    char member[8];     // D0
};

void FUN_1411d9840(CombatPathView_1408b37a0* path);  // cancels the pending request
void FUN_1408b39d0(void* member);                   // the member's destructor
void FUN_140862cd0(CombatPathView_1408b37a0* path);     // the base part's destructor

// src: RTTI (this CombatPathT instance's destructor, written out as a free function). Sets the vtable, cancels the
// request while one is pending (states 1 to 4), destroys the member and then the base part.
void FUN_1408b37a0(CombatPathView_1408b37a0* path)
{
    path->vtable = DAT_142d0efd8;
    if (path->state - 1 <= 3) {
        FUN_1411d9840(path);
    }
    FUN_1408b39d0(path->member);
    FUN_140862cd0(path);
}
}   // namespace f4m_1408b37a0

// @f4 0x1408b37e0
namespace f4m_1408b37e0 {
extern void* DAT_142d0f1d8[];  // the vtable of this CombatPathT instance (src: RTTI .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@)

// src: RTTI (CombatPathT<...>, decorated .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@), seen as its vtable, its request state at +0x14 and the member
// destroyed at +0x98.
struct CombatPathView_1408b37e0 {
    void** vtable;      // 00
    char unk08[0xc];    // 08
    uint32_t state;     // 14
    char unk18[0x80];
    char member[8];     // 98
};

void FUN_1411d9840(CombatPathView_1408b37e0* path);  // cancels the pending request
void FUN_1408b39d0(void* member);                   // the member's destructor
void FUN_140862e70(CombatPathView_1408b37e0* path);     // the base part's destructor

// src: RTTI (this CombatPathT instance's destructor, written out as a free function). Sets the vtable, cancels the
// request while one is pending (states 1 to 4), destroys the member and then the base part.
void FUN_1408b37e0(CombatPathView_1408b37e0* path)
{
    path->vtable = DAT_142d0f1d8;
    if (path->state - 1 <= 3) {
        FUN_1411d9840(path);
    }
    FUN_1408b39d0(path->member);
    FUN_140862e70(path);
}
}   // namespace f4m_1408b37e0

// @f4 0x1408b3820
namespace f4m_1408b3820 {
extern "C" void* DAT_142d0f0d8;
extern "C" void FUN_1411d9840();
extern "C" void FUN_1408b39d0(void* self);
extern "C" void FUN_1408ab4f0(void* self);

struct CombatPathT_1408b3820 {
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void FUN_1408b3820(CombatPathT_1408b3820* self)
{
    self->vtable = &DAT_142d0f0d8;
    uint32_t state = self->unk14 - 1;
    if (state <= 3) {
        FUN_1411d9840();
    }
    FUN_1408b39d0(reinterpret_cast<uint8_t*>(self) + 0x78);
    FUN_1408ab4f0(self);
}
}   // namespace f4m_1408b3820

// @f4 0x1408b3860
namespace f4m_1408b3860 {
extern void* DAT_142d0ee38[];  // the vtable of this CombatPathT instance (src: RTTI .?AV?$CombatPathT@VCombatPath@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@)

// src: RTTI (CombatPathT<...>, decorated .?AV?$CombatPathT@VCombatPath@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@), seen as its vtable, its request state at +0x14 and the member
// destroyed at +0x40.
struct CombatPathView_1408b3860 {
    void** vtable;      // 00
    char unk08[0xc];    // 08
    uint32_t state;     // 14
    char unk18[0x28];
    char member[8];     // 40
};

void FUN_1411d9840(CombatPathView_1408b3860* path);  // cancels the pending request
void FUN_1408b39d0(void* member);                   // the member's destructor
void FUN_1411d8ee0(CombatPathView_1408b3860* path);     // the base part's destructor

// src: RTTI (this CombatPathT instance's destructor, written out as a free function). Sets the vtable, cancels the
// request while one is pending (states 1 to 4), destroys the member and then the base part.
void FUN_1408b3860(CombatPathView_1408b3860* path)
{
    path->vtable = DAT_142d0ee38;
    if (path->state - 1 <= 3) {
        FUN_1411d9840(path);
    }
    FUN_1408b39d0(path->member);
    FUN_1411d8ee0(path);
}
}   // namespace f4m_1408b3860

// @f4 0x1408b3940
namespace f4m_1408b3940 {
struct Object;
struct Type1_10;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Member18_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	Member18_Object k18;
	BSFixedString k30;
};

struct Type1_10
{
	volatile long u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_1408b33d0(void*);
void FUN_14249c4f0(Type1_10*);
void FUN_141b0f450(void*, void*);
void FUN_14108a530(Object*);

void FUN_1408b3940(Object* apThis)
{
	apThis->k30.~BSFixedString();
	FUN_1408b33d0(&apThis->k18);
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	FUN_14249c4f0(v0);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v0, false);
	}
	}
	FUN_14108a530(apThis);
}
}   // namespace f4m_1408b3940

// @f4 0x1408b39d0
namespace f4m_1408b39d0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
protected:
    static void UpdateInitState(char*, unsigned int*) throw();
    friend struct SolutionPtr;
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

struct Container14249c4f0 {
    long refCount;
    ~Container14249c4f0() throw();
};

struct SolutionPtr {
    Container14249c4f0* p;
    ~SolutionPtr() throw()
    {
        Container14249c4f0* obj = p;
        if (obj && AtomicDecrement(&obj->refCount) == 0) {
            obj->~Container14249c4f0();
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)DAT_1438cc980)->Deallocate(obj, false);
        }
    }
};

class CoverSearch {
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    long refCount;
};
struct CoverSearchPtr {
    CoverSearch* p;
    ~CoverSearchPtr() throw()
    {
        CoverSearch* obj = p;
        if (obj && AtomicDecrement(&obj->refCount) == 0)
            obj->DeleteThis();
    }
};

class PathingObject {
public:
    virtual ~PathingObject() throw();
    long refCount;
};
struct PathingPtr {
    PathingObject* p;
    ~PathingPtr() throw()
    {
        PathingObject* obj = p;
        if (obj && AtomicDecrement(&obj->refCount) == 0)
            delete obj;
    }
};

struct CombatPathRequestBase {
    PathingPtr request;
};

class CombatPathRequestCovered : public CombatPathRequestBase {
public:
    ~CombatPathRequestCovered() throw();

    CoverSearchPtr spCoverSearch;
    SolutionPtr spPath;
};

// src: PC_PDB_2019 0x1408b39d0
CombatPathRequestCovered::~CombatPathRequestCovered() throw()
{
}
}   // namespace f4m_1408b39d0

// @f4 0x1408b3ab0
#pragma push_macro("CombatPathingRequest_1408b3ab0")
#pragma push_macro("Container_1408b3ab0")
#pragma push_macro("MemoryManager_1408b3ab0")
namespace f4m_1408b3ab0 {
// addr: 0x1408b3ab0
// src: Fallout CombatPathingRequestCovered destructor (PC_PDB_2019 0x1408b3ab0)

#define MemoryManager_1408b3ab0 MemoryManager
#define Container_1408b3ab0 Container14249c4f0
#define CombatPathingRequest_1408b3ab0 CombatPathingRequest

template <class T> struct BSTSmartPointer_1408b3ab0;

class MemoryManager_1408b3ab0
{
    template <class T> friend struct BSTSmartPointer_1408b3ab0;
protected:
    static void UpdateInitState(char* aManager, unsigned int* aState);
public:
    void Deallocate(void* apMem, bool abAligned);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_1408b3ab0 DAT_1438cc980;

struct Container_1408b3ab0
{
    long uiRefCount;
    ~Container_1408b3ab0();
};

struct CombatCoverSearch_1408b3ab0
{
    virtual void Unk00();
    virtual void DeleteThis();
    long uiRefCount;
};

template <class T>
struct BSTSmartPointer_1408b3ab0
{
    T* pPtr;
    ~BSTSmartPointer_1408b3ab0()
    {
        T* p = pPtr;
        if (p)
        {
            uint32_t newCount = _InterlockedDecrement(&p->uiRefCount);
            if (newCount == 0)
            {
                p->~T();
                if (DAT_1438cce00 != 2)
                    MemoryManager_1408b3ab0::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(p, false);
            }
        }
    }
};

template <class T>
struct NiPointer_1408b3ab0
{
    T* pObject;
    ~NiPointer_1408b3ab0()
    {
        T* p = pObject;
        if (p)
        {
            uint32_t newCount = _InterlockedDecrement(&p->uiRefCount);
            if (newCount == 0)
                p->DeleteThis();
        }
    }
};

struct __declspec(novtable) CombatPathingRequest_1408b3ab0
{
    char pad008[0x160];
    virtual ~CombatPathingRequest_1408b3ab0();
};

struct CombatPathingRequestCovered_1408b3ab0 : CombatPathingRequest_1408b3ab0
{
    NiPointer_1408b3ab0<CombatCoverSearch_1408b3ab0> spCoverSearch;
    BSTSmartPointer_1408b3ab0<Container_1408b3ab0> spSolution;

    void FUN_1408b3ab0();
};

void CombatPathingRequestCovered_1408b3ab0::FUN_1408b3ab0()
{
    spSolution.~BSTSmartPointer_1408b3ab0<Container_1408b3ab0>();
    spCoverSearch.~NiPointer_1408b3ab0<CombatCoverSearch_1408b3ab0>();
    CombatPathingRequest_1408b3ab0::~CombatPathingRequest_1408b3ab0();
}
}   // namespace f4m_1408b3ab0
#pragma pop_macro("CombatPathingRequest_1408b3ab0")
#pragma pop_macro("Container_1408b3ab0")
#pragma pop_macro("MemoryManager_1408b3ab0")

// @f4 0x1408b3ba0
namespace f4m_1408b3ba0 {
uint64_t FUN_141b10fc0(uint64_t);
uint64_t FUN_141b11250(uint64_t);
uint64_t FUN_141b111f0(uint64_t);
class DispatchInterface1408b3ba0_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1408b3ba0(uint64_t arg1)
{
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value91 == 0)) {
        const uint32_t atomicValue181 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value91 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue181 != 0)) {
            const uint64_t value241 = *reinterpret_cast<const uint64_t*>(value91);
            reinterpret_cast<DispatchInterface1408b3ba0_1b*>(value91)->Invoke();
        }
    }
    const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value301 == 0)) {
        FUN_141b111f0(arg1);
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    }
    FUN_141b10fc0(arg1 + 0x10);
    return FUN_141b11250(arg1);
}
}   // namespace f4m_1408b3ba0

// @f4 0x1408b3bf0
namespace f4m_1408b3bf0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);      // frees the heap block of a small array
void FUN_141b10fc0(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void FUN_1408b3bf0(SmallArray140* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        FUN_141b11be0(array);
        array->size = 0;
    }
    FUN_141b10fc0(array);
}
}   // namespace f4m_1408b3bf0

// @f4 0x1408b3c30
namespace f4m_1408b3c30 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_1408b3c30(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408b3c30

// @f4 0x1408b3c70
namespace f4m_1408b3c70 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1408b3c70(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1408b3c70

// @f4 0x1408b3cb0
namespace f4m_1408b3cb0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_1408b3cb0(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408b3cb0

// @f4 0x1408b3cf0
namespace f4m_1408b3cf0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_1408b3cf0(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408b3cf0

// @f4 0x1408b3d30
namespace f4m_1408b3d30 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_1408b3d30(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408b3d30

// @f4 0x1408b3d70
namespace f4m_1408b3d70 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_1408b3d70(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408b3d70

// @f4 0x1408b3db0
namespace f4m_1408b3db0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1408b3db0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1408b3db0

// @f4 0x1408b3df0
namespace f4m_1408b3df0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_1408b3df0(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408b3df0

// @f4 0x1408b3fe0
namespace f4m_1408b3fe0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1408b3fe0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1408b3fe0
