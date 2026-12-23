// src/f4staging/f4blk_141df0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141dfa060
namespace f4m_141dfa060 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap DAT_14382a4d0;extern void* DAT_142e871d8[];extern void* DAT_142c4a7c0[];
struct Element72{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void FUN_141db2150();~Element72(){FUN_141db2150();}};
template<class T>struct Array{T* data;int count,capacity;void Clear(){T* start=data;for(int i=count-1;i>=0;--i)start[i].~T();count=0;if(capacity>=0)DAT_14382a4d0.Free(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000u;}};
struct Element32{void* p0;void* p8;Array<Element72> nested;~Element32(){nested.Clear();}};
struct Object{Element32* data;int count,capacity;void FUN_141dfa060();};
void Object::FUN_141dfa060(){Element32*start=data;for(int i=count-1;i>=0;--i)start[i].~Element32();count=0;}
}   // namespace f4m_141dfa060

// @f4 0x141dfa140
namespace f4m_141dfa140 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141dfa140(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dfa140

// @f4 0x141dfa1a0
namespace f4m_141dfa1a0 {
// The heap allocator of Havok containers.
struct ContainerAllocator_141dfa1a0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern ContainerAllocator_141dfa1a0 DAT_14382a4d0;

inline ContainerAllocator_141dfa1a0& GetAllocator_141dfa1a0()
{
    return DAT_14382a4d0;
}

// A 0x48-byte item with a destructor.
struct Item_141dfa1a0
{
    ~Item_141dfa1a0() { FUN_141db2150(); }
    void FUN_141db2150(); // destructor

    uint8_t unk00[0x48];
};

// A Havok-style array: capacityAndFlags is negative when the storage is not owned.
template <class T>
struct Array_141dfa1a0
{
    void ClearAndDeallocate()
    {
        T* items = data;
        for (int32_t i = size - 1; i >= 0; --i)
        {
            items[i].~T();
        }
        size = 0;
        if (capacityAndFlags >= 0)
        {
            GetAllocator_141dfa1a0().Free(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
        }
        data = NULL;
        capacityAndFlags = 0x80000000;
    }

    T*      data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

struct Entry_141dfa1a0
{
    ~Entry_141dfa1a0() { items.ClearAndDeallocate(); }

    uint64_t                        unk00;
    uint64_t                        unk08;
    Array_141dfa1a0<Item_141dfa1a0> items; // 0x10
};

struct Table_141dfa1a0
{
    void FUN_141dfa1a0();

    Array_141dfa1a0<Entry_141dfa1a0> entries; // 0x00
};

// Destroys every entry and frees the storage.
void Table_141dfa1a0::FUN_141dfa1a0()
{
    Entry_141dfa1a0* items = entries.data;
    for (int32_t i = entries.size - 1; i >= 0; --i)
    {
        items[i].~Entry_141dfa1a0();
    }
    entries.size = 0;
    if (entries.capacityAndFlags >= 0)
    {
        GetAllocator_141dfa1a0().Free(entries.data, (entries.capacityAndFlags & 0x3FFFFFFF) * sizeof(Entry_141dfa1a0));
    }
    entries.data = NULL;
    entries.capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfa1a0

// @f4 0x141dfa2d0
namespace f4m_141dfa2d0 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t FUN_1414b01b0(uint64_t);

extern unsigned char DAT_142e45bb8[];

void FUN_141dfa2d0(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e45bb8);
        FUN_1414b01b0((arg1 + 16));
    }
}
}   // namespace f4m_141dfa2d0

// @f4 0x141dfa300
namespace f4m_141dfa300 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dfa300(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfa300

// @f4 0x141dfa310
namespace f4m_141dfa310 {
void FUN_1414b01b0(void* object, int flags);

class hclCollidable
{
public:
    virtual void unknown000() {}
    uint8_t unknown008[8];
    uint8_t unknown010[0x80];

    hclCollidable()
    {
        FUN_1414b01b0(unknown010, 0);
    }
};

uint64_t FUN_141dfa310()
{
    hclCollidable collidable;
    return *(uint64_t*)&collidable;
}
}   // namespace f4m_141dfa310

// @f4 0x141dfa340
namespace f4m_141dfa340 {
extern void* DAT_142e45bb8[];
void FUN_1414b01b0(void* apThis);

void** FUN_141dfa340(void** apThis)
{
	*apThis = DAT_142e45bb8;
	FUN_1414b01b0(apThis + 2);
	return apThis;
}
}   // namespace f4m_141dfa340

// @f4 0x141dfa3a0
namespace f4m_141dfa3a0 {
// Does nothing (an empty override or callback).
void FUN_141dfa3a0()
{
}
}   // namespace f4m_141dfa3a0

// @f4 0x141dfa3f0
namespace f4m_141dfa3f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dfa3f0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfa3f0

// @f4 0x141dfa460
namespace f4m_141dfa460 {
// The default constructor of hclCompressibleLinkConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (20).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfa460 {
    NameString_141dfa460() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141dfa460   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclCompressibleLinkConstraintSet : public hclConstraintSet {
public:
    hclCompressibleLinkConstraintSet();
    virtual ~hclCompressibleLinkConstraintSet();
};

hclCompressibleLinkConstraintSet::hclCompressibleLinkConstraintSet()
{
    type = 20;
}
}   // namespace f4m_141dfa460

// @f4 0x141dfa4a0
namespace f4m_141dfa4a0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141dfa4a0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dfa4a0

// @f4 0x141dfa510
namespace f4m_141dfa510 {
// The engine's shared allocator singleton and its free entry (vtable slot 4).
// src: reasoned name
struct AllocatorVtbl {
    void* m_slots[4];
    void (*Free)(void* self, void* data, uint32_t bytes);  // 0x20
};

struct Allocator {
    AllocatorVtbl* m_vtbl;  // +0x00
};

extern "C" Allocator DAT_14382a4d0;

// Frees the shared data of the container.  src: reasoned name
extern "C" void FUN_141f782c0(void* container);

// The small container: element block, size and the packed capacity word.
// src: reasoned name
struct SmallContainer {
    uint8_t m_pad00[0x20];
    void* m_pData;        // +0x20
    uint32_t m_size28;    // +0x28
    uint32_t m_capacity2c;  // +0x2c (sign bit: inline storage)
};

// Frees the heap block and resets the container to its inline state.
// src: reasoned name
void ClearSmallContainer(SmallContainer* self)
{
    self->m_size28 = 0;

    if ((int32_t)self->m_capacity2c >= 0)
        DAT_14382a4d0.m_vtbl->Free(&DAT_14382a4d0, self->m_pData,
                                   (uint32_t)(self->m_capacity2c & 0x3FFFFFFF) * 16);

    self->m_pData = NULL;
    self->m_capacity2c = 0x80000000;

    FUN_141f782c0(self);
}
}   // namespace f4m_141dfa510

// @f4 0x141dfa580
namespace f4m_141dfa580 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141dfa580(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfa580

// @f4 0x141dfa5d0
namespace f4m_141dfa5d0 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned DAT_145b02960;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;void* field18;ArrayStorage array;void FUN_141f782c0();Owner* FUN_141dfa5d0(unsigned);};Owner* Owner::FUN_141dfa5d0(unsigned flags){array.release(16);FUN_141f782c0();if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(DAT_145b02960);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141dfa5d0

// @f4 0x141dfa670
namespace f4m_141dfa670 {
struct ArrayAllocator
{
    virtual void Destroy();
    virtual void* Allocate(uint32_t bytes);
    virtual void* AllocateBuffer(uint32_t& bytes);
    virtual void FreeBuffer(void* buffer, uint32_t bytes);
    virtual void Free(void* buffer, uint32_t bytes);
};

struct BlockArray
{
    void* entries;
    uint32_t count;
    int32_t capacityAndFlags;

    void FUN_141dfa670(ArrayAllocator* allocator);
};

void BlockArray::FUN_141dfa670(ArrayAllocator* allocator)
{
    int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
        allocator->Free(entries, (capacity & 0x3fffffffu) * 16u);
    entries = 0;
    capacityAndFlags = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141dfa670

// @f4 0x141dfa6e0
namespace f4m_141dfa6e0 {
struct ArrayAllocator
{
    virtual void Reserve();
    virtual void Commit();
    virtual void Allocate();
    virtual void Reallocate();
    virtual void Free(void* memory, uint32_t bytes);
};

extern ArrayAllocator DAT_14382a4d0;

struct InlineArrayStorage
{
    void* entries;
    uint32_t count;
    int32_t capacityAndFlags;
};

void FUN_141dfa6e0(InlineArrayStorage* array)
{
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->count = 0;
    if (capacityAndFlags >= 0)
    {
        ArrayAllocator* allocator = &DAT_14382a4d0;
        allocator->Free(array->entries, (static_cast<uint32_t>(capacityAndFlags) & 0x3fffffffu) * 16u);
    }
    array->entries = 0;
    array->capacityAndFlags = INT_MIN;
}
}   // namespace f4m_141dfa6e0

// @f4 0x141dfa780
namespace f4m_141dfa780 {
// Does nothing (an empty override or callback).
void FUN_141dfa780()
{
}
}   // namespace f4m_141dfa780

// @f4 0x141dfa790
namespace f4m_141dfa790 {
// Does nothing (an empty override or callback).
void FUN_141dfa790()
{
}
}   // namespace f4m_141dfa790

// @f4 0x141dfa7e0
namespace f4m_141dfa7e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dfa7e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfa7e0

// @f4 0x141dfa7f0
namespace f4m_141dfa7f0 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e879c8[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void FUN_1414b01b0(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dfa7f0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* FUN_141dfa7f0()
{
    ConstraintSet141dfa7f0 object;
    object.vftable = DAT_142e842b8;
    FUN_1414b01b0(object.name, 0);
    return DAT_142e879c8;
}
}   // namespace f4m_141dfa7f0

// @f4 0x141dfa880
namespace f4m_141dfa880 {
// The default constructor of hclCompressibleLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (21).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfa880 {
    NameString_141dfa880() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141dfa880   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclCompressibleLinkConstraintSetMx : public hclConstraintSet {
public:
    hclCompressibleLinkConstraintSetMx();
    virtual ~hclCompressibleLinkConstraintSetMx();
};

hclCompressibleLinkConstraintSetMx::hclCompressibleLinkConstraintSetMx()
{
    type = 21;
}
}   // namespace f4m_141dfa880

// @f4 0x141dfa8c0
namespace f4m_141dfa8c0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141dfa8c0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 320);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfa8c0

// @f4 0x141dfa920
namespace f4m_141dfa920 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141dfa920(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 20);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfa920

// @f4 0x141dfa9a0
namespace f4m_141dfa9a0 {
// Allocator interface; only the buffer free (slot 4) is used here.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator shared by Havok arrays.
extern hkMemoryAllocator DAT_14382a4d0;

// Array whose capacity word keeps flag bits at the top; bit 31 means the storage is not owned.
template <class T>
struct hkArray
{
    T* data;
    int size;
    int capacityAndFlags;

    static hkMemoryAllocator* Allocator() { return &DAT_14382a4d0; }

    void ClearAndDeallocate()
    {
        size = 0;
        if (capacityAndFlags >= 0)
            Allocator()->bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

// 20-byte element.
struct SmallRecord
{
    uint8_t bytes[20];
};

// 320-byte element.
struct LargeRecord
{
    uint8_t bytes[320];
};

// Object holding two Havok arrays after its base part.
struct RecordHolder
{
    uint8_t base[0x20];
    hkArray<LargeRecord> largeRecords;  // 0x20
    hkArray<SmallRecord> smallRecords;  // 0x30

    void FUN_141dfa9a0();
};

void FUN_141f782c0(RecordHolder* holder);

// Destructor body: frees both arrays in reverse order, then destroys the base part.
void RecordHolder::FUN_141dfa9a0()
{
    smallRecords.ClearAndDeallocate();
    largeRecords.ClearAndDeallocate();
    FUN_141f782c0(this);
}
}   // namespace f4m_141dfa9a0

// @f4 0x141dfaa40
namespace f4m_141dfaa40 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141dfaa40(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfaa40

// @f4 0x141dfaa90
namespace f4m_141dfaa90 {
void FUN_141dfa9a0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclCompressibleLinkConstraintSetMx; REASONED destroys the object and conditionally releases its storage.
void* DeletehclCompressibleLinkConstraintSetMx(void* object, uint32_t flags) {
    FUN_141dfa9a0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 64 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfaa90

// @f4 0x141dfaaf0
namespace f4m_141dfaaf0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// src: RTTI (class key)
class hclCompressibleLinkConstraintSetMx {
public:
    // class key unknown (no RTTI)
    struct Batch {
        uint8_t data[0x140];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclCompressibleLinkConstraintSetMx::Batch)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dfaaf0

// @f4 0x141dfab40
namespace f4m_141dfab40 {
struct BlockAllocator;

struct AllocationDispatch
{
    void* destroy;
    void* allocate;
    void* resize;
    void* allocateBuffer;
    void (*freeBlock)(BlockAllocator*, void*, int32_t);
};

struct BlockAllocator
{
    const AllocationDispatch* dispatch;
};

struct RecordArray
{
    void* data;
    int32_t count;
    int32_t capacityAndFlags;

    void FUN_141dfab40(BlockAllocator* allocator);
};

void RecordArray::FUN_141dfab40(BlockAllocator* allocator)
{
    count = 0;
    const int32_t storage = capacityAndFlags;
    if (storage >= 0)
    {
        allocator->dispatch->freeBlock(allocator, data, (storage & 0x3fffffff) * 20u);
    }
    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dfab40

// @f4 0x141dfabb0
namespace f4m_141dfabb0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141dfabb0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 320);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfabb0

// @f4 0x141dfac10
namespace f4m_141dfac10 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141dfac10(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 20);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfac10

// @f4 0x141dfaca0
namespace f4m_141dfaca0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141dfaca0;

struct Object_141dfaca0
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char DAT_142e87e38[];

void FUN_141dfaca0(Object_141dfaca0* apArg1)
{
    if (apArg1 != 0)
    {
        apArg1->m10 = 9;
        apArg1->m0 = DAT_142e87e38;
    }
}
}   // namespace f4m_141dfaca0

// @f4 0x141dfacc0
namespace f4m_141dfacc0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dfacc0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfacc0

// @f4 0x141dfacd0
namespace f4m_141dfacd0 {
// src: reasoned name

extern unsigned char DAT_142e87e38[];

void* FUN_141dfacd0()
{
    return DAT_142e87e38;
}
}   // namespace f4m_141dfacd0

// @f4 0x141dface0
namespace f4m_141dface0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
};
extern void* DAT_142e87e38[];

Object* FUN_141dface0(Object* apThis)
{
	apThis->u10 = 9;
	apThis->pVtable = DAT_142e87e38;
	return apThis;
}
}   // namespace f4m_141dface0

// @f4 0x141dfad00
namespace f4m_141dfad00 {
void* FUN_141dfad00(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141dfad00

// @f4 0x141dfad10
namespace f4m_141dfad10 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141dfad10(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfad10

// @f4 0x141dfad60
namespace f4m_141dfad60 {
void FUN_141f82920(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclConvexGeometryShape; REASONED destroys the object and conditionally releases its storage.
void* DeletehclConvexGeometryShape(void* object, uint32_t flags) {
    FUN_141f82920(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 288 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfad60

// @f4 0x141dfadc0
namespace f4m_141dfadc0 {
void FUN_141f82d50();

void FUN_141dfadc0(void)
{
    FUN_141f82d50();
    return;
}
}   // namespace f4m_141dfadc0

// @f4 0x141dfadd0
namespace f4m_141dfadd0 {
struct Context {};

void FUN_141f82dc0(Context* context, const __m128* input, const __m128* lane, uint16_t index,
                   const __m128* first, const __m128* second, __m128* output);

// Runs the helper once per lane of a four-wide vector and gathers the first component of each output.
void FUN_141dfadd0(Context* context, const __m128* input, const __m128* values, const uint16_t* indices,
                   const __m128* first, const __m128* second, __m128* result)
{
    __m128 lane;
    __m128 output[4];

    lane = _mm_shuffle_ps(*values, *values, _MM_SHUFFLE(0, 0, 0, 0));
    FUN_141f82dc0(context, input, &lane, indices[0], first, second, &output[0]);
    lane = _mm_shuffle_ps(*values, *values, _MM_SHUFFLE(1, 1, 1, 1));
    FUN_141f82dc0(context, input + 1, &lane, indices[1], first + 1, second + 1, &output[1]);
    lane = _mm_shuffle_ps(*values, *values, _MM_SHUFFLE(2, 2, 2, 2));
    FUN_141f82dc0(context, input + 2, &lane, indices[2], first + 2, second + 2, &output[2]);
    lane = _mm_shuffle_ps(*values, *values, _MM_SHUFFLE(3, 3, 3, 3));
    FUN_141f82dc0(context, input + 3, &lane, indices[3], first + 3, second + 3, &output[3]);
    *result = _mm_movelh_ps(_mm_unpacklo_ps(output[0], output[1]), _mm_unpacklo_ps(output[2], output[3]));
}
}   // namespace f4m_141dfadd0

// @f4 0x141dfaf40
namespace f4m_141dfaf40 {
struct Context {};

void FUN_141f82dc0(Context* context, const __m128* input, const __m128* lane, uint16_t index,
                   const __m128* first, const __m128* second, __m128* output);

// Runs the helper once per lane of a four-wide vector and gathers the first component of each output.
void FUN_141dfaf40(Context* context, const __m128* input, const __m128* values, const uint16_t* indices,
                   const __m128* first, const __m128* second, __m128* result)
{
    __m128 lane;
    __m128 output[4];

    lane = _mm_shuffle_ps(*values, *values, _MM_SHUFFLE(0, 0, 0, 0));
    FUN_141f82dc0(context, input, &lane, indices[0], first, second, &output[0]);
    lane = _mm_shuffle_ps(*values, *values, _MM_SHUFFLE(1, 1, 1, 1));
    FUN_141f82dc0(context, input + 1, &lane, indices[1], first + 1, second + 1, &output[1]);
    lane = _mm_shuffle_ps(*values, *values, _MM_SHUFFLE(2, 2, 2, 2));
    FUN_141f82dc0(context, input + 2, &lane, indices[2], first + 2, second + 2, &output[2]);
    lane = _mm_shuffle_ps(*values, *values, _MM_SHUFFLE(3, 3, 3, 3));
    FUN_141f82dc0(context, input + 3, &lane, indices[3], first + 3, second + 3, &output[3]);
    *result = _mm_movelh_ps(_mm_unpacklo_ps(output[0], output[1]), _mm_unpacklo_ps(output[2], output[3]));
}
}   // namespace f4m_141dfaf40
