// src/f4staging/f4blk_1418d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1418da120
namespace f4m_1418da120 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhkbnpPhysicsInterface; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhkbnpPhysicsInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1418da120

// @f4 0x1418da160
namespace f4m_1418da160 {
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

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* FUN_1418da160(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x28);
    }
    return self;
}
}   // namespace f4m_1418da160

// @f4 0x1418da1a0
namespace f4m_1418da1a0 {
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

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* FUN_1418da1a0(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x28);
    }
    return self;
}
}   // namespace f4m_1418da1a0

// @f4 0x1418da1e0
namespace f4m_1418da1e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;   // memory router TLS slot

class hkMemoryAllocator_1418da1e0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};

struct hkMemoryRouter_1418da1e0
{
    char pad00[0x58];
    hkMemoryAllocator_1418da1e0* heap;   // 0x58
};

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject_1418da1e0 : public hkBaseObject
{
public:
    static void operator delete(void* memory, size_t bytes)
    {
        hkReferencedObject_1418da1e0* object = static_cast<hkReferencedObject_1418da1e0*>(memory);
        int size = object->memSizeAndFlags == 0xffff ? (int)bytes : object->memSizeAndFlags;
        static_cast<hkMemoryRouter_1418da1e0*>(TlsGetValue(DAT_145b02960))->heap->BlockFree(memory, size);
    }

    uint16_t referenceCount;    // 0x08
    uint16_t memSizeAndFlags;   // 0x0A
};

class RefCountedId_1418da1e0 : public hkReferencedObject_1418da1e0
{
public:
    ~RefCountedId_1418da1e0() { uint32_t* p = &id; *p = 0x7fffffff; }
    void* FUN_1418da1e0(uint32_t flags);
    uint32_t id;            // 0x10
};

void* RefCountedId_1418da1e0::FUN_1418da1e0(uint32_t flags)
{
    this->RefCountedId_1418da1e0::~RefCountedId_1418da1e0();
    if (flags & 1)
        operator delete(this, sizeof(RefCountedId_1418da1e0));
    return this;
}
}   // namespace f4m_1418da1e0

// @f4 0x1418da250
namespace f4m_1418da250 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int, unsigned char);

Object* FUN_1418da250(Object* apArg1, unsigned char apArg2)
{
    apArg1->m10 = 0x7fffffff;
    (&apArg1->m0)[0] = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        int value = 0x18;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        ((TlsGetValue(DAT_145b02960, apArg2))->m58)->vf2(apArg1, value);
    }
    return apArg1;
}
}   // namespace f4m_1418da250

// @f4 0x1418da2c0
namespace f4m_1418da2c0 {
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

hkObj* target_1418da2c0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418da2c0

// @f4 0x1418da320
namespace f4m_1418da320 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal3HknpWorldHknpBodyCinfoConstHknpBodyIdSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal3HknpWorldHknpBodyCinfoConstHknpBodyIdSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1418da320

// @f4 0x1418da360
namespace f4m_1418da360 {
extern void* DAT_142d056f8;
extern void* DAT_142c4a7c0;
extern uint32_t DAT_145b02960;
extern void* (__stdcall* DAT_142c175d0)(DWORD);

struct Object2_1418da360
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsData_1418da360
{
    char pad00[0x58];
    Object2_1418da360* allocator58;
};

struct Object_1418da360
{
    void* vtable00;      
    uint16_t unk08;
    uint16_t size0a;     
    uint32_t unk0c;
    void* vtable10;      
};

Object_1418da360* FUN_1418da360(Object_1418da360* object, uint8_t shouldFree)
{
    object->vtable10 = &DAT_142d056f8;
    object->vtable00 = &DAT_142c4a7c0;

    if (shouldFree & 1)
    {
        uint32_t size = 0x18;
        if (object->size0a != 0xffff)
            size = object->size0a;

        TlsData_1418da360* tls = (TlsData_1418da360*)DAT_142c175d0(DAT_145b02960);
        tls->allocator58->unk10(object, size);
    }

    return object;
}
}   // namespace f4m_1418da360

// @f4 0x1418da3d0
namespace f4m_1418da3d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1418d4510(void* self);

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

hkObj* target_1418da3d0(hkObj* self, uint32_t flags) {
    FUN_1418d4510(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418da3d0

// @f4 0x1418da430
namespace f4m_1418da430 {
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

hkObj* target_1418da430(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418da430

// @f4 0x1418da490
namespace f4m_1418da490 {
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

hkObj* target_1418da490(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418da490

// @f4 0x1418da4f0
namespace f4m_1418da4f0 {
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

hkObj* target_1418da4f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418da4f0

// @f4 0x1418da550
namespace f4m_1418da550 {
struct HavokAllocator
{
    virtual ~HavokAllocator();
    virtual void* BlockAllocate(int size);
    virtual void* BufferAllocate(int& size);
    virtual void BufferFree(void* buffer, int size);
    virtual void BlockFree(void* block, int size);
};

struct HavokPointerArray
{
    void** data;
    int32_t size;
    int32_t capacityAndFlags;

    void FUN_1418da550(HavokAllocator& allocator);
};

void HavokPointerArray::FUN_1418da550(HavokAllocator& allocator)
{
    const int32_t flags = capacityAndFlags;
    size = 0;
    if (flags >= 0)
        allocator.BlockFree(data, (flags & 0x3fffffff) * sizeof(*data));

    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1418da550

// @f4 0x1418da5b0
namespace f4m_1418da5b0 {
// Havok memory allocator interface.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

// Havok array of pointers (hkArray<T*>).
struct hkPointerArray
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void** m_data;
    int m_size;               // 0x08
    int m_capacityAndFlags;   // 0x0c

    void FUN_1418da5b0(hkMemoryAllocator& allocator);
};

// Empties the array and returns its buffer to the allocator unless the buffer is not owned.
void hkPointerArray::FUN_1418da5b0(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * (int)sizeof(void*));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1418da5b0

// @f4 0x1418da670
namespace f4m_1418da670 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_1418da670(Allocator& allocator, const Element& value);
};
void Array::FUN_1418da670(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_1418da670

// @f4 0x1418da6c0
namespace f4m_1418da6c0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_1418da6c0(Allocator& allocator, const Element& value);
};
void Array::FUN_1418da6c0(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_1418da6c0

// @f4 0x1418da730
namespace f4m_1418da730 {
class DispatchInterface1418da730_14 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_1418da730(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface1418da730_14*>(arg2)->Invoke();
        *reinterpret_cast<uint32_t*>(arg1 + 0x14) = 0;
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (static_cast<uint32_t>(callResult1) + 1);
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = 1;
    return;
}
}   // namespace f4m_1418da730

// @f4 0x1418da770
namespace f4m_1418da770 {
// Fires a signal slot that is bound to a member of hkbnpPhysicsInterface. This
// pack's RTTI owner string (src: RTTI) puts it at virtual function slot 2 of the
// member slot of the three argument signal carrying a world pointer, a body
// construction info pointer and a body identifier, so this is what a listener's
// slot does when the physics interface reports a body.
//
// What the 23 bytes of this function evidence about the slot:
//   +0x10  a pointer that a signed count is added to: the bound object.
//   +0x18  the address actually called, taken straight out of memory. A call
//          through the object's own table would read the table first, so this is a
//          per slot callable - which is why the pack lists no callees.
//   +0x20  a signed 32 bit value, sign extended before the add: the adjustment
//          applied to the bound object, so the callable is entered with the
//          adjusted address rather than with this object.
//   +0x08  is never read here, so only that something sits between the table
//          pointer and the bound object is implied, not what it holds.
// The slot holds three separate fields rather than one pointer to member: that
// representation keeps the adjustment below the function address, and here the
// adjustment sits above it.
//
// The frame is 32 bytes of call home space and nothing else, and the callable is
// entered with a real call rather than the tail jump this body would otherwise
// allow. That is the by value handle: a class typed argument of register size keeps
// the call a call while the value itself never leaves its register. The owner string
// names that argument as a struct type, and the frame is where even that shows.
//
// The callable's later arguments, and so this function's own, are entered in the
// registers they arrived in - nothing here reads or writes them - so their types
// come from the signal the owner string names, and the bytes pin only that each is
// passed in a register and unread here. They are spelled as that string spells them,
// a class for the world and a struct for the body identifier and the construction
// info, which is a claim about the signature rather than about the code: the two
// spellings compile alike here.
//
// Nothing about hkbnpPhysicsInterface enters this function: the bound object is
// reached through the slot and never cast, and the payload is only forwarded. A slot
// bound to any other class, fired with the same payload, is the same function.

class hknpWorld;
struct hknpBodyCinfo;

// The body identifier the signal carries. Register sized and passed by value, and
// not read here, so nothing about its layout is evidenced beyond that.
struct hknpBodyId
{
    unsigned int value;
};

// A three argument signal slot. The bound object's address is held as bytes because
// the value above the callable is a signed byte adjustment applied to it.
struct hkSignalMemberSlot3
{
    typedef void (*hkSignalSlotFn)(void* object, hknpWorld* world, const hknpBodyCinfo* cinfo,
                                   hknpBodyId bodyId);

    void FUN_1418da770(hknpWorld* world, const hknpBodyCinfo* cinfo, hknpBodyId bodyId);

    void* m_table;              // +0x00  where this slot's own table pointer sits: the owner string
                                //        puts this function at virtual function slot 2
    void* m_next;               // +0x08  not touched by this function
    char* m_object;             // +0x10  the bound object
    hkSignalSlotFn m_function;  // +0x18  the callable
    int m_offset;               // +0x20  signed adjustment to m_object
};

void hkSignalMemberSlot3::FUN_1418da770(hknpWorld* world, const hknpBodyCinfo* cinfo, hknpBodyId bodyId)
{
    m_function(m_object + m_offset, world, cinfo, bodyId);
}
}   // namespace f4m_1418da770

// @f4 0x1418da790
namespace f4m_1418da790 {
// Fires a signal slot that is bound to a member of hkbnpPhysicsInterface. This
// pack's RTTI owner string (src: RTTI) puts it at virtual function slot 2 of the
// member slot of the two argument signal carrying a world pointer and a constraint
// identifier, so this is what a listener's slot does when the physics interface
// reports a constraint.
//
// The slot, as evidenced by these 23 bytes:
//   +0x10  a pointer that a signed count is added to: the bound object.
//   +0x18  the address actually called, taken straight out of memory. A call
//          through the object's own table would read the table first, so this is a
//          per slot callable - which is why the pack lists no callees.
//   +0x20  a signed 32 bit value, sign extended before the add: the adjustment
//          applied to the bound object, so the callable is entered with the
//          adjusted address rather than with this object.
//   +0x08  is never read here, so only that something sits between the table
//          pointer and the bound object is implied, not what it holds.
// The slot holds three separate fields rather than one pointer to member: that
// representation keeps the adjustment below the function address, and here the
// adjustment sits above it.
//
// The frame is 32 bytes of call home space and nothing else, and the callable is
// entered with a real call rather than the tail jump this body would otherwise
// allow. That is the by value handle: a class typed argument of register size keeps
// the call a call while the value itself never leaves its register. The owner string
// names that argument as a struct template over a single unsigned integer and a
// constraint identifier discriminant; only "a struct of register size, passed by
// value, unread here" is evidenced, and the frame is where even that shows.
//
// Nothing about the receiving class enters this function - the bound object is
// reached through the slot, never cast - which is what lets one shape of code serve
// slots bound to different classes. The world pointer is spelled a class and the
// handle a struct because that is how the owner string encodes them, which is a
// claim about the signature rather than about the code: the two spellings compile
// alike here.

class hknpWorld;

// The constraint identifier the signal carries: one unsigned integer, named for the
// discriminant the handle in the owner string is specialised on.
struct hknpConstraintId
{
    unsigned int value;
};

// A two argument signal slot bound to a member of hkbnpPhysicsInterface.
struct hkPhysicsConstraintSlot2
{
    typedef void (*hkSignalSlotFn)(void* object, hknpWorld* world, hknpConstraintId constraintId);

    void FUN_1418da790(hknpWorld* world, hknpConstraintId constraintId);

    void* m_table;              // +0x00  where this slot's own table pointer sits: the owner string
                                //        puts this function at virtual function slot 2
    void* m_next;               // +0x08  not touched by this function
    char* m_object;             // +0x10  the bound object
    hkSignalSlotFn m_function;  // +0x18  the callable
    int m_offset;               // +0x20  signed adjustment to m_object
};

void hkPhysicsConstraintSlot2::FUN_1418da790(hknpWorld* world, hknpConstraintId constraintId)
{
    m_function(m_object + m_offset, world, constraintId);
}
}   // namespace f4m_1418da790

// @f4 0x1418da7b0
namespace f4m_1418da7b0 {
// Fires a signal slot that is bound to a member of hkbnpPhysicsInterface. This
// pack's RTTI owner string (src: RTTI) puts it at virtual function slot 2 of the
// member slot of the two argument signal carrying a world pointer and a body
// identifier, so this is what a listener's slot does when the physics interface
// reports a body.
//
// The slot, as evidenced by these 23 bytes:
//   +0x10  a pointer that a signed count is added to: the bound object.
//   +0x18  the address actually called, taken straight out of memory. A call
//          through the object's own table would read the table first, so this is a
//          per slot callable - which is why the pack lists no callees.
//   +0x20  a signed 32 bit value, sign extended before the add: the adjustment
//          applied to the bound object, so the callable is entered with the
//          adjusted address rather than with this object.
//   +0x08  is never read here, so only that something sits between the table
//          pointer and the bound object is implied, not what it holds.
// The slot holds three separate fields rather than one pointer to member: that
// representation keeps the adjustment below the function address, and here the
// adjustment sits above it.
//
// The frame is 32 bytes of call home space and nothing else, and the callable is
// entered with a real call rather than the tail jump this body would otherwise
// allow. That is the by value handle: a class typed argument of register size keeps
// the call a call while the value itself never leaves its register. The owner string
// names that argument as a struct type, and the frame is where even that shows;
// nothing here reads it, so its layout is not evidenced beyond being a struct of
// register size passed by value.
//
// Nothing about the receiving class enters this function - the bound object is
// reached through the slot, never cast, and the payload is only forwarded - so the
// code a slot bound to a physics interface emits is the code a slot bound to any
// other class emits with the same payload. The world pointer is spelled a class and
// the body identifier a struct because that is how the owner string encodes them,
// which is a claim about the signature rather than about the code: the two spellings
// compile alike here.

class hknpWorld;

// The body identifier the signal carries.
struct hknpBodyId
{
    unsigned int value;
};

// A two argument signal slot bound to a member of hkbnpPhysicsInterface.
struct hkPhysicsBodySlot2
{
    typedef void (*hkSignalSlotFn)(void* object, hknpWorld* world, hknpBodyId bodyId);

    void FUN_1418da7b0(hknpWorld* world, hknpBodyId bodyId);

    void* m_table;              // +0x00  where this slot's own table pointer sits: the owner string
                                //        puts this function at virtual function slot 2
    void* m_next;               // +0x08  not touched by this function
    char* m_object;             // +0x10  the bound object
    hkSignalSlotFn m_function;  // +0x18  the callable
    int m_offset;               // +0x20  signed adjustment to m_object
};

void hkPhysicsBodySlot2::FUN_1418da7b0(hknpWorld* world, hknpBodyId bodyId)
{
    m_function(m_object + m_offset, world, bodyId);
}
}   // namespace f4m_1418da7b0

// @f4 0x1418da7f0
namespace f4m_1418da7f0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1418da7f0();
};

void BufferStub::FUN_1418da7f0()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1418da7f0

// @f4 0x1418da850
namespace f4m_1418da850 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1418da850();
};

void BufferStub::FUN_1418da850()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1418da850

// @f4 0x1418da910
namespace f4m_1418da910 {
// src: PC_PDB_2019 (hkbPhysicsInterface), 24 bytes
class hkbPhysicsInterface {
public:
    virtual void endFrame();
};

// The base physics interface has nothing to finish.
// src: PC_PDB_2019 0x1418da910
void hkbPhysicsInterface::endFrame()
{
}
}   // namespace f4m_1418da910

// @f4 0x1418dab00
namespace f4m_1418dab00 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};


void FUN_1418dab00(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    apArg1->vf14(apArg2, apArg4, apArg4);
}
}   // namespace f4m_1418dab00

// @f4 0x1418dab10
namespace f4m_1418dab10 {
class hkReferencedObject;
class hkLocalFrame;

// src: PC_PDB_2019 (hkbPhysicsInterface), 24 bytes
class hkbPhysicsInterface {
protected:
    virtual const hkLocalFrame* getRigidBodyLocalFrameImpl(hkReferencedObject* rigidBody) const;
};

// The base physics interface has no local frame for a rigid body.
// src: PC_PDB_2019 0x1418dab10
const hkLocalFrame* hkbPhysicsInterface::getRigidBodyLocalFrameImpl(hkReferencedObject* rigidBody) const
{
    return NULL;
}
}   // namespace f4m_1418dab10

// @f4 0x1418dab20
namespace f4m_1418dab20 {
// src: PC_PDB_2019 0x1418dab20  int hkArrayBase<hkbnpRefCountedId<hknpBodyId>*>::FUN_1418dab20() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_1418dab20() const;
};

int hkArrayBase::FUN_1418dab20() const
{
    return size;
}
}   // namespace f4m_1418dab20

// @f4 0x1418dab30
namespace f4m_1418dab30 {
// src: PC_PDB_2019 0x1418dab30  int hkArrayBase<hkbnpRefCountedId<hknpBodyId>*>::FUN_1418dab30() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_1418dab30() const;
};

int hkArrayBase::FUN_1418dab30() const
{
    return size;
}
}   // namespace f4m_1418dab30

// @f4 0x1418dacc0
namespace f4m_1418dacc0 {
// The grouped collision filter defers to the type-specific filter.
// src: PC_PDB_2019 0x1418dacc0
extern "C" bool FUN_1418dacc0()
{
    return true;
}
}   // namespace f4m_1418dacc0

// @f4 0x1418dacd0
namespace f4m_1418dacd0 {
// The grouped collision filter defers to the type-specific filter.
// src: PC_PDB_2019 0x1418dacd0
extern "C" bool FUN_1418dacd0()
{
    return true;
}
}   // namespace f4m_1418dacd0

// @f4 0x1418dad50
namespace f4m_1418dad50 {
struct hknpMotionId {
    uint32_t m_value;

    uint32_t value() const { return m_value; }
};

struct hknpMotion {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint16_t unk3C;
    uint8_t unk3E;
    uint8_t m_isAllocated;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    const T& operator[](int32_t index) const { return m_data[index]; }
};

class hknpMotionManager {
public:
    void* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    uint8_t m_motionBufferIsUserOwned;
    uint8_t pad19;
    uint16_t pad1A;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    uint32_t m_numAllocatedMotions;
    uint32_t m_numMarkedMotions;
    uint32_t m_peakMotionIndex;

    unsigned int isMotionValid(hknpMotionId id) const;
};

// src: PC_PDB_2019 0x1418dad50
unsigned int hknpMotionManager::isMotionValid(hknpMotionId id) const {
    if (id.value() <= m_peakMotionIndex) {
        if (m_motions[static_cast<int32_t>(id.value())].m_isAllocated != 0) {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_1418dad50

// @f4 0x1418dad80
namespace f4m_1418dad80 {
struct FUN_1403df2a0_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct FUN_1403df2a0_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int FUN_1418dad80(FUN_1403df2a0_Self* self, FUN_1403df2a0_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1418dad80

// @f4 0x1418dadc0
namespace f4m_1418dadc0 {
struct FUN_1403df2a0_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct FUN_1403df2a0_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int FUN_1418dadc0(FUN_1403df2a0_Self* self, FUN_1403df2a0_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1418dadc0

// @f4 0x1418dae00
namespace f4m_1418dae00 {
struct FUN_1403df2a0_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct FUN_1403df2a0_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int FUN_1418dae00(FUN_1403df2a0_Self* self, FUN_1403df2a0_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1418dae00

// @f4 0x1418dae40
namespace f4m_1418dae40 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct Cls_1418dae40 {
    uint8_t unk00[0x88];
    uint8_t critSection[0x50];
    uint8_t unkD8;
    uint8_t flagD9;
};

extern "C" bool FUN_1418dae40(Cls_1418dae40* self)
{
    EnterCriticalSection(&self->critSection);
    uint8_t v = self->flagD9;
    bool result = (v == 0);
    if (v == 0) {
        self->flagD9 = 1;
    }
    LeaveCriticalSection(&self->critSection);
    return result;
}
}   // namespace f4m_1418dae40

// @f4 0x1418daea0
namespace f4m_1418daea0 {
// FUN_1418daea0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1418daea0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1418daea0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1418daea0(const uint64_t& t);
}   // namespace f4m_1418daea0

// @f4 0x1418daf00
namespace f4m_1418daf00 {
// FUN_1418daf00: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1418daf00(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1418daf00(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1418daf00(const uint64_t& t);
}   // namespace f4m_1418daf00

// @f4 0x1418dafc0
namespace f4m_1418dafc0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1418dafc0(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1418dafc0
