// src/f4staging/f4blk_141dc0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include "havok_base.h"

// @f4 0x141dcd070
namespace f4m_141dcd070 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// src: RTTI (class key)
class hknpCharacterRigidBody {
public:
    // class key unknown (no RTTI)
    struct ContactPointInfo {
        uint8_t data[0x40];  // src: reasoned (the size the code uses)
    };
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpCharacterRigidBody::ContactPointInfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpCharacterRigidBody::ContactPointInfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dcd070

// @f4 0x141dcd130
namespace f4m_141dcd130 {
class NiObject;
void FUN_141b94ee0(NiObject* object);

// The base of the scene objects.  src: modding community (base class name)
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) NiObject {
public:
    NiObject() { FUN_141b94ee0(this); }

    virtual void Unknown0();

    uint64_t unk08;
};

// How many character rigid bodies have been created.
extern uint32_t DAT_146577360;

// The rigid body of a character controller.  src: RTTI
class bhkCharacterRigidBody : public NiObject {
public:
    bhkCharacterRigidBody();

    virtual void Unknown0();

    void* unk10;
};

// src: RTTI (the vtable this constructor installs)
bhkCharacterRigidBody::bhkCharacterRigidBody() : unk10(0)
{
    ++DAT_146577360;
}
}   // namespace f4m_141dcd130

// @f4 0x141dcd160
namespace f4m_141dcd160 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141a712f0(ConstructedObject* object);

extern const char DAT_142e441d8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141dcd160(ConstructedObject* object)
{
    FUN_141a712f0(object);
    object->vtable = &DAT_142e441d8;
    return object;
}
}   // namespace f4m_141dcd160

// @f4 0x141dcd1c0
namespace f4m_141dcd1c0 {
struct SolverBlock
{
    float coefficients[16];
};

struct ScratchSlab;

struct ThreadScratchAllocator
{
    void** dispatch;
    ScratchSlab* activeSlab;
    int32_t smallAllocationLimit;
    char* cursor;
    char* slabLimit;
    char* slabStart;
};

struct HeapAllocator
{
    virtual ~HeapAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern unsigned long DAT_145b02960;
extern HeapAllocator DAT_14382a4d0;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
void FUN_141507190(ThreadScratchAllocator* allocator, char* memory, int32_t bytes);

struct SolverBuffer
{
    SolverBlock* blocks;
    int32_t count;
    int32_t capacityAndFlags;
    SolverBlock* scratchBlocks;
    int32_t scratchCount;

    void FUN_141dcd1c0();
};

void SolverBuffer::FUN_141dcd1c0()
{
    SolverBlock* scratch = scratchBlocks;
    if (scratch == blocks)
        count = 0;

    const int32_t bytes = (scratchCount * static_cast<int32_t>(sizeof(SolverBlock)) + 127) & ~127;
    ThreadScratchAllocator* allocator = static_cast<ThreadScratchAllocator*>(TlsGetValue(DAT_145b02960));
    const int32_t alignedBytes = (bytes + 15) & ~15;
    char* memory = reinterpret_cast<char*>(scratch);
    if (bytes <= allocator->smallAllocationLimit && memory + alignedBytes == allocator->cursor && allocator->slabStart != memory)
        allocator->cursor = memory;
    else
        FUN_141507190(allocator, memory, alignedBytes);

    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HeapAllocator* heap = &DAT_14382a4d0;
        heap->BufferFree(blocks, (capacity & 0x3fffffff) * sizeof(SolverBlock));
    }
    blocks = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dcd1c0

// @f4 0x141dcd2a0
namespace f4m_141dcd2a0 {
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* FUN_141dcd2a0()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace f4m_141dcd2a0

// @f4 0x141dcd2d0
namespace f4m_141dcd2d0 {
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
void FUN_141dcd2d0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace f4m_141dcd2d0

// @f4 0x141dcd310
namespace f4m_141dcd310 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141dcd310(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141dcd310

// @f4 0x141dcd350
namespace f4m_141dcd350 {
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
void FUN_141dcd350(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dcd350

// @f4 0x141dcd3d0
namespace f4m_141dcd3d0 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfbhkCharRigidBodyController; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfbhkCharRigidBodyController(void* object, uint32_t flags) {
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
}   // namespace f4m_141dcd3d0

// @f4 0x141dcd410
namespace f4m_141dcd410 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141dc9ab0(void*, int);

void* FUN_141dcd410(void* apArg1, int apArg2)
{
    FUN_141dc9ab0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141dcd410

// @f4 0x141dcd470
namespace f4m_141dcd470 {
// A rigid body controller setup with two vtables.  src: RTTI
struct RigidBodyControllerCinfo {
    void* vtbl;             // 0x000
    unsigned char pad008[0x98];  // 0x008
    void* vtblA0;           // 0x0a0
};

extern "C" void* DAT_142e44358;  // ??_7bhkCharRigidBodyControllerCinfo@@6B@
extern "C" void* DAT_142c4a7c0;  // ??_7hkBaseObject@@6B@
extern "C" void FUN_141d966a0(RigidBodyControllerCinfo* self);
extern "C" int DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void FUN_141b0f450(void* once, void* state);
extern "C" void FUN_141b0f2e0(void* manager, void* memory, bool zero);

// Scalar deleting destructor of the controller setup.  src: RTTI
void* FUN_141dcd470(RigidBodyControllerCinfo* self, unsigned int flags)
{
    self->vtbl = &DAT_142e44358;
    self->vtblA0 = &DAT_142c4a7c0;
    FUN_141d966a0(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, true);
    }
    return self;
}
}   // namespace f4m_141dcd470

// @f4 0x141dcd4e0
namespace f4m_141dcd4e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141e1e7e0(void*, int);

void* FUN_141dcd4e0(void* apArg1, int apArg2)
{
    FUN_141e1e7e0(apArg1, apArg2);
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
}   // namespace f4m_141dcd4e0

// @f4 0x141dcd540
namespace f4m_141dcd540 {
extern "C" unsigned int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator() {}
    virtual void deallocate(void* object) = 0;
    virtual void allocate(void* object, unsigned int size) = 0;
};

struct hkThreadMemory {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* allocator;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    uint16_t unk08;
    uint16_t count;

    hkBaseObject(unsigned char initialize);
};

// src: RTTI (hkBaseObject vftable stored in the constructor)
hkBaseObject::hkBaseObject(unsigned char initialize)
{
    if (initialize & 1) {
        unsigned int size = 0xa0;
        if (count != 0xffff) {
            size = count;
        }
        hkThreadMemory* memory = static_cast<hkThreadMemory*>(TlsGetValue(DAT_145b02960));
        hkMemoryAllocator* allocator = memory->allocator;
        allocator->allocate(this, size);
    }
}
}   // namespace f4m_141dcd540

// @f4 0x141dcd5a0
namespace f4m_141dcd5a0 {
extern "C" void* (__stdcall* DAT_142c175d0)(unsigned long dwTlsIndex);   // TlsGetValue import
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(DAT_142c175d0(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
template <typename T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSize == 0xffff ? static_cast<int>(nbytes) : b->m_memSize);
    }
    uint16_t m_referenceCount;   // 08
    uint16_t m_memSize;          // 0a
    uint32_t m_pad0c;
};
class __declspec(novtable) hknpCharacterRigidBodyListener : public hkReferencedObject {
public:
    virtual ~hknpCharacterRigidBodyListener() {}
    void* FUN_141dcd5a0(unsigned flags);   // scalar deleting destructor
};

// unnamed: hknpCharacterRigidBodyListener scalar deleting destructor
void* hknpCharacterRigidBodyListener::FUN_141dcd5a0(unsigned flags) {
    this->hknpCharacterRigidBodyListener::~hknpCharacterRigidBodyListener();
    if (flags & 1)
        hknpCharacterRigidBodyListener::operator delete(this, sizeof(hknpCharacterRigidBodyListener));
    return this;
}
}   // namespace f4m_141dcd5a0

// @f4 0x141dcd610
namespace f4m_141dcd610 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    uint8_t m10;
};

struct Object2
{
    __m128 m0;
    __m128 m10;
    void* m20;
    void* m28;
};

struct Object3
{
    __m128 m0;
    __m128 m10;
    void* m20;
    void* m28;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c6b140[];
uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);

uint32_t FUN_141dcd610(Object* aValue, Object2* apArg1)
{
    StackObj20 tmp;
    uint32_t value = aValue->m8;
    tmp.m8 = aValue;
    tmp.m0 = DAT_142c6b140;
    uint32_t result = FUN_141b10d80((uint8_t*)aValue + 0x10, &tmp, value, 0x30);
    if (result != 0xFFFFFFFF)
    {
        uint64_t offset = ((uint64_t)result + (uint64_t)result * 2) * 16;
        void* dst = (uint8_t*)aValue->m0 + offset;
        if (dst != 0)
        {
            Object3* sub = (Object3*)dst;
            sub->m0 = apArg1->m0;
            sub->m10 = apArg1->m10;
            sub->m20 = apArg1->m20;
            sub->m28 = apArg1->m28;
        }
    }
    return result;
}
}   // namespace f4m_141dcd610

// @f4 0x141dcd690
namespace f4m_141dcd690 {
uint32_t FUN_141b10d80(char*, void*, uint32_t, uint32_t);
extern char DAT_142c6b140[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141dcd690(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c6b140;
    uint32_t result2 = FUN_141b10d80((arg0 + 0x10), &out1, value1, 0x30);
    return result2;
}
}   // namespace f4m_141dcd690

// @f4 0x141dcd720
namespace f4m_141dcd720 {
struct NiRTTI;
extern const NiRTTI DAT_146577368;

class bhkCharacterRigidBody {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* bhkCharacterRigidBody::GetRTTI() const
{
    return &DAT_146577368;
}
}   // namespace f4m_141dcd720

// @f4 0x141dcd730
namespace f4m_141dcd730 {
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
};

struct hknpBodyId
{
	int m_serialAndIndex;   // 00
	int value() const { return m_serialAndIndex; }
};

struct hknpMotionId
{
	int m_value;   // 00
	int value() const { return m_value; }
};

class hknpReadAccessScope
{
	public:
		hknpReadAccessScope( hknpThreadSafetyCheck& arCheck ) : m_check( arCheck ) { m_check.acquireReadAccess(); }
		~hknpReadAccessScope() { m_check.releaseReadAccess(); }

		hknpThreadSafetyCheck& m_check;
};

class hknpBody
{
	public:
		uint8_t unk00[0x68];         // 00
		hknpMotionId m_motionId;     // 68
		uint8_t unk6c[0x24];         // 6c
};

class hknpMotion
{
	public:
		uint8_t unk00[0x40];         // 00
		hkVector4f m_linearVelocity; // 40
		uint8_t unk50[0x30];         // 50
};

class hknpWorld
{
	public:
		const hknpBody& getBody( hknpBodyId aId ) const
		{
			hknpReadAccessScope scope( m_threadSafetyCheck );
			return m_bodies[aId.value()];
		}
		const hknpMotion& getMotion( hknpMotionId aId ) const
		{
			hknpReadAccessScope scope( m_threadSafetyCheck );
			return m_motions[aId.value()];
		}

		uint8_t unk000[0x20];                            // 000
		hknpBody* m_bodies;                              // 020
		uint8_t unk028[0xb8];                            // 028
		hknpMotion* m_motions;                           // 0e0
		uint8_t unk0e8[0x5a8];                           // 0e8
		mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 690
};

class hknpCharacterRigidBody
{
	public:
		void* vtable;               // 00
		uint8_t unk08[0x8];         // 08
		hknpBodyId m_bodyId;        // 10
		uint8_t unk14[0x4];         // 14
		const void* m_shape;        // 18
		hknpWorld* m_world;         // 20
};

class bhkCharacterRigidBody
{
	public:
		const hknpBody* GetSimulatedBody() const;

		void* vtable;                                   // 00
		uint8_t unk08[0x8];                             // 08
		hknpCharacterRigidBody* spCharRigidObject;      // 10 (hkRefPtr<hkReferencedObject>)
};

// src: PC_PDB_2019 0x141dcd730
// Q14: hknpReadAccessScope is a guard shaped to reproduce the read-access acquire/release pair around the body lookup.
const hknpBody* bhkCharacterRigidBody::GetSimulatedBody() const
{
	if ( spCharRigidObject )
	{
		return &spCharRigidObject->m_world->getBody( spCharRigidObject->m_bodyId );
	}
	return 0;
}
}   // namespace f4m_141dcd730

// @f4 0x141dcd7b0
namespace f4m_141dcd7b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* __restrict m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0xc];
    Object3* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0xb8];
    void* me0; // +0xe0
    uint8_t pade8[0x5a8];
    bool m690; // +0x690
};

struct Object4
{
    uint8_t pad0[0x68u];
    int m68; // +0x68
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

extern uint8_t DAT_143828470[];
void FUN_1414b2500(void*);
void FUN_1414b2640(void*);

void* FUN_141dcd7b0(Object* apArg1)
{
    if ((&apArg1->m10)[0])
    {
        Object2* value = (&apArg1->m10)[0];
        Object3* value3 = (&apArg1->m10->m20)[0];
        auto t3 = (&apArg1->m10->m10)[0];
        FUN_1414b2500(&apArg1->m10->m20->m690);
        Object4* value4 = (Object4*)((uint8_t*)value3->m20 + (((__int64)(t3)) * 144));
        FUN_1414b2640(&value3->m690);
        Object5* value7;
        Object3* value6 = (&value->m20)[0];
        auto t2 = (&value4->m68)[0];
        FUN_1414b2500(&value->m20->m690);
        auto t1 = (char*)value6->me0;
        value7 = (Object5*)((t1) + (((__int64)t2) << 7));
        FUN_1414b2640(&value6->m690);
        return &value7->m40;
    }
    return DAT_143828470;
}
}   // namespace f4m_141dcd7b0

// @f4 0x141dcd850
namespace f4m_141dcd850 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray141dcd850 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_141dcd850(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray141dcd850::FUN_141dcd850(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_141dcd850

// @f4 0x141dcd8e0
namespace f4m_141dcd8e0 {
// src: RTTI (bhkWorld); its BSReadWriteLock sits at +0x6D8.
class bhkWorld;
class hkTransform;

void FUN_141d6d890(bhkWorld* world) throw();  // bhkWorld: lock for writing
void FUN_141d6d8b0(bhkWorld* world) throw();  // bhkWorld: unlock after writing
void FUN_141d6d8f0(bhkWorld* world) throw();  // bhkWorld: unlock after reading
void FUN_1414b61b0(bhkWorld* world, uint32_t bodyIndex) throw();

// Set while this thread already holds the Havok world, so the world is not locked again.
extern __declspec(thread) bool DAT_146a8d539;

// Locks a bhkWorld for the lifetime of the object, unless this thread already holds it.
struct bhkWorldLockScope {
    enum Mode {
        MODE_READ = 0,
        MODE_WRITE = 1,
        MODE_NONE = 2
    };

    bhkWorldLockScope(bhkWorld* world) : world(world), mode(MODE_WRITE)
    {
        if (!DAT_146a8d539) {
            if (world)
                FUN_141d6d890(world);
        } else {
            this->world = 0;
            mode = MODE_NONE;
        }
    }

    ~bhkWorldLockScope()
    {
        if (world) {
            if (mode == MODE_READ)
                FUN_141d6d8f0(world);
            else
                FUN_141d6d8b0(world);
        }
    }

    bhkWorld* world;
    int mode;
};

// A body registered in a bhkWorld's body table (only the fields used here).
struct bhkWorldBody {
    void* vtable;        // 00
    void* owner;         // 08
    uint32_t index;      // 10
    void* shape;         // 18
    bhkWorld* world;     // 20
    char unknown28[0x48];
    uint32_t stateWords[2];  // 70
};

void FUN_141a724e0(bhkWorldBody* body, const hkTransform& transform) throw();  // writes the transform into the table

struct bhkWorldBodyHolder {
    void FUN_141dcd8e0(const hkTransform& transform);

    void* vtable;        // 00
    void* owner;         // 08
    bhkWorldBody* body;  // 10
};

// src: reasoned; no name is known, so the placeholder stays.
// Moves the held body to a new transform under the world's write lock and tells the world it moved.
void bhkWorldBodyHolder::FUN_141dcd8e0(const hkTransform& transform)
{
    bhkWorldBody* body = this->body;
    if (body) {
        bhkWorldLockScope lock(body->world);
        FUN_141a724e0(body, transform);
        body->stateWords[0] = 0;
        if (body->world)
            FUN_1414b61b0(body->world, body->index);
    }
}
}   // namespace f4m_141dcd8e0

// @f4 0x141dcd9a0
namespace f4m_141dcd9a0 {
struct Obj {
    char m_pad_0[0x10];
    unsigned __int64 m_q;
    void (*m_fn)(unsigned __int64);
    int m_off;
};

void FUN_141dcd9a0(Obj* self) { self->m_fn(self->m_off + self->m_q); }
}   // namespace f4m_141dcd9a0

// @f4 0x141dcd9b0
namespace f4m_141dcd9b0 {
struct Item_141dcd9b0 {
    char bytes[0x40];
};

struct Array_141dcd9b0 {
    Item_141dcd9b0* data;
    int size;
};

// Returns the end of the array of 0x40-byte items (the address just past its last item).
Item_141dcd9b0* FUN_141dcd9b0(const Array_141dcd9b0* array)
{
    return array->data + array->size;
}
}   // namespace f4m_141dcd9b0

// @f4 0x141dcd9c0
namespace f4m_141dcd9c0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_141dcd9c0()
{
    return 1;
}
}   // namespace f4m_141dcd9c0

// @f4 0x141dcd9d0
namespace f4m_141dcd9d0 {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void* FUN_141dcd9d0(Obj* self) { return self->m_value; }
}   // namespace f4m_141dcd9d0

// @f4 0x141dcd9e0
namespace f4m_141dcd9e0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    char data[8];
};

class hknpBody
{
public:
    char pad[0x90];
};

struct hknpBodyId
{
    int m_serialAndIndex;
    int value() const { return m_serialAndIndex; }
};

class hknpBodyManager
{
public:
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }
    hknpBody* m_bodies;     // 0x00 (world+0x20)
};

class hknpWorld
{
public:
    char pad00[0x20];
    hknpBodyManager m_bodyManager;                  // 0x20
    char pad28[0x690 - 0x28];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690

    const hknpBody& getSimulatedBody(hknpBodyId id) const;
};

class hknpCharacterRigidBody
{
public:
    const hknpBody& getSimulatedBody() const;

    char pad00[0x10];
    hknpBodyId m_bodyId;    // 0x10
    char pad14[0x20 - 0x14];
    hknpWorld* m_world;     // 0x20
};

struct ReadAccess_141dcd9e0
{
    ReadAccess_141dcd9e0(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~ReadAccess_141dcd9e0() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

inline const hknpBody& hknpWorld::getSimulatedBody(hknpBodyId id) const
{
    ReadAccess_141dcd9e0 access(m_threadSafetyCheck);
    return m_bodyManager.getBody(id);
}

// src: PC_PDB_2019 0x141dcd9e0
const hknpBody& hknpCharacterRigidBody::getSimulatedBody() const
{
    return m_world->getSimulatedBody(m_bodyId);
}
}   // namespace f4m_141dcd9e0

// @f4 0x141dcda40
namespace f4m_141dcda40 {
// addr: 0x141dcda40
// src: RTTI (Havok MemberSlot< bhkCharRigidBodyController, EventMethod >::matchMethod, slot 1)

struct hknpEventHandlerInput;
struct hknpEvent;

// Two bases so the member function pointer is 16 bytes, as in the game.
class BaseA_141dcda40 {};
class BaseB_141dcda40 {};
class bhkCharRigidBodyController : public BaseA_141dcda40, public BaseB_141dcda40
{
};

typedef int hkBool32;

// Havok signal slot bound to a member function.
template <class T, class Method>
class MemberSlot_141dcda40
{
public:
    virtual void Unk00();
    virtual hkBool32 matchMethod(const void* method, int sizeOfMethod);
    void* m_next;
    void* m_userData;
    Method m_method;
    T* m_object;
};

typedef void (bhkCharRigidBodyController::*EventMethod_141dcda40)(const hknpEventHandlerInput&, const hknpEvent&);

// MSVC represents a member function pointer as { function, adjustment }; equality
// compares the function word, then (unless it is null) the low 32 bits of the adjustment.
struct Rep_141dcda40 { void* p; int d; };

template <>
hkBool32 MemberSlot_141dcda40<bhkCharRigidBodyController, EventMethod_141dcda40>::matchMethod(const void* method, int sizeOfMethod)
{
    const Rep_141dcda40* a = (const Rep_141dcda40*)method;
    const Rep_141dcda40* b = (const Rep_141dcda40*)&m_method;
    bool sz = sizeOfMethod == sizeof(EventMethod_141dcda40);
    bool mm = a->p == b->p && (a->p == 0 || a->d == b->d);
    return sz && mm;
}
}   // namespace f4m_141dcda40

// @f4 0x141dcda80
namespace f4m_141dcda80 {
// Empty stub: returns immediately without touching any state.
void FUN_141dcda80() {
}
}   // namespace f4m_141dcda80

// @f4 0x141dcda90
namespace f4m_141dcda90 {
// Empty stub: returns immediately without touching any state.
void FUN_141dcda90() {
}
}   // namespace f4m_141dcda90

// @f4 0x141dcdaa0
namespace f4m_141dcdaa0 {
// src: PC_PDB_2019 0x141dcdaa0  void hknpBSCharacterRigidBody::setBodyId(hknpBodyId aBodyId)
struct FUN_141dcdaa0
{
    uint8_t pad0[0x10];   // 0x00
    int value;                // 0x10
    void set(int v);
};

void FUN_141dcdaa0::set(int v)
{
    value = v;
}
}   // namespace f4m_141dcdaa0

// @f4 0x141dcdab0
namespace f4m_141dcdab0 {
struct Record_141dcdab0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    int unkdc;
    int unke0;
    int unke4;
    int unke8;
    int unkec;
    int unkf0;
    int unkf4;
    int unkf8;
    int unkfc;
    int unk100;
    int unk104;
    int unk108;
    int unk10c;
    int unk110;
    int unk114;
    int unk118;
    int unk11c;
    int unk120;
    int unk124;
    int unk128;
    int unk12c;
    int unk130;
    int unk134;
    int unk138;
    int unk13c;
    int unk140;
    int unk144;
    int unk148;
    int unk14c;
    int unk150;
    int unk154;
    int unk158;
    int unk15c;
    int unk160;
    int unk164;
    int unk168;
    int unk16c;
    int unk170;
    int unk174;
    int unk178;
    int unk17c;
    int unk180;
    int unk184;
    int unk188;
    int unk18c;
    int unk190;
    int unk194;
    int unk198;
    int unk19c;
    int unk1a0;
    int unk1a4;
    int unk1a8;
    int unk1ac;
    int unk1b0;
    int unk1b4;
    int unk1b8;
    int unk1bc;
    int unk1c0;
    int unk1c4;
    int unk1c8;
    int unk1cc;
    int unk1d0;
    int unk1d4;
    int unk1d8;
    int unk1dc;
    int unk1e0;
    int unk1e4;
    int unk1e8;
    int unk1ec;
    int unk1f0;
    int unk1f4;
    int unk1f8;
    int unk1fc;
    int unk200;
    int unk204;
    int unk208;
    int unk20c;
    int unk210;
    int unk214;
    int unk218;
    int unk21c;
    int unk220;
    int unk224;
    int unk228;
    int unk22c;
    int unk230;
    int unk234;
    int unk238;
    int unk23c;
    int unk240;
    int unk244;
    int unk248;
    int unk24c;
    int unk250;
    int unk254;
    int unk258;
    int unk25c;
    int unk260;
    int unk264;
    int unk268;
    int unk26c;
    int unk270;
    int unk274;
    int unk278;
    int unk27c;
    int unk280;
    int unk284;
    int unk288;
    int unk28c;
    int unk290;
    int unk294;
    int unk298;
    int unk29c;
    int unk2a0;
    int unk2a4;
    int unk2a8;
    int unk2ac;
    int unk2b0;
    int unk2b4;
    int unk2b8;
    int unk2bc;
    int unk2c0;
    int unk2c4;
    int unk2c8;
    int unk2cc;
    int unk2d0;
    int unk2d4;
    int unk2d8;
    int unk2dc;
    int unk2e0;
    int unk2e4;
    int unk2e8;
    int unk2ec;
    int unk2f0;
    int unk2f4;
    int unk2f8;
    int unk2fc;
    int unk300;
    int unk304;
    int unk308;
    int unk30c;
    int unk310;
    int unk314;
    int unk318;
    int unk31c;
    int unk320;
    int unk324;
    int unk328;
    int unk32c;
    int unk330;
    int unk334;
    int unk338;
    int unk33c;
    int unk340;
    int unk344;
    int unk348;
    int unk34c;
    int unk350;
    int unk354;
    int unk358;
    int unk35c;
    int unk360;
    int unk364;
    int unk368;
    int unk36c;
    int unk370;
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
    int unk384;
    int unk388;
    int unk38c;
    int unk390;
    int unk394;
    int unk398;
    int unk39c;
    int unk3a0;
    int unk3a4;
    int unk3a8;
    int unk3ac;
    int unk3b0;
    int unk3b4;
    int unk3b8;
    int unk3bc;
    int unk3c0;
    int unk3c4;
    int unk3c8;
    int unk3cc;
    int unk3d0;
    int unk3d4;
    int unk3d8;
    int unk3dc;
    int unk3e0;
    int unk3e4;
    int unk3e8;
    int unk3ec;
    int unk3f0;
};
void FUN_141dcdab0(Record_141dcdab0* record, int value)
{
    record->unk3f0 = value;
}
}   // namespace f4m_141dcdab0

// @f4 0x141dcdac0
namespace f4m_141dcdac0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f;

class hkContactPoint
{
public:
    void FUN_141dcdac0(const hkVector4f& normal);
    uint8_t unknown000[0x10];
    __m128 normal;
};

void hkContactPoint::FUN_141dcdac0(const hkVector4f& normal)
{
    __m128 value = _mm_load_ps((const float*)&normal);
    __m128 mixed = _mm_unpackhi_ps(value, *(__m128*)((const float*)this + 4));
    value = _mm_shuffle_ps(value, mixed, 0xc4);
    _mm_store_ps((float*)this + 4, value);
}
}   // namespace f4m_141dcdac0

// @f4 0x141dcdae0
namespace f4m_141dcdae0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_141dcdae0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m10 != apArg1->m0);
    return apArg2;
}
}   // namespace f4m_141dcdae0

// @f4 0x141dcdaf0
namespace f4m_141dcdaf0 {
class hkBool
{
public:
    hkBool& operator=(bool value)
    {
        m_bool = static_cast<char>(value);
        return *this;
    }

    char m_bool;
};

class hkReferencedObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

class hknpBroadPhaseConfig : public hkReferencedObject
{
public:
    struct Layer
    {
        uint32_t m_collideWithLayerMask;
        hkBool m_isVolatile;
    };

    virtual ~hknpBroadPhaseConfig();
};

class hknpBSBroadPhaseConfig : public hknpBroadPhaseConfig
{
public:
    enum
    {
        NUM_LAYERS = 7
    };

    hknpBSBroadPhaseConfig();
    virtual ~hknpBSBroadPhaseConfig();

    static bool LayersCollide(int layerA, int layerB)
    {
        int upper = layerB;
        int lower = layerA;
        if (layerA > layerB)
        {
            lower = layerB;
            upper = layerA;
        }
        bool result = false;
        switch (lower)
        {
        case 0:
            if ((upper >= 0 && upper <= 4) || upper == 6)
            {
                result = true;
            }
            break;
        case 1:
            if (upper == 2 || upper == 4)
            {
                result = true;
            }
            break;
        case 2:
            if (upper == 4)
            {
                result = true;
            }
            break;
        case 3:
            if (upper == 4)
            {
                result = true;
            }
            break;
        case 4:
            if (upper == 6)
            {
                result = true;
            }
            break;
        }
        return result;
    }

    Layer m_layers[NUM_LAYERS];
};

// src: PC_PDB_2019 0x141dcdaf0
hknpBSBroadPhaseConfig::hknpBSBroadPhaseConfig()
{
    for (int i = 0; i < NUM_LAYERS; ++i)
    {
        m_layers[i].m_collideWithLayerMask = 0;
        for (int j = i; j < NUM_LAYERS; ++j)
        {
            if (LayersCollide(i, j))
            {
                m_layers[i].m_collideWithLayerMask |= 1 << j;
            }
        }
    }
    m_layers[0].m_isVolatile = true;
    m_layers[2].m_isVolatile = true;
    m_layers[4].m_isVolatile = true;
    m_layers[1].m_isVolatile = false;
    m_layers[3].m_isVolatile = false;
    m_layers[6].m_isVolatile = false;
    m_layers[5].m_isVolatile = true;
}
}   // namespace f4m_141dcdaf0

// @f4 0x141dcdbe0
namespace f4m_141dcdbe0 {
class hknpBSBroadPhaseConfig { public: virtual int getNumLayers() const; };
// src: PC_PDB_2019 0x141dcdbe0
int hknpBSBroadPhaseConfig::getNumLayers() const { return 7; }
}   // namespace f4m_141dcdbe0

// @f4 0x141dcdbf0
namespace f4m_141dcdbf0 {
uint64_t* FUN_141dcdbf0(uint64_t* base, uint8_t index)
{
    return base + (uint64_t)index + 2;
}
}   // namespace f4m_141dcdbf0

// @f4 0x141dcdc10
namespace f4m_141dcdc10 {
struct hknpBodyId {
    uint32_t m_serialAndIndex;
};

class hknpBody {
public:
    float m_transform[16];
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const void* m_shape;
    uint16_t m_aabb[8];
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    uint32_t m_motionId;
    uint32_t m_broadPhaseId;
    uint16_t m_materialId;
    uint8_t m_qualityId;
    uint8_t m_timAngle;
    uint16_t m_maxTimDistance;
    uint16_t m_maxContactDistance;
    uint32_t m_indexIntoActiveListOrDeactivatedIslandId;
    uint16_t m_radiusOfComCenteredBoundingSphere;
    uint8_t m_spuFlags;
    uint8_t m_shapeSizeDiv16;
    uint8_t m_motionToBodyRotation[8];
    uint64_t m_userData;
};

class hknpBroadPhaseConfig {
public:
    virtual ~hknpBroadPhaseConfig();
};

class hknpBSBroadPhaseConfig : public hknpBroadPhaseConfig {
public:
    virtual void getLayerIndices(const hknpBodyId* bodyIds, int numBodyIds, hknpBody* bodies, unsigned char* layerIndicesOut) const;
};

// src: PC_PDB_2019 0x141dcdc10
void hknpBSBroadPhaseConfig::getLayerIndices(const hknpBodyId* bodyIds, int numBodyIds, hknpBody* bodies, unsigned char* layerIndicesOut) const
{
    for (int i = 0; i < numBodyIds; ++i) {
        uint32_t flags = bodies[bodyIds[i].m_serialAndIndex].m_flags;
        unsigned char layer;
        if (flags & 0x100) {
            layer = 5;
        } else if (flags & 2) {
            if (!(flags & 4)) {
                layer = ((unsigned char)flags & 8) == 0;
            } else if (flags & 8) {
                layer = ((flags & 0x4000000) == 0) ? 2 : 4;
            } else {
                layer = 3;
            }
        } else {
            layer = 6;
        }
        layerIndicesOut[i] = layer;
    }
}
}   // namespace f4m_141dcdc10

// @f4 0x141dcdc90
namespace f4m_141dcdc90 {
namespace hknpBSBroadPhaseConfigUtil {

// src: PC_PDB_2019 0x141dcdc90
bool isCollisionEnabled(int layerIndexA, int layerIndexB) {
    if (layerIndexA > layerIndexB) {
        int tmp = layerIndexA;
        layerIndexA = layerIndexB;
        layerIndexB = tmp;
    }

    bool enabled = false;
    switch (layerIndexA) {
    case 0:
        if ((layerIndexB >= 0 && layerIndexB <= 4) || layerIndexB == 6) {
            enabled = true;
        }
        break;
    case 1:
        if (layerIndexB == 2 || layerIndexB == 4) {
            enabled = true;
        }
        break;
    case 2:
        if (layerIndexB == 4) {
            enabled = true;
        }
        break;
    case 3:
        if (layerIndexB == 4) {
            enabled = true;
        }
        break;
    case 4:
        if (layerIndexB == 6) {
            enabled = true;
        }
        break;
    }
    return enabled;
}

} // namespace hknpBSBroadPhaseConfigUtil
}   // namespace f4m_141dcdc90

// @f4 0x141dcdce0
namespace f4m_141dcdce0 {
class hknpBody
{
public:
    uint8_t pad0[0x40];
    uint32_t m_flags;       // 0x40
    uint8_t pad1[0x90 - 0x44];
};

namespace hknpBSBroadPhaseConfigUtil {
    unsigned char getBroadphaseLayer(const hknpBody& body);
}

// src: PC_PDB_2019 0x141dcdce0
unsigned char hknpBSBroadPhaseConfigUtil::getBroadphaseLayer(const hknpBody& body)
{
    uint32_t flags = body.m_flags;
    if (flags & 0x100)
        return 5;
    if (flags & 2)
    {
        if (!(flags & 4))
        {
            unsigned char lowFlags = (unsigned char)flags;
            return !(lowFlags & 8);
        }
        if (flags & 8)
        {
            return (flags & 0x04000000) == 0 ? 2 : 4;
        }
        return 3;
    }
    return 6;
}
}   // namespace f4m_141dcdce0

// @f4 0x141dcdd20
namespace f4m_141dcdd20 {
struct hknpCollisionFlags
{
    uint32_t m_storage;
};

class hknpBody
{
public:
    unsigned char unk00[64];
    hknpCollisionFlags m_flags;
    unsigned char unk44[76];
};

namespace hknpBSBroadPhaseConfigUtil
{

inline unsigned char getBroadphaseLayer(const hknpBody& body)
{
    uint32_t flags = body.m_flags.m_storage;
    if (flags & 0x100)
        return 5;
    if (flags & 2)
    {
        if (!(flags & 4))
            return (static_cast<unsigned char>(flags) & 8) ? 0 : 1;
        if (flags & 8)
            return !(flags & 0x4000000) ? static_cast<unsigned char>(2) : static_cast<unsigned char>(4);
        return 3;
    }
    return 6;
}

// src: PC_PDB_2019 0x141dcdd20
unsigned char getBroadphaseLayerAsActive(const hknpBody& body)
{
    unsigned char layer = getBroadphaseLayer(body);
    switch (layer)
    {
    case 1:
        layer = 0;
        break;
    case 3:
        layer = !(body.m_flags.m_storage & 0x4000000) ? 2 : 4;
        break;
    default:
        break;
    }
    return layer;
}

}
}   // namespace f4m_141dcdd20

// @f4 0x141dcdd90
namespace f4m_141dcdd90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141dcdd90(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141dcdd90

// @f4 0x141dcdda0
namespace f4m_141dcdda0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141dcdda0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141dcdda0

// @f4 0x141dcddf0
namespace f4m_141dcddf0 {
// hknpBSBroadPhaseConfig::`scalar deleting destructor'  // src: PC_PDB_2019 0x141dcddf0

extern const unsigned char DAT_142c4a7c0[];  // base class vftable
extern unsigned DAT_145b02960;  // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Allocator vtable (Havok memory allocator interface)
struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
    void (__fastcall* deallocate)(void* allocator, void* p, unsigned __int64 size);
};

// Allocator object (vtable pointer + implementation data)
struct Allocator
{
    AllocatorVtable* vtable;
};

// hknpBSBroadPhaseConfig base layout  // src: PDB 1.10.155
struct hknpBSBroadPhaseConfig
{
    const unsigned char* vftable;           // +0x00
    char pad[2];                            // +0x08
    unsigned short m_memSizeAndFlags;       // +0x0a (high word of the dword at 0x8)
};

// Destroys the object and, when the flags ask for it, returns its storage to the thread's heap.
hknpBSBroadPhaseConfig* FUN_141dcddf0(hknpBSBroadPhaseConfig* self, unsigned int flags)
{
    self->vftable = DAT_142c4a7c0;
    if ((flags & 1) != 0)
    {
        unsigned int size = 0x48;
        if (self->m_memSizeAndFlags != (unsigned short)0xffff)
            size = self->m_memSizeAndFlags;

        Allocator** router = (Allocator**)TlsGetValue(DAT_145b02960);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, size);
    }
    return self;
}
}   // namespace f4m_141dcddf0

// @f4 0x141dcde50
namespace f4m_141dcde50 {
class bhkIWorldStepListener;

// src: RTTI (slot 1 of bhkIWorldStepListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dcde50(bhkIWorldStepListener* object)
{
}
}   // namespace f4m_141dcde50

// @f4 0x141dcde60
namespace f4m_141dcde60 {
class bhkIWorldStepListener;

// src: RTTI (slot 2 of bhkIWorldStepListener's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dcde60(bhkIWorldStepListener* object)
{
}
}   // namespace f4m_141dcde60

// @f4 0x141dcde70
namespace f4m_141dcde70 {
class bhkIWorldStepListener;

// src: RTTI (slot 3 of bhkIWorldStepListener's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dcde70(bhkIWorldStepListener* object)
{
}
}   // namespace f4m_141dcde70

// @f4 0x141dcde80
namespace f4m_141dcde80 {
class bhkIWorldStepListener;

// src: RTTI (slot 4 of bhkIWorldStepListener's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dcde80(bhkIWorldStepListener* object)
{
}
}   // namespace f4m_141dcde80

// @f4 0x141dcde90
namespace f4m_141dcde90 {
class bhkIWorldStepListener;

// src: RTTI (slot 5 of bhkIWorldStepListener's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dcde90(bhkIWorldStepListener* object)
{
}
}   // namespace f4m_141dcde90

// @f4 0x141dcdea0
namespace f4m_141dcdea0 {
class bhkIWorldStepListener;

// src: RTTI (slot 6 of bhkIWorldStepListener's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dcdea0(bhkIWorldStepListener* object)
{
}
}   // namespace f4m_141dcdea0

// @f4 0x141dcdeb0
namespace f4m_141dcdeb0 {
class bhkIWorldStepListener;

// src: RTTI (slot 7 of bhkIWorldStepListener's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dcdeb0(bhkIWorldStepListener* object)
{
}
}   // namespace f4m_141dcdeb0

// @f4 0x141dcdec0
namespace f4m_141dcdec0 {
class bhkIWorldStepListener;

// src: RTTI (slot 8 of bhkIWorldStepListener's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dcdec0(bhkIWorldStepListener* object)
{
}
}   // namespace f4m_141dcdec0

// @f4 0x141dcded0
namespace f4m_141dcded0 {
class bhkIWorldStepListener;

// src: RTTI (slot 9 of bhkIWorldStepListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dcded0(bhkIWorldStepListener* object)
{
}
}   // namespace f4m_141dcded0

// @f4 0x141dcdee0
namespace f4m_141dcdee0 {
class bhkIWorldStepListener;

// src: RTTI (slot 10 of bhkIWorldStepListener's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dcdee0(bhkIWorldStepListener* object)
{
}
}   // namespace f4m_141dcdee0

// @f4 0x141dcdef0
namespace f4m_141dcdef0 {
struct Arg1;
struct Object;

struct Member558_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x558];
	Member558_Arg1 k558;
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Arg1* p50;
};

extern char DAT_142e44798[];
extern void* DAT_142e44748[];
void FUN_141884450();
void FUN_141dcdf90();
void FUN_141dce050(void*, Object*, void*, void*);

Object* FUN_141dcdef0(Object* apThis, Arg1* apArg1)
{
	FUN_141884450();
	apThis->p50 = apArg1;
	apThis->pVtable = DAT_142e44748;
	FUN_141dce050(&apArg1->k558, apThis, FUN_141dcdf90, DAT_142e44798);
	return apThis;
}
}   // namespace f4m_141dcdef0

// @f4 0x141dcdf50
namespace f4m_141dcdf50 {
struct World_141dcdf50
{
    char pad[0x558];
    char constraintList[8];     // 0x558
};

class hknpAction_FUN_141884f10
{
public:
    virtual ~hknpAction_FUN_141884f10() throw();
    char pad[0x48];
    World_141dcdf50* world;        // 0x50
};

void FUN_1416a5250(void* list, void* action) throw();

class hknpSafeEaseConstraintsAction : public hknpAction_FUN_141884f10
{
public:
    virtual ~hknpSafeEaseConstraintsAction() throw();
};

hknpSafeEaseConstraintsAction::~hknpSafeEaseConstraintsAction() throw()
{
    FUN_1416a5250(world->constraintList, this);
}
}   // namespace f4m_141dcdf50

// @f4 0x141dcdf90
namespace f4m_141dcdf90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    int m38;
    uint8_t pad3c[0x14];
    void* m50;
};

struct Object2
{
    int m0;
};

void* FUN_1414d5440(void*, void*, Object*);
void* FUN_141884740(Object*, void*, float, int);
void* FUN_141d6d880(void*);

void FUN_141dcdf90(Object* apArg1, void* apArg2, int apArg3)
{
    __int64 tmp;
    __int64 value;
    void* value2;
    int cur;
    Object2* cur2;
    __int64 cur3;
    void* result;
    void* result2;
    void* result3;
    value = (__int64)apArg1->m38;
    cur = 0;
    cur3 = cur;
    if (value > 0)
    {
        value2 = apArg1->m30;
        cur2 = (Object2*)value2;
        do
        {
            if (cur2->m0 == apArg3)
            {
                goto L_3a;
            }
            cur = cur + 1;
            cur2 = (Object2*)((uint8_t*)cur2 + 0x4);
            cur3 = cur3 + 1;
        } while (cur3 < value);
        return;
        L_3a: ;
        if (cur != -1)
        {
            result = FUN_141884740(apArg1, apArg1->m50, 0.0f, cur);
            result2 = FUN_141d6d880(apArg1->m50);
            result3 = FUN_1414d5440(result2, &tmp, apArg1);
        }
    }
}
}   // namespace f4m_141dcdf90
