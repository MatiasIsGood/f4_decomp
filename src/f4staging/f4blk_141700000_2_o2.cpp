// src/f4staging/f4blk_141700000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSFixedString.h"

// @f4 0x1417020e0
namespace f4m_1417020e0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1417020e0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1417020e0

// @f4 0x141702150
namespace f4m_141702150 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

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

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<int>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace f4m_141702150

// @f4 0x1417021c0
namespace f4m_1417021c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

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

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<float>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace f4m_1417021c0

// @f4 0x141702230
namespace f4m_141702230 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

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

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hkbRagdollDriver {
public:
    // class key unknown (no RTTI)
    struct KeyframeInfo {
        uint8_t data[0x30];  // src: reasoned (the size the code uses)
    };
};

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hkbRagdollDriver::KeyframeInfo>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace f4m_141702230

// @f4 0x1417022a0
namespace f4m_1417022a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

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

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// class key unknown (no RTTI)
struct hkQsTransformf {
    uint8_t data[0x30];  // src: reasoned (the size the code uses)
};

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hkQsTransformf>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace f4m_1417022a0

// @f4 0x141702310
namespace f4m_141702310 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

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

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// class key unknown (no RTTI)
struct hkVector4f {
    uint8_t data[0x10];  // src: reasoned (the size the code uses)
};

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hkVector4f>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace f4m_141702310

// @f4 0x141702380
namespace f4m_141702380 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141702380(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141702380

// @f4 0x1417023b0
namespace f4m_1417023b0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1417023b0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1417023b0

// @f4 0x141702420
namespace f4m_141702420 {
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
void FUN_141702420(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141702420

// @f4 0x141702590
namespace f4m_141702590 {
void FUN_141701a60(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_141702590(void* apArg1, int apArg2)
{
    FUN_141701a60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141702590

// @f4 0x1417025c0
namespace f4m_1417025c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1416fd9c0(void* self);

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

hkObj* target_1417025c0(hkObj* self, uint32_t flags) {
    FUN_1416fd9c0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417025c0

// @f4 0x1417026e0
namespace f4m_1417026e0 {
struct Element { const char* name; int type; const char* valueClass; int flags; };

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
    void FUN_1417026e0(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_1417026e0(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417026e0

// @f4 0x1417027b0
namespace f4m_1417027b0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1417027b0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1417027b0

// @f4 0x141702810
namespace f4m_141702810 {
// hkbRagdollInterface::getBoneIndexOfRigidBody
// src: PC_PDB_2019 0x141702810

class hkaSkeleton {
public:
    char pad00[0x28];          // 00
    hkArray<void*> m_bones;    // 28
};

class hkbRagdollInterface {
public:
    virtual ~hkbRagdollInterface();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const;
    virtual void unk40();
    virtual void unk48();
    virtual const hkaSkeleton* getSkeleton() const;

    int getBoneIndexOfRigidBody(hkReferencedObject* rb) const;
};

int hkbRagdollInterface::getBoneIndexOfRigidBody(hkReferencedObject* rb) const
{
    if (rb != 0) {
        for (int i = 0; i < hkInt16(getSkeleton()->m_bones.getSize()); ++i) {
            if (rb == getRigidBodyOfBone(i)) {
                return i;
            }
        }
    }
    return -1;
}
}   // namespace f4m_141702810

// @f4 0x141702a60
namespace f4m_141702a60 {
void FUN_1416dcbc0(void*, void*);

void* FUN_141702a60(void* apArg1, void* apArg2)
{
    FUN_1416dcbc0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141702a60

// @f4 0x141702ad0
namespace f4m_141702ad0 {
struct hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld() const = 0;
    virtual hkbRagdollInterface* clone() const = 0;
    virtual void scaleBy(hkReal scale) = 0;
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const = 0;
    virtual hkReferencedObject* getConstraintOfBone(int boneIndex) const = 0;
    virtual void updateConstraints() = 0;
    virtual const hkaSkeleton* getSkeleton() const = 0;
    virtual void setSkeleton(hkaSkeleton* skeleton) = 0;
    virtual void getPoseWorldSpace(hkQsTransformf* poseWorldSpaceOut) const = 0;
    virtual void setPoseWorldSpace(const hkQsTransformf* poseWorldSpaceIn) = 0;

    void setPoseModelSpace(hkQsTransformf* poseModelSpaceIn, const hkQsTransformf& worldFromModel);
};

// src: PC_PDB_2019 0x141702ad0
void hkbRagdollInterface::setPoseModelSpace(hkQsTransformf* poseModelSpaceIn,
                                            const hkQsTransformf& worldFromModel)
{
    const int numBones = static_cast<hkInt16>(getSkeleton()->m_bones.getSize());
    hkQsTransformf* poseWorldSpace = hkAllocateStack<hkQsTransformf>(numBones);

    for (int boneIndex = 0; boneIndex < numBones; ++boneIndex)
    {
        poseWorldSpace[boneIndex].setMul(worldFromModel, poseModelSpaceIn[boneIndex]);
        poseWorldSpace[boneIndex].m_rotation.normalize();
    }

    setPoseWorldSpace(poseWorldSpace);
    hkDeallocateStack(poseWorldSpace, numBones);
}
}   // namespace f4m_141702ad0

// @f4 0x141702da0
namespace f4m_141702da0 {
class hkbCharacterStringData {
public:
  char namesAndPaths[0xb8];
  hkStringPtr m_behaviorFilename;
};
class hkbCharacterData {
public:
  char characterData[0xb0];
  hkbCharacterStringData *m_stringData;
};
class hkbCharacterSetup {
public:
  char setup[0x40];
  hkbCharacterData *m_data;
};
class hkbProjectStringData;
class hkbProjectData : public hkReferencedObject {
public:
  char projectSettings[0x10];
  hkbProjectStringData *m_stringData;
};
class hkbCharacter {
public:
  char characterState[0x78];
  hkbCharacterSetup *m_setup;
  void *m_behavior;
  hkRefPtr<hkbProjectData> m_projectData;
};
class hkbBehaviorGraph;
struct LoadedBehavior;
struct BSTObjectArenaScrapAlloc;
template <class T, class Allocator, int N> class BSTObjectArena;
class BSAnimationDBData;
namespace BShkbHkxDB {
struct DBTraits;
}
namespace BSResource {
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
  struct CArgs;
};
template <class T, class Args> class Entry;
template <class E, class DB> class RHandleType {
public:
  E *entry;
};
} // namespace BSResource
typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> AnimationDB;
typedef BSResource::Entry<
    BSAnimationDBData *,
    BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, AnimationDB>::CArgs>
    AnimationEntry;
typedef BSResource::RHandleType<AnimationEntry, AnimationDB> AnimationHandle;
typedef BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>
    BehaviorArena;
extern bool FUN_141b6e100(void *) throw();
extern void FUN_140005280(void *, void *) throw();
extern void FUN_14170a550(AnimationHandle &, const AnimationHandle &) throw();
struct PendingReleaseQueue {
  void *slots[3];
};
struct AnimationDatabase {
  char cacheData[0x22700];
  struct BucketQueue {
    PendingReleaseQueue queues[32];
    volatile unsigned step;
    void Push(void *entry, unsigned delay) {
      delay += step;
      delay &= 31;
      FUN_140005280(&queues[delay], entry);
    }
  } releaseQueue;
};
extern AnimationDatabase *DAT_1438ccfd0;

class BSResourceAssetLoader;
extern void FUN_14170b790(BSResourceAssetLoader *, bool) throw();
extern void FUN_1417061f0(BSResourceAssetLoader *) throw();
class BSResourceAssetLoader {
public:
  struct Vtable {
    void *baseMethods[4];
    hkbProjectData *(*loadAsset)(BSResourceAssetLoader *, const char *,
                                 const char *, const hkClass &);
  } *methods;
  char loadedAssets[0x50];
  struct LoadedAsset {
    void *object;
    AnimationHandle handle;
  } *project;
  char storage[0x18];

  explicit BSResourceAssetLoader(bool populate) throw() {
    FUN_14170b790(this, populate);
  }
  void GetProjectHandle(AnimationHandle &dest) {
    if (project)
      FUN_14170a550(dest, project->handle);
    else if (dest.entry) {
      AnimationEntry *released = dest.entry;
      dest.entry = 0;
      AnimationDatabase *db = DAT_1438ccfd0;
      if (FUN_141b6e100(released))
        db->releaseQueue.Push(released, 31);
    }
  }
};
extern const hkClass DAT_145b069e0;
template <unsigned N> class BSStaticStringT {
  char buffer[N];
  const char *pString;
  unsigned short length, maxLength;

public:
  BSStaticStringT() : pString(0), length(0), maxLength(0) {}
  const char *c_str() const { return pString ? pString : ""; }
};
extern void FUN_141707140(const char *, hkbProjectData &, hkbCharacter &,
                          BSResourceAssetLoader &) throw();
extern hkbBehaviorGraph *FUN_1417069f0(const char *, const char *,
                                       BSResourceAssetLoader &,
                                       BehaviorArena &) throw();
extern bool FUN_1417074b0(const char *, hkbProjectData &, hkbCharacter &,
                          BSResourceAssetLoader &) throw();
namespace FilePathUtilities {
bool SplitExt(const char *, BSStaticStringT<260> &,
              BSStaticStringT<260> &) throw();
}
extern BSFixedString *FUN_141b41d40(BSFixedString *, char const *) throw();
extern BSFixedString &FUN_141b41fc0(BSFixedString *, BSFixedString &&) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
namespace BShkbUtils {
// src: PC_PDB_2019 0x141702da0
bool LoadBehaviorProject(const char *apProjectPath,
                         const char *apProjectFilename,
                         hkbCharacter &arhkbCharacter,
                         AnimationHandle &arProjectHandle,
                         BSFixedString &arProjectName,
                         BehaviorArena &arUniqueGraphA) {
  BSResourceAssetLoader bsraloader(true);
  hkbProjectData *project = bsraloader.methods->loadAsset(
      &bsraloader, apProjectPath, apProjectFilename, DAT_145b069e0);
  bsraloader.GetProjectHandle(arProjectHandle);
  bool success = false;
  if (project && project->m_stringData) {
    arhkbCharacter.m_projectData = project;
    project->removeReference();
    FUN_141707140(apProjectPath, *project, arhkbCharacter, bsraloader);
    hkbCharacterSetup *setup = arhkbCharacter.m_setup;
    if (setup && setup->m_data && setup->m_data->m_stringData &&
        FUN_1417069f0(apProjectPath,
                      setup->m_data->m_stringData->m_behaviorFilename.cString(),
                      bsraloader, arUniqueGraphA)) {
      BSStaticStringT<260> strprojectName, strprojectExtension;
      FilePathUtilities::SplitExt(apProjectFilename, strprojectName,
                                  strprojectExtension);
      BSFixedString name;
      FUN_141b41fc0(&arProjectName,
                    static_cast<BSFixedString &&>(
                        *FUN_141b41d40(&name, strprojectName.c_str())));
      FUN_141b41e60(&name);
      if (FUN_1417074b0(apProjectPath, *project, arhkbCharacter, bsraloader))
        success = true;
    }
  }
  FUN_1417061f0(&bsraloader);
  return success;
}
} // namespace BShkbUtils
}   // namespace f4m_141702da0
