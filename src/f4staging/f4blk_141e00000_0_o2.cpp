// src/f4staging/f4blk_141e00000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>

// @f4 0x141e00000
namespace f4m_141e00000 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void FUN_141769e30(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141e00000()
{
    Result result;
    FUN_141769e30(&result, 0);
    return result.value;
}
}   // namespace f4m_141e00000

// @f4 0x141e000b0
namespace f4m_141e000b0 {
// Does nothing (an empty override or callback).
void FUN_141e000b0()
{
}
}   // namespace f4m_141e000b0

// @f4 0x141e000c0
namespace f4m_141e000c0 {
// Does nothing (an empty override or callback).
void FUN_141e000c0()
{
}
}   // namespace f4m_141e000c0

// @f4 0x141e000d0
namespace f4m_141e000d0 {
// Does nothing (an empty override or callback).
void FUN_141e000d0()
{
}
}   // namespace f4m_141e000d0

// @f4 0x141e000e0
namespace f4m_141e000e0 {
// Does nothing (an empty override or callback).
void FUN_141e000e0()
{
}
}   // namespace f4m_141e000e0

// @f4 0x141e000f0
namespace f4m_141e000f0 {
// Does nothing (an empty override or callback).
void FUN_141e000f0()
{
}
}   // namespace f4m_141e000f0

// @f4 0x141e00100
namespace f4m_141e00100 {
// Does nothing (an empty override or callback).
void FUN_141e00100()
{
}
}   // namespace f4m_141e00100

// @f4 0x141e00110
namespace f4m_141e00110 {
// Does nothing (an empty override or callback).
void FUN_141e00110()
{
}
}   // namespace f4m_141e00110

// @f4 0x141e00120
namespace f4m_141e00120 {
void FUN_141e004f0();

void FUN_141e00120(void)
{
    FUN_141e004f0();
    return;
}
}   // namespace f4m_141e00120

// @f4 0x141e00130
namespace f4m_141e00130 {
// Does nothing (an empty override or callback).
void FUN_141e00130()
{
}
}   // namespace f4m_141e00130

// @f4 0x141e00140
namespace f4m_141e00140 {
// Does nothing (an empty override or callback).
void FUN_141e00140()
{
}
}   // namespace f4m_141e00140

// @f4 0x141e00150
namespace f4m_141e00150 {
// Does nothing (an empty override or callback).
void FUN_141e00150()
{
}
}   // namespace f4m_141e00150

// @f4 0x141e00160
namespace f4m_141e00160 {
uint64_t FUN_1414b01b0(uint64_t);

extern unsigned char DAT_142e8b898[];

void FUN_141e00160(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 0x30) - 0x30) = reinterpret_cast<uintptr_t>(DAT_142e8b898);
        FUN_1414b01b0((arg1 + 0x30));
    }
}
}   // namespace f4m_141e00160

// @f4 0x141e00190
namespace f4m_141e00190 {
struct Object_141e00190
{
    virtual void Call(uint32_t flags); // slot 0

    void FUN_141e00190();
};

// Calls virtual function 0 with 0.
void Object_141e00190::FUN_141e00190()
{
    Call(0);
}
}   // namespace f4m_141e00190

// @f4 0x141e001a0
namespace f4m_141e001a0 {
void FUN_1414b01b0(void* object, int value);

class hclSimClothData
{
public:
    virtual void unknown000();
    uint8_t unknown008[0x28];
    uint8_t unknown030[0x150];
};

uint64_t FUN_141e001a0()
{
    hclSimClothData data;
    FUN_1414b01b0(data.unknown030, 0);
    return *(uint64_t*)&data;
}
}   // namespace f4m_141e001a0

// @f4 0x141e00300
namespace f4m_141e00300 {
struct Member30
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Member30 k30;
};
extern void* DAT_142e8b898[];
void FUN_1414b01b0(void* apThis);

Object* FUN_141e00300(Object* apThis)
{
	apThis->pVtable = DAT_142e8b898;
	FUN_1414b01b0(&apThis->k30);
	return apThis;
}
}   // namespace f4m_141e00300

// @f4 0x141e00330
namespace f4m_141e00330 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141e00330(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e00330

// @f4 0x141e00390
namespace f4m_141e00390 {
struct TargetArray {
    void* data;
    uint32_t unused;
    int32_t count;
};

struct AllocFunctor {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void Release(void* block, uint32_t byteCount) = 0;
};

extern char DAT_14382a4d0[8];

void FUN_141e00390(TargetArray* array)
{
    int32_t count = array->count;
    array->unused = 0;

    if (count >= 0) {
        reinterpret_cast<AllocFunctor&>(DAT_14382a4d0).Release(array->data, ((uint32_t)count & 0x3fffffff) * 8);
        array->data = 0;
        array->count = (int32_t)0x80000000;
    } else {
        array->data = 0;
        array->count = (int32_t)0x80000000;
    }
}
}   // namespace f4m_141e00390

// @f4 0x141e003f0
namespace f4m_141e003f0 {
struct ScratchAllocator
{
    virtual ~ScratchAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern ScratchAllocator DAT_14382a4d0;

struct ScratchArray
{
    void* entries;
    uint32_t size;
    int32_t capacityAndFlags;

    void FUN_141e003f0();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    ScratchAllocator* allocator = &DAT_14382a4d0;
    allocator->Release(buffer, bytes);
}

void ScratchArray::FUN_141e003f0()
{
    int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        ReleaseScratchBuffer(entries, (capacity & 0x3fffffff) * 8u);
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e003f0

// @f4 0x141e00450
namespace f4m_141e00450 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141e00450(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e00450

// @f4 0x141e004f0
namespace f4m_141e004f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_14382a4d0[];

void FUN_141e004f0(Object* apArg1)
{
    int value = apArg1->m24;
    apArg1->m20 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m18, (value & 0x3fffffff) * 0x40);
    }
    apArg1->m18 = 0;
    apArg1->m24 = 0x80000000;
    int value2 = (&apArg1->m14)[0];
    apArg1->m10 = 0;
    if (value2 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m8, (value2 & 0x3fffffff) * 4);
    }
    (&apArg1->m14)[0] = 0x80000000;
    apArg1->m8 = 0;
}
}   // namespace f4m_141e004f0

// @f4 0x141e005e0
namespace f4m_141e005e0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141e005e0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace f4m_141e005e0

// @f4 0x141e00620
namespace f4m_141e00620 {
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
void FUN_141e00620(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e00620

// @f4 0x141e00670
namespace f4m_141e00670 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void FUN_141e004f0(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* FUN_141e00670(void* p, uint32_t flags) {
    FUN_141e004f0(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
        r->m_heap->blockFree(p, 0x28);
    }
    return p;
}
}   // namespace f4m_141e00670

// @f4 0x141e006c0
namespace f4m_141e006c0 {
void FUN_141ec1b40(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSimClothData; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSimClothData(void* object, uint32_t flags) {
    FUN_141ec1b40(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 384 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e006c0

// @f4 0x141e00720
namespace f4m_141e00720 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_141e00720(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141e00720(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e00720

// @f4 0x141e00780
namespace f4m_141e00780 {
typedef void* Element;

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
    void FUN_141e00780(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141e00780(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e00780

// @f4 0x141e007e0
namespace f4m_141e007e0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_141e007e0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141e007e0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e007e0

// @f4 0x141e00840
namespace f4m_141e00840 {
class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

struct ArrayStorage
{
    void* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void FUN_141e00840(ArrayStorage* array, MemoryAllocator* allocator)
{
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->count = 0;
    if (capacityAndFlags >= 0)
        allocator->BufferFree(array->entries, (capacityAndFlags & 0x3fffffff) * 16);

    array->entries = 0;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e00840

// @f4 0x141e008e0
namespace f4m_141e008e0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141e008e0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e008e0

// @f4 0x141e00940
namespace f4m_141e00940 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141e00940(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e00940

// @f4 0x141e009a0
namespace f4m_141e009a0 {
// The engine's memory manager virtual table; Deallocate is its fifth slot.  src: reasoned name
struct MemoryManagerVtbl {
    void (*unknown00)();  // 0x00
    void (*unknown08)();  // 0x08
    void (*unknown10)();  // 0x10
    void (*unknown18)();  // 0x18
    void (*Deallocate)(void* self, void* block, uint32_t size);  // 0x20
};

extern "C" uint8_t DAT_14382a4d0[];  // the memory manager object (its vtable pointer comes first)

// A heap block with its element count and a capacity whose top bit marks an owned block.  src: reasoned name
struct Buffer {
    void* data;        // 0x00
    int32_t count;     // 0x08
    int32_t capacity;  // 0x0c
};

// Releases the block when the capacity says it is owned.  src: reasoned name
void Buffer_Clear(Buffer* self)
{
    self->count = 0;
    if (self->capacity >= 0) {
        uint32_t elements = (uint32_t)self->capacity & 0x3fffffff;
        (*(MemoryManagerVtbl**)DAT_14382a4d0)->Deallocate(DAT_14382a4d0, self->data, elements * 8);
        self->data = NULL;
        self->capacity = (int32_t)0x80000000u;
        return;
    }
    self->data = NULL;
    self->capacity = (int32_t)0x80000000u;
}
}   // namespace f4m_141e009a0

// @f4 0x141e00a00
namespace f4m_141e00a00 {
struct Allocator_141e00a00
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern Allocator_141e00a00 DAT_14382a4d0;

inline Allocator_141e00a00& GetAllocator_141e00a00()
{
    return DAT_14382a4d0;
}

// An array of 16-byte items.
struct Array_141e00a00
{
    void FUN_141e00a00();

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C, negative when the storage is not owned
};

// Empties the array and frees its storage.
void Array_141e00a00::FUN_141e00a00()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        GetAllocator_141e00a00().Free(data, (capacityAndFlags & 0x3FFFFFFF) * 16);
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e00a00

// @f4 0x141e00ac0
namespace f4m_141e00ac0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141e254d0(void* apThis);

void FUN_141e00ac0(void* apThis)
{
	if (apThis)
		FUN_141e254d0(apThis);
}
}   // namespace f4m_141e00ac0

// @f4 0x141e00ae0
namespace f4m_141e00ae0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e00ae0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e00ae0

// @f4 0x141e00af0
namespace f4m_141e00af0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x68];
};

void FUN_141e254d0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141e00af0()
{
    Result result;
    FUN_141e254d0(&result, 0);
    return result.value;
}
}   // namespace f4m_141e00af0

// @f4 0x141e00b30
namespace f4m_141e00b30 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t FUN_1414b01b0(uint64_t);

extern unsigned char DAT_142e8bc48[];

void FUN_141e00b30(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e8bc48);
        FUN_1414b01b0((arg1 + 16));
    }
}
}   // namespace f4m_141e00b30

// @f4 0x141e00b60
namespace f4m_141e00b60 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e00b60(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e00b60

// @f4 0x141e00b70
namespace f4m_141e00b70 {
extern "C" void FUN_1414b01b0(void* self, void* a);
extern "C" uint8_t DAT_142e8bc48[];

struct Cls_141e00b70 {
    void* vftable;
    uint8_t unk08[0x28];
};

extern "C" void* FUN_141e00b70()
{
    Cls_141e00b70 obj;
    obj.vftable = DAT_142e8bc48;
    FUN_1414b01b0(&obj.unk08[8], nullptr);
    return obj.vftable;
}
}   // namespace f4m_141e00b70

// @f4 0x141e00ba0
namespace f4m_141e00ba0 {
extern void* DAT_142e8bc48[];
void FUN_1414b01b0(void* apThis);

void** FUN_141e00ba0(void** apThis)
{
	*apThis = DAT_142e8bc48;
	FUN_1414b01b0(apThis + 2);
	return apThis;
}
}   // namespace f4m_141e00ba0

// @f4 0x141e00bd0
namespace f4m_141e00bd0 {
extern const unsigned char DAT_142e8bc48[];
extern const unsigned char DAT_142c4a7c0[];
extern unsigned __int64 DAT_14382a4d0;
extern "C" void FUN_1414b01c0(void* name);

// Havok memory allocator: bufFree is the fifth virtual, at offset 0x20.  // src: PDB 1.10.155
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hclSimClothPose  // src: PDB 1.10.155
struct hclSimClothPose
{
    const unsigned char* __vftable;   // 0x00
    unsigned __int64 reserved;        // 0x08
    char* m_name;                     // 0x10
    void* m_positionsData;            // 0x18
    int m_positionsSize;              // 0x20
    int m_capacityAndFlags;           // 0x24
};

// hclSimClothPose::~hclSimClothPose  // src: PDB 1.10.155
void FUN_141e00bd0(hclSimClothPose* self)
{
    self->__vftable = DAT_142e8bc48;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    int capacity = self->m_capacityAndFlags;
    self->m_positionsSize = 0;
    if (capacity >= 0)
    {
        hkMemoryAllocator& allocator = *(hkMemoryAllocator*)&DAT_14382a4d0;
        allocator.bufFree(self->m_positionsData, (capacity & 0x3FFFFFFF) * 16);
    }
    self->m_positionsData = nullptr;
    self->m_capacityAndFlags = 0x80000000;
    FUN_1414b01c0(&self->m_name);
    self->__vftable = DAT_142c4a7c0;
}
}   // namespace f4m_141e00bd0

// @f4 0x141e00c50
namespace f4m_141e00c50 {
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
void FUN_141e00c50(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e00c50

// @f4 0x141e00ca0
namespace f4m_141e00ca0 {
void FUN_141e00bd0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSimClothPose; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSimClothPose(void* object, uint32_t flags) {
    FUN_141e00bd0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 40 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e00ca0

// @f4 0x141e00d30
namespace f4m_141e00d30 {
// Does nothing (an empty override or callback).
void FUN_141e00d30()
{
}
}   // namespace f4m_141e00d30

// @f4 0x141e00d80
namespace f4m_141e00d80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e00d80(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e00d80

// @f4 0x141e00df0
namespace f4m_141e00df0 {
// The default constructor of hclSimpleMeshBoneDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (17).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e00df0 {
    NameString_141e00df0() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141e00df0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclSimpleMeshBoneDeformOperator : public hclOperator {
public:
    hclSimpleMeshBoneDeformOperator();
    virtual ~hclSimpleMeshBoneDeformOperator();
};

hclSimpleMeshBoneDeformOperator::hclSimpleMeshBoneDeformOperator()
{
    type = 17;
}
}   // namespace f4m_141e00df0

// @f4 0x141e00e30
namespace f4m_141e00e30 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141e00e30(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141e00e30

// @f4 0x141e00f60
namespace f4m_141e00f60 {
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
void FUN_141e00f60(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e00f60

// @f4 0x141e00fb0
namespace f4m_141e00fb0 {
void FUN_141e00ea0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSimpleMeshBoneDeformOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSimpleMeshBoneDeformOperator(void* object, uint32_t flags) {
    FUN_141e00ea0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 72 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e00fb0
