// src/f4staging/f4blk_141e00000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e03000
namespace f4m_141e03000 {
extern "C" void FUN_141f782c0(void* self);
extern "C" void* DAT_14382a4d0;

struct Cls_141e022e0 {
    uint8_t unk00[0x20];
    void* data;
    uint32_t size;
    int32_t capacity;
};

extern "C" void FUN_141e03000(Cls_141e022e0* self)
{
    int32_t cap = self->capacity;
    self->size = 0;
    if (cap >= 0) {
        void* data = self->data;
        uint32_t count = static_cast<uint32_t>(cap & 0x3FFFFFFF);
        void** vtbl = *reinterpret_cast<void***>(&DAT_14382a4d0);
        typedef void (*FreeFn)(void*, void*, uint32_t);
        FreeFn fn = reinterpret_cast<FreeFn>(vtbl[4]);
        fn(&DAT_14382a4d0, data, count * 12);
    }
    self->data = nullptr;
    self->capacity = static_cast<int32_t>(0x80000000U);
    FUN_141f782c0(self);
}
}   // namespace f4m_141e03000

// @f4 0x141e03070
namespace f4m_141e03070 {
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
void FUN_141e03070(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e03070

// @f4 0x141e030c0
namespace f4m_141e030c0 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned DAT_145b02960;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;void* field18;ArrayStorage array;void FUN_141f782c0();Owner* FUN_141e030c0(unsigned);};Owner* Owner::FUN_141e030c0(unsigned flags){array.release(12);FUN_141f782c0();if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(DAT_145b02960);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141e030c0

// @f4 0x141e03160
namespace f4m_141e03160 {
// Allocator interface that frees a block of a known size.
class SizedBlockAllocator {
public:
    virtual ~SizedBlockAllocator();
    virtual void* Allocate(uint32_t size);
    virtual void* Reallocate(void* block, uint32_t oldSize, uint32_t newSize);
    virtual void Unknown3();
    virtual void Deallocate(void* block, uint32_t size);
};

struct Point3Element {
    float x;
    float y;
    float z;
};

// An array of 12-byte elements; the capacity's top bit marks storage the array does not own.
struct Point3Array {
    Point3Element* data;
    uint32_t size;
    uint32_t capacity;
};

// src: reasoned name (empties the array and returns an owned block to the allocator)
void Point3Array_Free(Point3Array* array, SizedBlockAllocator* allocator)
{
    array->size = 0;
    if (!(array->capacity & 0x80000000)) {
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * sizeof(Point3Element));
    }
    array->data = nullptr;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141e03160

// @f4 0x141e031c0
namespace f4m_141e031c0 {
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

void FUN_141e031c0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 12);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e031c0

// @f4 0x141e03240
namespace f4m_141e03240 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f8cb50(void* apThis);

void FUN_141e03240(void* apThis)
{
	if (apThis)
		FUN_141f8cb50(apThis);
}
}   // namespace f4m_141e03240

// @f4 0x141e03260
namespace f4m_141e03260 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e03260(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e03260

// @f4 0x141e03270
namespace f4m_141e03270 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x68];
};

void FUN_141f8cb50(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141e03270()
{
    Result result;
    FUN_141f8cb50(&result, 0);
    return result.value;
}
}   // namespace f4m_141e03270

// @f4 0x141e032d0
namespace f4m_141e032d0 {
// Does nothing (an empty override or callback).
void FUN_141e032d0()
{
}
}   // namespace f4m_141e032d0

// @f4 0x141e032e0
namespace f4m_141e032e0 {
// Does nothing (an empty override or callback).
void FUN_141e032e0()
{
}
}   // namespace f4m_141e032e0

// @f4 0x141e032f0
namespace f4m_141e032f0 {
extern "C" void FUN_1414b01b0(void* p);

// src: RTTI (vtable of the cloth constraint-set base)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual void update() {}
    uint64_t m_padding;
};

// src: RTTI (secondary base of the stretch-link constraint set)
class EmptyBase {
public:
    EmptyBase() { FUN_1414b01b0(this); }
    uint64_t m_padding;
};

// src: RTTI (stretch-link constraint set with per-link maximums)
class hclStretchLinkConstraintSetMx : public hclConstraintSet, public EmptyBase {
public:
    hclStretchLinkConstraintSetMx();
    virtual void update() {}
    uint32_t m_linkCount;
};

hclStretchLinkConstraintSetMx::hclStretchLinkConstraintSetMx() {
    m_linkCount = 15;
}

// src: RTTI (in-place construction of an hclStretchLinkConstraintSetMx)
void FUN_141e032f0(hclStretchLinkConstraintSetMx* p) {
    if (!p) return;
    new (p) hclStretchLinkConstraintSetMx();
}
}   // namespace f4m_141e032f0

// @f4 0x141e03330
namespace f4m_141e03330 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e03330(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e03330

// @f4 0x141e03340
namespace f4m_141e03340 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e8e3a8[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void FUN_1414b01b0(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141e03340 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* FUN_141e03340()
{
    ConstraintSet141e03340 object;
    object.vftable = DAT_142e842b8;
    FUN_1414b01b0(object.name, 0);
    return DAT_142e8e3a8;
}
}   // namespace f4m_141e03340

// @f4 0x141e033d0
namespace f4m_141e033d0 {
// The default constructor of hclStretchLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (15).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e033d0 {
    NameString_141e033d0() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e033d0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclStretchLinkConstraintSetMx : public hclConstraintSet {
public:
    hclStretchLinkConstraintSetMx();
    virtual ~hclStretchLinkConstraintSetMx();
};

hclStretchLinkConstraintSetMx::hclStretchLinkConstraintSetMx()
{
    type = 15;
}
}   // namespace f4m_141e033d0

// @f4 0x141e03410
namespace f4m_141e03410 {
struct _141e03410_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _141e03410_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _141e03410_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141e03410_Alloc*)DAT_14382a4d0)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0xc0);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_141e03410

// @f4 0x141e03470
namespace f4m_141e03470 {
// Allocator interface; slot 4 frees a block of a given size.
class BlockAllocator
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Free(void* memory, int size);
};

extern BlockAllocator DAT_14382a4d0;

// The global allocator the arrays use.
inline BlockAllocator* GetAllocator()
{
    return &DAT_14382a4d0;
}

// Array of 16-byte items; the top bit of capacityAndFlags marks storage the array does not own.
struct ItemArray
{
    void* data;                 // 0x00
    uint32_t size;              // 0x08
    uint32_t capacityAndFlags;  // 0x0c

    static const uint32_t kNotOwned = 0x80000000;
    static const uint32_t kCapacityMask = 0x3fffffff;

    int GetCapacity() const { return (int)(capacityAndFlags & kCapacityMask); }

    void FUN_141e03470();
};

// Empties the array, freeing owned storage, and leaves it without storage.
void ItemArray::FUN_141e03470()
{
    size = 0;
    if (!(capacityAndFlags & kNotOwned))
    {
        GetAllocator()->Free(data, GetCapacity() * 16);
        data = 0;
        capacityAndFlags = kNotOwned;
    }
    else
    {
        data = 0;
        capacityAndFlags = kNotOwned;
    }
}
}   // namespace f4m_141e03470

// @f4 0x141e034f0
namespace f4m_141e034f0 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct Object{void* field00;void* field08;void* field10;void* field18;ArrayStorage first;ArrayStorage second;void FUN_141f782c0();void FUN_141e034f0();};void Object::FUN_141e034f0(){second.release(16);first.release(192);FUN_141f782c0();}
}   // namespace f4m_141e034f0

// @f4 0x141e03590
namespace f4m_141e03590 {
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
void FUN_141e03590(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e03590

// @f4 0x141e035e0
namespace f4m_141e035e0 {
void FUN_141e034f0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclStretchLinkConstraintSetMx; REASONED destroys the object and conditionally releases its storage.
void* DeletehclStretchLinkConstraintSetMx(void* object, uint32_t flags) {
    FUN_141e034f0(object);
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
}   // namespace f4m_141e035e0

// @f4 0x141e03640
namespace f4m_141e03640 {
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
class hclStretchLinkConstraintSetMx {
public:
    // class key unknown (no RTTI)
    struct Batch {
        uint8_t data[0xC0];  // src: reasoned (the size the code uses)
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
void hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclStretchLinkConstraintSetMx::Batch)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141e03640

// @f4 0x141e03690
namespace f4m_141e03690 {
struct Element { void* agent; void* collidable; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_141e03690(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141e03690(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e03690

// @f4 0x141e03710
namespace f4m_141e03710 {
// Havok memory allocator interface; slot 4 frees a buffer of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 192-byte array element.
struct Element192
{
    uint64_t data[24];
};

// hkArray<Element192> (hkArrayBase layout: data, size, capacity with the "don't deallocate" flag in the top bit).
struct Element192Array
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    Element192* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    void FUN_141e03710();
};

// The container heap allocator (hkContainerHeapAllocator::s_alloc).
extern hkMemoryAllocator DAT_14382a4d0;

// Empties the array and returns its buffer to the container heap unless the buffer is not owned.
void Element192Array::FUN_141e03710()
{
    hkMemoryAllocator& allocator = DAT_14382a4d0;
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Element192));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141e03710

// @f4 0x141e03770
namespace f4m_141e03770 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141e03770 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item141e03770 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141e03770 {
    Item141e03770* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_141e03770();
};

// hkArray::clearAndDeallocate.
void HavokArray141e03770::FUN_141e03770()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141e03770*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141e03770)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141e03770

// @f4 0x141e03800
namespace f4m_141e03800 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_14176f4c0(void* apThis);

void FUN_141e03800(void* apThis)
{
	if (apThis)
		FUN_14176f4c0(apThis);
}
}   // namespace f4m_141e03800

// @f4 0x141e03820
namespace f4m_141e03820 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e03820(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e03820

// @f4 0x141e03830
namespace f4m_141e03830 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x218];
};

void FUN_14176f4c0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141e03830()
{
    Result result;
    FUN_14176f4c0(&result, 0);
    return result.value;
}
}   // namespace f4m_141e03830

// @f4 0x141e03870
namespace f4m_141e03870 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141e03870;

struct Object_141e03870
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char DAT_142e8e998[];

void FUN_141e03870(Object_141e03870* apArg1)
{
    if (apArg1 != 0)
    {
        apArg1->m10 = 3;
        apArg1->m0 = DAT_142e8e998;
    }
}
}   // namespace f4m_141e03870

// @f4 0x141e03890
namespace f4m_141e03890 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e03890(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e03890

// @f4 0x141e038a0
namespace f4m_141e038a0 {
// src: reasoned name

extern unsigned char DAT_142e8e998[];

void* FUN_141e038a0()
{
    return DAT_142e8e998;
}
}   // namespace f4m_141e038a0

// @f4 0x141e038b0
namespace f4m_141e038b0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
};
extern void* DAT_142e8e998[];

Object* FUN_141e038b0(Object* apThis)
{
	apThis->u10 = 3;
	apThis->pVtable = DAT_142e8e998;
	return apThis;
}
}   // namespace f4m_141e038b0

// @f4 0x141e038d0
namespace f4m_141e038d0 {
extern void* DAT_142c4a7c0[];

void FUN_141e038d0(void** apObject)
{
	*apObject = DAT_142c4a7c0;
}
}   // namespace f4m_141e038d0

// @f4 0x141e038e0
namespace f4m_141e038e0 {
void* FUN_141e038e0(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141e038e0

// @f4 0x141e038f0
namespace f4m_141e038f0 {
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
void FUN_141e038f0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e038f0

// @f4 0x141e03940
namespace f4m_141e03940 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclTaperedCapsuleShape; REASONED destroys the object and conditionally releases its storage.
void* DeletehclTaperedCapsuleShape(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 176 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e03940

// @f4 0x141e039a0
namespace f4m_141e039a0 {
void FUN_141f8ef90();

void FUN_141e039a0(void)
{
    FUN_141f8ef90();
    return;
}
}   // namespace f4m_141e039a0

// @f4 0x141e039b0
namespace f4m_141e039b0 {
void FUN_141f8e660();

void FUN_141e039b0(void)
{
    FUN_141f8e660();
    return;
}
}   // namespace f4m_141e039b0

// @f4 0x141e039c0
namespace f4m_141e039c0 {
void FUN_141f8e360();

void FUN_141e039c0(void)
{
    FUN_141f8e360();
    return;
}
}   // namespace f4m_141e039c0

// @f4 0x141e039d0
namespace f4m_141e039d0 {
extern char DAT_146573cb0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141e039d0() const;
};

const void* BGSProcedureRangeExecState::FUN_141e039d0() const
{
    return &DAT_146573cb0;
}
}   // namespace f4m_141e039d0

// @f4 0x141e039e0
namespace f4m_141e039e0 {
extern void* DAT_142e8ea30[]; // ??_7hknpBodyReference@@6B@

// src: RTTI (hknpBodyReference, finished in place after loading: only the vtable is set)
struct hknpBodyReference_141e039e0
{
    void** vtable;
};

void FUN_141e039e0(hknpBodyReference_141e039e0* object)
{
    if (object)
        object->vtable = DAT_142e8ea30;
}
}   // namespace f4m_141e039e0

// @f4 0x141e03a00
namespace f4m_141e03a00 {
struct Object_141e03a00
{
    virtual void Call(uint32_t flags); // slot 0

    void FUN_141e03a00();
};

// Calls virtual function 0 with 0.
void Object_141e03a00::FUN_141e03a00()
{
    Call(0);
}
}   // namespace f4m_141e03a00

// @f4 0x141e03a10
namespace f4m_141e03a10 {
// src: reasoned name

extern unsigned char DAT_142e8ea30[];

void* FUN_141e03a10()
{
    return DAT_142e8ea30;
}
}   // namespace f4m_141e03a10

// @f4 0x141e03a20
namespace f4m_141e03a20 {
void* FUN_141e03a20(void* value)
{
    return value;
}
}   // namespace f4m_141e03a20

// @f4 0x141e03a30
namespace f4m_141e03a30 {
struct DispatchObject141e03a30 { const void* dispatch; };
extern const char DAT_142e8ea30[];

DispatchObject141e03a30* FUN_141e03a30(DispatchObject141e03a30* self)
{
    self->dispatch = DAT_142e8ea30;
    return self;
}
}   // namespace f4m_141e03a30

// @f4 0x141e03a40
namespace f4m_141e03a40 {
extern char DAT_142c4a7c0;

void FUN_141e03a40(void *object) {
  *reinterpret_cast<char **>(object) = &DAT_142c4a7c0;
}
}   // namespace f4m_141e03a40

// @f4 0x141e03a50
namespace f4m_141e03a50 {
void* FUN_141e03a50(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141e03a50

// @f4 0x141e03a60
namespace f4m_141e03a60 {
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
void FUN_141e03a60(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e03a60

// @f4 0x141e03ab0
namespace f4m_141e03ab0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141e03ab0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e03ab0

// @f4 0x141e03b20
namespace f4m_141e03b20 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t FUN_1414b01b0(uint64_t);

extern unsigned char DAT_142e8ec08[];

void FUN_141e03b20(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e8ec08);
        FUN_1414b01b0((arg1 + 16));
    }
}
}   // namespace f4m_141e03b20

// @f4 0x141e03b50
namespace f4m_141e03b50 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e03b50(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e03b50

// @f4 0x141e03b60
namespace f4m_141e03b60 {
void FUN_1414b01b0(void*, int);

class hclTransformSetDefinition {
public:
    virtual void Update();
    uint8_t pad8[0x8];
    uint8_t member[16];
};

void* FUN_141e03b60()
{
    hclTransformSetDefinition obj;
    FUN_1414b01b0(obj.member, 0);
    return *(void**)&obj;
}
}   // namespace f4m_141e03b60

// @f4 0x141e03b90
namespace f4m_141e03b90 {
extern void* DAT_142e8ec08[];
void FUN_1414b01b0(void* apThis);

void** FUN_141e03b90(void** apThis)
{
	*apThis = DAT_142e8ec08;
	FUN_1414b01b0(apThis + 2);
	return apThis;
}
}   // namespace f4m_141e03b90

// @f4 0x141e03bc0
namespace f4m_141e03bc0 {
extern void* DAT_142c4a7c0[];
void FUN_1414b01c0(void* apThis);

void FUN_141e03bc0(void** apThis)
{
	FUN_1414b01c0(apThis + 2);
	*apThis = DAT_142c4a7c0;
}
}   // namespace f4m_141e03bc0

// @f4 0x141e03c00
namespace f4m_141e03c00 {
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
void FUN_141e03c00(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e03c00

// @f4 0x141e03c50
namespace f4m_141e03c50 {
struct Object;
struct Result1;
class Type2_58;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
	char pad0c[0x4];
	Member10_Object k10;
};

struct Result1
{
	char pad00[0x58];
	Type2_58* p58;
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int DAT_145b02960;
extern void* DAT_142c4a7c0[];
void FUN_1414b01c0(void*);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* FUN_141e03c50(Object* apThis, unsigned int auiArg1)
{
	FUN_1414b01c0(&apThis->k10);
	apThis->pVtable = DAT_142c4a7c0;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x20;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result1* r1 = (Result1*)TlsGetValue(DAT_145b02960);
	r1->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace f4m_141e03c50

// @f4 0x141e03cd0
namespace f4m_141e03cd0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_1418de700(void* apThis);

void FUN_141e03cd0(void* apThis)
{
	if (apThis)
		FUN_1418de700(apThis);
}
}   // namespace f4m_141e03cd0

// @f4 0x141e03cf0
namespace f4m_141e03cf0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e03cf0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e03cf0

// @f4 0x141e03d00
namespace f4m_141e03d00 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void FUN_1418de700(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141e03d00()
{
    Result result;
    FUN_1418de700(&result, 0);
    return result.value;
}
}   // namespace f4m_141e03d00

// @f4 0x141e03d50
namespace f4m_141e03d50 {
// Does nothing (an empty override or callback).
void FUN_141e03d50()
{
}
}   // namespace f4m_141e03d50

// @f4 0x141e03da0
namespace f4m_141e03da0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e03da0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e03da0

// @f4 0x141e03e10
namespace f4m_141e03e10 {
// The default constructor of hclTransitionConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (8).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e03e10 {
    NameString_141e03e10() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e03e10   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclTransitionConstraintSet : public hclConstraintSet {
public:
    hclTransitionConstraintSet();
    virtual ~hclTransitionConstraintSet();
};

hclTransitionConstraintSet::hclTransitionConstraintSet()
{
    type = 8;
}
}   // namespace f4m_141e03e10

// @f4 0x141e03e50
namespace f4m_141e03e50 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141e03e50 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item141e03e50 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141e03e50 {
    Item141e03e50* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_141e03e50();
};

// hkArray::clearAndDeallocate.
void HavokArray141e03e50::FUN_141e03e50()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141e03e50*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141e03e50)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141e03e50

// @f4 0x141e03ed0
namespace f4m_141e03ed0 {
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
void FUN_141e03ed0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e03ed0

// @f4 0x141e03f20
namespace f4m_141e03f20 {
class HavokHeap
{
public:
    virtual void* BlockAlloc(int32_t size);
    virtual void* BufferAlloc(int32_t& size);
    virtual void BlockFree(void* block, int32_t size);
};

struct HavokThreadMemory
{
    uint8_t routerState[0x58];
    HavokHeap* heap;
};

extern unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hclTransitionConstraintSet
{
    const void* dispatch;
    uint16_t referenceCount;
    uint16_t allocationSize;
    uint8_t transitionState[0x20 - 0xc];
    void* constraints;
    uint32_t constraintCount;
    int32_t capacityAndFlags;
    uint8_t remainingState[0x48 - 0x30];

    void FUN_141f8f650();
    hclTransitionConstraintSet* FUN_141e03f20(uint32_t deleteFlags);
};

hclTransitionConstraintSet* hclTransitionConstraintSet::FUN_141e03f20(uint32_t deleteFlags)
{
    FUN_141f8f650();
    if (deleteFlags & 1)
    {
        const uint16_t storedSize = allocationSize;
        const int32_t size = storedSize == 0xffff ? sizeof(*this) : storedSize;
        HavokThreadMemory* memory = static_cast<HavokThreadMemory*>(TlsGetValue(DAT_145b02960));
        memory->heap->BlockFree(this, size);
    }
    return this;
}
}   // namespace f4m_141e03f20

// @f4 0x141e03f80
namespace f4m_141e03f80 {
// Empties a Havok array of 16-byte elements and gives its buffer back to the allocator (unless the buffer is not
// owned), leaving it with no storage.

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* a_data, int32_t a_numBytes);
};

struct hkVector4
{
	float x, y, z, w;
};

struct hkVector4Array
{
	void FUN_141e03f80(hkMemoryAllocator* a_allocator);

	hkVector4* data;            // 00
	int32_t size;               // 08
	int32_t capacityAndFlags;   // 0C
};

void hkVector4Array::FUN_141e03f80(hkMemoryAllocator* a_allocator)
{
	size = 0;
	if (capacityAndFlags >= 0)
		a_allocator->bufFree(data, (int32_t)((capacityAndFlags & 0x3FFFFFFF) * sizeof(hkVector4)));
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e03f80

// @f4 0x141e03ff0
namespace f4m_141e03ff0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141e03ff0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e03ff0
