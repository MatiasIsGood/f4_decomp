// src/f4staging/f4blk_1400a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1400ac060
namespace f4m_1400ac060 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct FUN_1400ac060_Array {
    ~FUN_1400ac060_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class FUN_1400ac060_ExtraData : public BSExtraData {
public:
    FUN_1400ac060_Array array;
};

void FUN_1400ac060(FUN_1400ac060_ExtraData* data)
{
    data->array.~FUN_1400ac060_Array();
    data->BSExtraData::~BSExtraData();
}
}   // namespace f4m_1400ac060

// @f4 0x1400ac0e0
namespace f4m_1400ac0e0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c52028[];
extern void* DAT_142c4bdf0[];
void FUN_141b0f450(void*, void*);

void FUN_1400ac0e0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u18;
	apThis->pVtable = DAT_142c52028;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->pVtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400ac0e0

// @f4 0x1400ac1a0
namespace f4m_1400ac1a0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct FUN_1400ac1a0_Array_1400ac1a0 {
    ~FUN_1400ac1a0_Array_1400ac1a0()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class FUN_1400ac1a0_ExtraData_1400ac1a0 : public BSExtraData {
public:
    FUN_1400ac1a0_Array_1400ac1a0 array;
};

void FUN_1400ac1a0(FUN_1400ac1a0_ExtraData_1400ac1a0* data)
{
    data->array.~FUN_1400ac1a0_Array_1400ac1a0();
    data->BSExtraData::~BSExtraData();
}
}   // namespace f4m_1400ac1a0

// @f4 0x1400ac210
namespace f4m_1400ac210 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct FUN_1400ac210_Array_1400ac210 {
    ~FUN_1400ac210_Array_1400ac210()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class FUN_1400ac210_ExtraData_1400ac210 : public BSExtraData {
public:
    FUN_1400ac210_Array_1400ac210 array;
};

void FUN_1400ac210(FUN_1400ac210_ExtraData_1400ac210* data)
{
    data->array.~FUN_1400ac210_Array_1400ac210();
    data->BSExtraData::~BSExtraData();
}
}   // namespace f4m_1400ac210

// @f4 0x1400ac260
namespace f4m_1400ac260 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct FUN_1400ac260_Array_1400ac260 {
    ~FUN_1400ac260_Array_1400ac260()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class FUN_1400ac260_ExtraData_1400ac260 : public BSExtraData {
public:
    FUN_1400ac260_Array_1400ac260 array;
};

void FUN_1400ac260(FUN_1400ac260_ExtraData_1400ac260* data)
{
    data->array.~FUN_1400ac260_Array_1400ac260();
    data->BSExtraData::~BSExtraData();
}
}   // namespace f4m_1400ac260

// @f4 0x1400ac2f0
namespace f4m_1400ac2f0 {
// BSExtraData vtable.
extern const void* DAT_142c4bdf0[];

// Small-buffer array allocator: bit 31 of capacity says the element lives in place of the heap pointer.
struct SmallArrayAllocator {
    void* GetData() { return (capacity & 0x80000000) ? &heapData : heapData; }

    // Frees the heap block (when there is one) and switches back to the in-place buffer.
    void FUN_141b11be0();

    uint32_t capacity;
    void* heapData;
};

// Destroys the element count of a BSTArray.
void FUN_141b10fc0(BSTArrayBase* base);

// Array with one element of in-place storage.
struct SmallArray {
    void Destroy()
    {
        if (allocator.GetData()) {
            allocator.FUN_141b11be0();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    SmallArrayAllocator allocator;
    BSTArrayBase base;
};

// Extra-data entry holding a small array.
struct SmallArrayExtraData {
    void FUN_1400ac2f0();

    const void* const* vtable;
    SmallArrayExtraData* next;
    uint64_t unk10;
    SmallArray entries;
};

// Destructor body: releases the array, then restores the base class vtable.
void SmallArrayExtraData::FUN_1400ac2f0()
{
    entries.Destroy();
    vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400ac2f0

// @f4 0x1400ac380
namespace f4m_1400ac380 {
// src: RTTI (??_7BSExtraData@@6B@ at 0x142c4bdf0) — destructor of an extra-data
// record that owns an element array.

extern "C" char DAT_142c4bdf0[];  // ??_7BSExtraData@@6B@
extern "C" void FUN_141b10fc0(void* base);
extern "C" void FUN_141b11250(void* allocator);

// The record's element array: the heap allocator and the element count.
// src: reasoned name
struct ExtraElementArray
{
    BSTArrayHeapAllocator m_kAlloc;  // 0x00
    BSTArrayBase m_kBase;            // 0x10

    ~ExtraElementArray() throw()
    {
        if (m_kAlloc.data != 0)
        {
            m_kAlloc.Deallocate();
            m_kBase.size = 0;
        }
        FUN_141b10fc0(&m_kBase);
        FUN_141b11250(&m_kAlloc);
    }
};

// The extra-data base; its teardown only restores the base vtable.
// src: reasoned name
struct ExtraDataBase
{
    void* m_pVtable;  // 0x00

    ~ExtraDataBase() throw()
    {
        m_pVtable = DAT_142c4bdf0;
    }
};

// An extra-data record carrying an array of referenced objects.
// src: RTTI (base vtable)
struct ExtraDataRecord : ExtraDataBase
{
    uint8_t m_auGap08[0x10];      // 0x08
    ExtraElementArray m_kArray;   // 0x18

    ~ExtraDataRecord() throw();
};

ExtraDataRecord::~ExtraDataRecord() throw()
{
}
}   // namespace f4m_1400ac380

// @f4 0x1400ac3e0
namespace f4m_1400ac3e0 {
extern const unsigned char DAT_142c4bdf0[];   // BSExtraData vftable  // src: reasoned

extern "C" void FUN_141b10fc0(BSTArrayBase* array);               // BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator::Deallocate  // src: PDB 1.10.155
extern "C" void FUN_141b11250(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PDB 1.10.155
extern "C" void FUN_141b41e60(void* str);                         // BSFixedString::~BSFixedString  // src: PDB 1.10.155

struct BSExtraDataVtbl;

// Shared extra-data record header carried by every extra-data entry.  src: PDB 1.10.155
struct BSExtraData
{
    BSExtraDataVtbl* __vftable;   // 00
    BSExtraData* pNext;           // 08
    unsigned __int16 usFlags;     // 10
    unsigned __int8 cEtype;       // 12
};

// BSTArray<BSFixedString, BSTArrayHeapAllocator>: heap block first, then the element count.
// src: PDB 1.10.155
struct SavedIdleArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ~SavedIdleArray();
};

// Releases the strings of the array, its heap block, then the two array bases.  src: PDB 1.10.155
inline SavedIdleArray::~SavedIdleArray()
{
    if (data != nullptr)
    {
        uint32_t count = size;
        if (count != 0)
        {
            __int64 remaining = count;
            BSFixedString* element = reinterpret_cast<BSFixedString*>(data);
            do
            {
                FUN_141b41e60(element);
                ++element;
            } while (--remaining != 0);
        }
        FUN_141b111f0(this);
        size = 0;
    }
    FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
    FUN_141b11250(this);
}

// The idle names an object saved in the save game.  src: PDB 1.10.155
struct ExtraObjectSavedDynamicIdles : BSExtraData
{
    SavedIdleArray SavedIdleA;     // 18
    BSFixedString ProjectName;     // 30

    // ExtraObjectSavedDynamicIdles::~ExtraObjectSavedDynamicIdles  src: PDB 1.10.155
    void FUN_1400ac3e0();
};

// Destroys the members in reverse declaration order, then restores the base vtable.
// src: PC_PDB_2019 0x1400ac3e0
void ExtraObjectSavedDynamicIdles::FUN_1400ac3e0()
{
    FUN_141b41e60(&ProjectName);
    SavedIdleA.~SavedIdleArray();
    BSExtraData::__vftable = (BSExtraDataVtbl*)DAT_142c4bdf0;
}
}   // namespace f4m_1400ac3e0

// @f4 0x1400ac470
namespace f4m_1400ac470 {
struct ArraySize {
    void FUN_141b10fc0();

    uint32_t size;
};

template <uint32_t N>
struct SmallStorage {
    __forceinline void* Data() {
        return (capacityFlags & 0x80000000) ? static_cast<void*>(local) : heap;
    }

    void FUN_1400b2a20(uint32_t start, uint32_t count);
    void FUN_141b11be0();

    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        void* heap;
        uint8_t local[N];
    };
};

template <uint32_t N>
struct ObjectSmallArray {
    __forceinline void Destroy() {
        if (storage.Data()) {
            storage.FUN_1400b2a20(0, count.size);
            storage.FUN_141b11be0();
            count.size = 0;
        }
        count.FUN_141b10fc0();
    }

    SmallStorage<N> storage;
    ArraySize count;
    uint32_t pad;
};

template <uint32_t N>
struct PlainSmallArray {
    __forceinline void Destroy() {
        if (storage.Data()) {
            storage.FUN_141b11be0();
            count.size = 0;
        }
        count.FUN_141b10fc0();
    }

    SmallStorage<N> storage;
    ArraySize count;
    uint32_t pad;
};

class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint64_t unk10;
};

class ExtraDataLists : public BSExtraData {
public:
    void FUN_1400ac470();

    ObjectSmallArray<0x70> first;
    PlainSmallArray<8> second;
    ObjectSmallArray<0x70> third;
};

// Destroys the three lists and resets to the base vtable.
void ExtraDataLists::FUN_1400ac470() {
    third.Destroy();
    second.Destroy();
    first.Destroy();
    this->BSExtraData::~BSExtraData();
}
}   // namespace f4m_1400ac470

// @f4 0x1400ac550
namespace f4m_1400ac550 {
// ExtraOcclusionPlaneRefData destructor: 40 bytes.
// Class and base names are the game's own (src: RTTI): the destructor
// installs this class's vtable, runs its cleanup call, and the base
// destructor then installs BSExtraData's vtable. The shared headers
// do not define either class yet, so only what this function needs
// is declared here.

struct ExtraOcclusionPlaneRefData;

void FUN_1400b21e0(ExtraOcclusionPlaneRefData* self) throw();

struct BSExtraData
{
    virtual ~BSExtraData() {}
};

struct ExtraOcclusionPlaneRefData : BSExtraData
{
    ~ExtraOcclusionPlaneRefData();
};

ExtraOcclusionPlaneRefData::~ExtraOcclusionPlaneRefData()
{
    FUN_1400b21e0(this);
}
}   // namespace f4m_1400ac550

// @f4 0x1400ac5c0
namespace f4m_1400ac5c0 {
// ExtraPortalRefData destructor: 40 bytes.
// Class and base names are the game's own (src: RTTI): the destructor
// installs this class's vtable, runs its cleanup call, and the base
// destructor then installs BSExtraData's vtable. The shared headers
// do not define either class yet, so only what this function needs
// is declared here.

struct ExtraPortalRefData;

void FUN_1400b2250(ExtraPortalRefData* self) throw();

struct BSExtraData
{
    virtual ~BSExtraData() {}
};

struct ExtraPortalRefData : BSExtraData
{
    ~ExtraPortalRefData();
};

ExtraPortalRefData::~ExtraPortalRefData()
{
    FUN_1400b2250(this);
}
}   // namespace f4m_1400ac5c0

// @f4 0x1400ac5f0
namespace f4m_1400ac5f0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct FUN_1400ac5f0_Array_1400ac5f0 {
    ~FUN_1400ac5f0_Array_1400ac5f0()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class FUN_1400ac5f0_ExtraData_1400ac5f0 : public BSExtraData {
public:
    FUN_1400ac5f0_Array_1400ac5f0 array;
};

void FUN_1400ac5f0(FUN_1400ac5f0_ExtraData_1400ac5f0* data)
{
    data->array.~FUN_1400ac5f0_Array_1400ac5f0();
    data->BSExtraData::~BSExtraData();
}
}   // namespace f4m_1400ac5f0

// @f4 0x1400ac640
namespace f4m_1400ac640 {
extern "C" char DAT_142c4bdf0[];
extern "C" void FUN_1400ab2d0(void* p);
struct S { void* vtbl; };
void FUN_1400ac640(S* self) { FUN_1400ab2d0((char*)self + 0x20); self->vtbl = DAT_142c4bdf0;  }
}   // namespace f4m_1400ac640

// @f4 0x1400ac6f0
namespace f4m_1400ac6f0 {
extern const void* DAT_142c4bdf0[];
extern void FUN_141b10fc0(BSTArrayBase* array);
extern void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct ExtraArrayBase
{
    const void* vtable;
    void* next;
    unsigned __int64 typeState;
    ~ExtraArrayBase() throw()
    {
        vtable = DAT_142c4bdf0;
    }
};

struct ExtraArrayPayload
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ~ExtraArrayPayload() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

struct ExtraArrayStorage : ExtraArrayBase
{
    ExtraArrayPayload payload;
    ~ExtraArrayStorage();
};

// src: RTTI BSExtraData; reasoned cleanup name for its heap-backed array payload.
ExtraArrayStorage::~ExtraArrayStorage()
{
}
}   // namespace f4m_1400ac6f0

// @f4 0x1400ac740
namespace f4m_1400ac740 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct FUN_1400ac740_Array_1400ac740 {
    ~FUN_1400ac740_Array_1400ac740()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class FUN_1400ac740_ExtraData_1400ac740 : public BSExtraData {
public:
    FUN_1400ac740_Array_1400ac740 array;
};

void FUN_1400ac740(FUN_1400ac740_ExtraData_1400ac740* data)
{
    data->array.~FUN_1400ac740_Array_1400ac740();
    data->BSExtraData::~BSExtraData();
}
}   // namespace f4m_1400ac740

// @f4 0x1400ac7e0
namespace f4m_1400ac7e0 {
extern "C" char DAT_142c4bdf0[];
extern "C" void FUN_141b427e0(void* p);
struct S { void* vtbl; };
void FUN_1400ac7e0(S* self) { FUN_141b427e0((char*)self + 0x18); self->vtbl = DAT_142c4bdf0;  }
}   // namespace f4m_1400ac7e0

// @f4 0x1400ac850
namespace f4m_1400ac850 {
extern "C" char DAT_142c4bdf0[];
extern "C" void FUN_1400ab450(void* p);
struct S { void* vtbl; };
void FUN_1400ac850(S* self) { FUN_1400ab450((char*)self + 0x20); self->vtbl = DAT_142c4bdf0;  }
}   // namespace f4m_1400ac850

// @f4 0x1400ac8b0
namespace f4m_1400ac8b0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1400ac8b0();
};

void FUN_1400aa980(void* object);

// Tears down the member, then the object itself.
void Holder::FUN_1400ac8b0()
{
    FUN_1400aa980(&member);
    FUN_1400aa980(this);
}
}   // namespace f4m_1400ac8b0

// @f4 0x1400ac920
namespace f4m_1400ac920 {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* FUN_1400ac920(RefObject* rhs);
};

PtrHolder* PtrHolder::FUN_1400ac920(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace f4m_1400ac920

// @f4 0x1400ac9b0
namespace f4m_1400ac9b0 {
struct Counted { void* vtbl; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* FUN_1400ac9b0(Holder* self, Counted* n) {
    Counted* o = self->ptr;
    if (n == o) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace f4m_1400ac9b0

// @f4 0x1400ac9f0
namespace f4m_1400ac9f0 {
struct Counted { void* vtbl; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* FUN_1400ac9f0(Holder* self, Holder* src) {
    Counted* n = src->ptr;
    Counted* o = self->ptr;
    if (n == o) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace f4m_1400ac9f0

// @f4 0x1400aca50
namespace f4m_1400aca50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
int FUN_141b22460(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void** FUN_1400aca50(void** self, long** rhsPtr) {
    long* rhs = *rhsPtr;
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs + 1);
        }
        *self = rhs;
        if (old != nullptr && FUN_141b22460(old) == 0) {
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_1400aca50

// @f4 0x1400acad0
namespace f4m_1400acad0 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_1401bdc10(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_1400acad0(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_1401bdc10(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_1400acad0

// @f4 0x1400acb50
namespace f4m_1400acb50 {
struct Counted { void* vtbl; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* FUN_1400acb50(Holder* self, Holder* src) {
    Counted* n = src->ptr;
    Counted* o = self->ptr;
    if (n == o) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace f4m_1400acb50

// @f4 0x1400acb90
namespace f4m_1400acb90 {
struct Counted { void* vtbl; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* FUN_1400acb90(Holder* self, Counted* n) {
    Counted* o = self->ptr;
    if (n == o) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace f4m_1400acb90

// @f4 0x1400acbe0
namespace f4m_1400acbe0 {
struct IntrusiveResource;
struct ResourceHandle {
    IntrusiveResource* resource;
};
extern void FUN_140699cc0(IntrusiveResource* resource);

// src: reasoned name; acquires the replacement before releasing the previous resource.
ResourceHandle* AssignResourceHandle(ResourceHandle* handle, IntrusiveResource* replacement)
{
    IntrusiveResource* previous = handle->resource;
    if (previous != replacement) {
        if (replacement)
            _InterlockedIncrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(replacement) + 0x14));
        handle->resource = replacement;
        if (previous)
            FUN_140699cc0(previous);
    }
    return handle;
}
}   // namespace f4m_1400acbe0

// @f4 0x1400acc10
namespace f4m_1400acc10 {
struct Counted { void* vtbl; char pad[0x28]; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* FUN_1400acc10(Holder* self, Holder* src) {
    Counted* n = src->ptr;
    Counted* o = self->ptr;
    if (o == n) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace f4m_1400acc10

// @f4 0x1400acc50
namespace f4m_1400acc50 {
struct Counted { void* vtbl; char pad[0x28]; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* FUN_1400acc50(Holder* self, Counted* n) {
    Counted* o = self->ptr;
    if (o == n) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace f4m_1400acc50

// @f4 0x1400acc90
namespace f4m_1400acc90 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefPtr
{
    RefCounted* object;
};

RefPtr& FUN_1400acc90(RefPtr* self, RefPtr* source)
{
    RefCounted* next = source->object;
    RefCounted* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->refCount);
        self->object = next;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown008();
        }
    }
    return *self;
}
}   // namespace f4m_1400acc90

// @f4 0x1400accd0
namespace f4m_1400accd0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1400accd0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1400accd0

// @f4 0x1400acd10
namespace f4m_1400acd10 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1400acd10(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1400acd10

// @f4 0x1400acd50
namespace f4m_1400acd50 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1400acd50(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1400acd50

// @f4 0x1400acd90
namespace f4m_1400acd90 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1400acd90(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1400acd90

// @f4 0x1400acdd0
namespace f4m_1400acdd0 {
struct Ref {
    virtual void f0();
    virtual void f1();
    long ref;
};
struct S { Ref* ptr; };

S* FUN_1400acdd0(S* self, Ref** pp)
{
    Ref* p = *pp;
    Ref* old = self->ptr;
    if (old == p)
        return self;
    if (p)
        _InterlockedIncrement(&p->ref);
    self->ptr = p;
    if (old) {
        if (_InterlockedDecrement(&old->ref) == 0)
            old->f1();
    }
    return self;
}
}   // namespace f4m_1400acdd0

// @f4 0x1400ace10
namespace f4m_1400ace10 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1400ace10(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1400ace10

// @f4 0x1400acef0
namespace f4m_1400acef0 {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& __that)
    {
        for (int i = 0; i < 3; i++)
            m_pEntry[i] = __that.m_pEntry[i];
        return *this;
    }

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiTransform& operator=(const NiTransform& __that);

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 0x1400acef0
NiTransform& NiTransform::operator=(const NiTransform& __that)
{
    m_Rotate = __that.m_Rotate;
    m_Translate = __that.m_Translate;
    m_fScale = __that.m_fScale;
    return *this;
}
}   // namespace f4m_1400acef0

// @f4 0x1400acf80
namespace f4m_1400acf80 {
// Does nothing (an empty override or callback).
void FUN_1400acf80()
{
}
}   // namespace f4m_1400acf80

// @f4 0x1400acf90
namespace f4m_1400acf90 {
// Does nothing (an empty override or callback).
void FUN_1400acf90()
{
}
}   // namespace f4m_1400acf90

// @f4 0x1400acfa0
namespace f4m_1400acfa0 {
struct RefCounted {
    virtual void Vfn0();
    virtual void Vfn8();
    long refCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        T* oldPtr = ptr;
        T* newPtr = rhs.ptr;
        if (oldPtr != newPtr) {
            if (newPtr) {
                _InterlockedIncrement(&newPtr->refCount);
            }
            ptr = newPtr;
            if (oldPtr) {
                long count = _InterlockedDecrement(&oldPtr->refCount);
                if (count == 0)
                    oldPtr->Vfn8();
            }
        }
        return *this;
    }
    T* ptr;
};

struct PairObj {
    BSTSmartPointer<RefCounted> a;
    BSTSmartPointer<RefCounted> b;
    uint32_t c;

    PairObj& FUN_1400acfa0(const PairObj& rhs);
};

PairObj& PairObj::FUN_1400acfa0(const PairObj& rhs) {
    a = rhs.a;
    b = rhs.b;
    c = rhs.c;
    return *this;
}
}   // namespace f4m_1400acfa0
