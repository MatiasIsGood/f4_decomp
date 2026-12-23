// src/f4staging/f4blk_141600000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x14160b4e0
namespace f4m_14160b4e0 {
// A BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }
};

// A pointer that holds a reference to its object.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }

    T* ptr;
};

// A value the animation graphs read from the game.  src: RTTI
class BSAnimationGraphChannel {
public:
    virtual ~BSAnimationGraphChannel();
    virtual void PollChannelUpdateImpl(bool ignoreDelta) = 0;  // src: modding community (CommonLibSSE, the Skyrim class)
    virtual void ResetImpl() = 0;                              // src: modding community (CommonLibSSE, the Skyrim class)
};

// Runs the animation graphs of an object.  src: RTTI
class BSAnimationGraphManager {
public:
    // BSAnimationGraphManager::ResetChannelArray  // src: modding community (Buffout 4 PDB)
    template <class Allocator>
    void ResetChannelArray(BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, Allocator>& channels);
};

// Resets every channel of the array.
template <>
void BSAnimationGraphManager::ResetChannelArray<BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSScrapArrayAllocator>& channels)
{
    for (BSTSmartPointer<BSAnimationGraphChannel>& channel : channels) {
        channel->ResetImpl();
    }
}
}   // namespace f4m_14160b4e0

// @f4 0x14160b580
namespace f4m_14160b580 {
// src: PC_PDB_2019 0x14160b580

class BSAnimationGraphChannel
{
public:
    void* unk00;             // 0x00
    volatile long refCount;  // 0x08
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pObject(rhs.pObject)
    {
        if (rhs.pObject)
            _InterlockedIncrement(&rhs.pObject->refCount);
    }

    T* pObject;  // 0x00
};

namespace BSStringPool
{
    struct Entry;
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T, class P, class Allocator, class Key>
unsigned int ReverseFind(const BSTArray<T, Allocator>& arArray, const Key& arValue, P& arFunctor)
{
    unsigned int i = arArray.size - 1;
    unsigned int found = (unsigned int)-1;
    if (i != found)
    {
        do
        {
            if (found != (unsigned int)-1)
                break;
            if (arFunctor(((T*)arArray.data)[i], arValue))
                found = i;
            --i;
        } while (i != (unsigned int)-1);
    }
    return found;
}

typedef BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> ChannelPtr;
typedef BSTArray<ChannelPtr, BSTArrayHeapAllocator> ChannelArray;
typedef bool ChannelPredicate(ChannelPtr, const BSFixedString&);

template unsigned int ReverseFind<ChannelPtr, ChannelPredicate, BSTArrayHeapAllocator, BSFixedString>(
    const ChannelArray& arArray, const BSFixedString& arValue, ChannelPredicate& arFunctor);
}   // namespace f4m_14160b580

// @f4 0x14160bbc0
namespace f4m_14160bbc0 {
// A script variable: the runtime value handle.  FUN_141b41fe0 returns the
// payload pointer for one.  src: reasoned name (BSScript variable layout)
struct BSScriptVariable {
    void* data;  // 0x00
};

// The first virtual function table slots of the reporting target.  The slot
// used here is at +0x70.  src: reasoned name (call site)
struct BSScriptReporterVtbl {
    uint8_t pad00[0x70];                                          // 0x00
    void (__fastcall* reportValue)(void* self, void** value);      // 0x70
};

// The object that receives the reported value; only its vtable pointer is used.
// src: reasoned name (call site)
struct BSScriptReporter {
    BSScriptReporterVtbl* vtbl;  // 0x00
};

extern "C" void* FUN_141b41fe0(BSScriptVariable* variable);

// Resolves a script variable and reports the resulting value through the
// receiver's virtual at vtable+0x70.  src: reasoned name (call site)
void BSScript_ReportVariableValue(BSScriptReporter* self, BSScriptVariable* variable)
{
    void* value = FUN_141b41fe0(variable);
    self->vtbl->reportValue(self, &value);
}
}   // namespace f4m_14160bbc0

// @f4 0x14160bbf0
namespace f4m_14160bbf0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<BSFixedString,BSFixedString>>: a BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSScrapArrayAllocator>.
class BSTTupleBSFixedStringBSFixedStringScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleBSFixedStringBSFixedStringScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleBSFixedStringBSFixedStringScrapArray* BSTTupleBSFixedStringBSFixedStringScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSTTuple<BSFixedString,BSFixedString>) */);
    return this;
}
}   // namespace f4m_14160bbf0

// @f4 0x14160bc60
namespace f4m_14160bc60 {
struct Sub { uint64_t unk; };
extern "C" void FUN_141b10d00(Sub* s);
extern "C" void FUN_14160d2b0(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        FUN_141b10d00(&sub18);
        FUN_14160d2b0(this, a, b);
    }
};
Obj* FUN_14160bc60(Obj* self, uint32_t a, uint32_t b) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    FUN_141b10d00(&self->sub18);
    FUN_14160d2b0(self, a, b);
    return self;
}
}   // namespace f4m_14160bc60

// @f4 0x14160bcb0
namespace f4m_14160bcb0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSScrapArrayAllocator>
class BSTTupleBSFixedStringBSFixedStringScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleBSFixedStringBSFixedStringScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleBSFixedStringBSFixedStringScrapBSTArray* BSTTupleBSFixedStringBSFixedStringScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSTTuple<BSFixedString,BSFixedString>) */);
    return this;
}
}   // namespace f4m_14160bcb0

// @f4 0x14160bd20
namespace f4m_14160bd20 {
struct Sub { uint64_t unk; };
extern "C" void FUN_141b10d00(Sub* s);
extern "C" void FUN_14160d2b0(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        FUN_141b10d00(&sub18);
        FUN_14160d2b0(this, a, b);
    }
};
Obj* FUN_14160bd20(Obj* self, uint32_t a, uint32_t b) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    FUN_141b10d00(&self->sub18);
    FUN_14160d2b0(self, a, b);
    return self;
}
}   // namespace f4m_14160bd20

// @f4 0x14160bd70
namespace f4m_14160bd70 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_14160bd70(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_14160bd70

// @f4 0x14160bd90
namespace f4m_14160bd90 {
void FUN_141b10d00(void*);

void* FUN_14160bd90(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14160bd90

// @f4 0x14160bdc0
namespace f4m_14160bdc0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14160bdc0: construct the array allocator and base, then return it.
void* FUN_14160bdc0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14160bdc0

// @f4 0x14160bf10
namespace f4m_14160bf10 {
void FUN_141b10d00(void*);

void* FUN_14160bf10(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14160bf10

// @f4 0x14160bf80
namespace f4m_14160bf80 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_141b41d70(NiObject* object1, NiObject* object2);

NiObject* FUN_14160bf80(NiObject* object1, NiObject* object2)
{
    FUN_141b41d70(object1, object2);
    FUN_141b41d70(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace f4m_14160bf80
