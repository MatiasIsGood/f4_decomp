// src/f4staging/f4blk_141e10000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x141e1f0f0
namespace f4m_141e1f0f0 {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142c86ac8[]; // hkSlot base-class vftable
extern unsigned char DAT_142e9b1f8[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* FUN_141e1f0f0(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(DAT_142e9b1f8);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace f4m_141e1f0f0

// @f4 0x141e1f180
namespace f4m_141e1f180 {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142c86ac8[]; // hkSlot base-class vftable
extern unsigned char DAT_142e9b238[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* FUN_141e1f180(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(DAT_142e9b238);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace f4m_141e1f180

// @f4 0x141e1f210
namespace f4m_141e1f210 {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142c86ac8[]; // hkSlot base-class vftable
extern unsigned char DAT_142e9b218[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* FUN_141e1f210(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(DAT_142e9b218);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace f4m_141e1f210

// @f4 0x141e1f410
namespace f4m_141e1f410 {
// The rigid body, with the base fields and the initialised block.
struct Self
{
    void* volatile vtable;    // 0x00
    unsigned char pad08[0x28];
    __m128 axis;              // 0x30
    unsigned char pad40[0x40];
    void* field80;            // 0x80
    uint32_t field88;         // 0x88
    volatile uint32_t field8c; // 0x8c
    void* field90;            // 0x90
    uint32_t field98;         // 0x98
    volatile uint32_t field9c; // 0x9c
    void* volatile fielda0;   // 0xa0
    uint8_t fielda8;          // 0xa8
    unsigned char padA9[7];
    void* fieldb0;            // 0xb0
};

extern "C" void FUN_141a71380(void* self);
extern "C" void* DAT_142e9b168;
extern "C" __m128 DAT_142c66a90;

// Constructs the character rigid body.
extern "C" Self* FUN_141e1f410(Self* self)
{
    FUN_141a71380(self);
    __m128 axis = DAT_142c66a90;
    self->vtable = &DAT_142e9b168;
    self->field8c = 0x80000000;
    self->field80 = 0;
    self->field88 = 0;
    self->field90 = 0;
    self->field98 = 0;
    self->field9c = 0x80000000;
    self->fielda0 = 0;
    __m128& dst = self->axis;
    dst = axis;
    self->fielda8 = 0;
    self->fieldb0 = 0;
    return self;
}
}   // namespace f4m_141e1f410

// @f4 0x141e1f500
namespace f4m_141e1f500 {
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
void* FUN_141e1f500()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141e1f500

// @f4 0x141e1f530
namespace f4m_141e1f530 {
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
void* FUN_141e1f530()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141e1f530

// @f4 0x141e1f560
namespace f4m_141e1f560 {
class ThreadAllocator
{
public:
    virtual ~ThreadAllocator();
    virtual void* Allocate(int32_t bytes);
};

struct ThreadMemoryRouter
{
    unsigned char scratchState[0x58];
    ThreadAllocator* heap;
};

extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

void* FUN_141e1f560()
{
    ThreadMemoryRouter* router = static_cast<ThreadMemoryRouter*>(TlsGetValue(DAT_145b02960));
    return router->heap->Allocate(32);
}
}   // namespace f4m_141e1f560

// @f4 0x141e1f590
namespace f4m_141e1f590 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141e1f590(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141e1f590

// @f4 0x141e1f5c0
namespace f4m_141e1f5c0 {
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
void FUN_141e1f5c0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141e1f5c0

// @f4 0x141e1f600
namespace f4m_141e1f600 {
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
void FUN_141e1f600(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141e1f600

// @f4 0x141e1f640
namespace f4m_141e1f640 {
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
void FUN_141e1f640(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141e1f640

// @f4 0x141e1f680
namespace f4m_141e1f680 {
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
void FUN_141e1f680(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e1f680

// @f4 0x141e1f788
namespace f4m_141e1f788 {
class hknpWorld;
struct hknpEventHandlerInput;
struct hknpEvent;

class hknpCharacterRigidBody
{
public:
    virtual ~hknpCharacterRigidBody();                                                     // 0x00
    virtual void Unk_08();                                                                 // 0x08
    virtual void Unk_10();                                                                 // 0x10
    virtual void Unk_18();                                                                 // 0x18
    virtual void Unk_20(const hknpEventHandlerInput& input, const hknpEvent& event);       // 0x20: handler of the event "manifold processed"
};

typedef void (hknpCharacterRigidBody::*EventHandler)(const hknpEventHandlerInput& input, const hknpEvent& event);

// hknpBSCharacterRigidBody::addWorldSubscriptions subscribes this handler to the event "manifold processed".
// A call through a pointer to a virtual member goes through a small function that the compiler makes for slot 4.
extern const EventHandler manifoldProcessedHandler = &hknpCharacterRigidBody::Unk_20;
}   // namespace f4m_141e1f788

// @f4 0x141e1f790
namespace f4m_141e1f790 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpBSCharacterRigidBody; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpBSCharacterRigidBody(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e1f790

// @f4 0x141e1f7d0
namespace f4m_141e1f7d0 {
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
void* FUN_141e1f7d0(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141e1f7d0

// @f4 0x141e1f810
namespace f4m_141e1f810 {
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
void* FUN_141e1f810(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141e1f810

// @f4 0x141e1f850
namespace f4m_141e1f850 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141e1d260(void* self);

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

hkObj* target_141e1f850(hkObj* self, uint32_t flags) {
    FUN_141e1d260(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e1f850

// @f4 0x141e1f8b0
namespace f4m_141e1f8b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object2
{
    __m128 m0;
    __m128 m10;
    void* m20;
    int m28;
    int m2c;
    int m30;
};

struct Object3
{
    __m128 m0;
    __m128 m10;
    void* m20;
    int m28;
    int m2c;
    int m30;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c6b140[];
int FUN_141b10d80(void*, void*, int, int);

int FUN_141e1f8b0(Object* apArg1, Object2* apArg2)
{
    StackObj20 tmp;
    int value = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c6b140;
    unsigned int result = FUN_141b10d80(&apArg1->m10, &tmp, value, 0x40);
    if (result != -1)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + ((uint64_t)result << 6));
        if (sub != 0)
        {
            sub->m0 = apArg2->m0;
            sub->m10 = apArg2->m10;
            sub->m20 = apArg2->m20;
            sub->m28 = apArg2->m28;
            sub->m2c = apArg2->m2c;
            sub->m30 = apArg2->m30;
        }
    }
    return result;
}
}   // namespace f4m_141e1f8b0

// @f4 0x141e1f940
namespace f4m_141e1f940 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint32_t mpad; // +0xc
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    __m128 m10; // +0x10
    int m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    __m128 m10; // +0x10
    int m20; // +0x20
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c6b140[];
int FUN_141b10d80(void*, void*, int, int);

int FUN_141e1f940(Object* apArg1, Object2* apArg2)
{
    StackObj20 tmp;
    int value = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c6b140;
    unsigned int result = FUN_141b10d80(&apArg1->m10, &tmp, value, 0x30);
    if (result != -1)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + ((uint64_t)result * 0x30));
        if (sub != 0)
        {
            sub->m0 = apArg2->m0;
            sub->m10 = apArg2->m10;
            sub->m20 = apArg2->m20;
        }
    }
    return result;
}
}   // namespace f4m_141e1f940

// @f4 0x141e1f9b0
namespace f4m_141e1f9b0 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize40_141e1f9b0(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x40);
}
}   // namespace f4m_141e1f9b0

// @f4 0x141e1f9f0
namespace f4m_141e1f9f0 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize30_141e1f9f0(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x30);
}
}   // namespace f4m_141e1f9f0

// @f4 0x141e1fa30
namespace f4m_141e1fa30 {
// src: Havok (hkArrayBase<T>::_setSize for a 64-byte element with a constructor): reserves max(n, twice the
// capacity) through hkArrayUtil::_reserve when needed, constructs the new elements and sets the size to n. The
// element's constructor marks its two indices at +0x28 as unset (-1).

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element141e1fa30
{
    Element141e1fa30() : firstIndex(-1), secondIndex(-1) {}

    char unk00[0x28];
    int32_t firstIndex;    // 28
    int32_t secondIndex;   // 2c
    char unk30[0x40 - 0x30];
};

// src: Havok (hkArrayUtil::construct)
template <class T>
inline void Construct141e1fa30(T* p, int n)
{
    for (int i = 0; i < n; ++i)
        ::new ((void*)(p + i)) T();
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141e1fa30
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void hkArrayBase141e1fa30<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        FUN_1414d7140(alloc, this, newCapacity, sizeof(T));
    }
    Construct141e1fa30(m_data + m_size, n - m_size);
    m_size = n;
}

template class hkArrayBase141e1fa30<Element141e1fa30>;
}   // namespace f4m_141e1fa30

// @f4 0x141e1fb50
namespace f4m_141e1fb50 {
struct Object_141e1fb50
{
    void FUN_141e1fb50();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141e1fb50::FUN_141e1fb50()
{
    callback(context);
}
}   // namespace f4m_141e1fb50

// @f4 0x141e1fb60
namespace f4m_141e1fb60 {
struct Object_141e1fb60
{
    void FUN_141e1fb60();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141e1fb60::FUN_141e1fb60()
{
    callback(context);
}
}   // namespace f4m_141e1fb60

// @f4 0x141e1fb70
namespace f4m_141e1fb70 {
struct Object_141e1fb70
{
    void FUN_141e1fb70();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141e1fb70::FUN_141e1fb70()
{
    callback(context);
}
}   // namespace f4m_141e1fb70

// @f4 0x141e1fb80
namespace f4m_141e1fb80 {
typedef uint8_t hkUint8;
typedef int8_t hkInt8;
typedef uint32_t hkUint32;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

class hkBool
{
public:
    char m_bool;
};

template<typename T>
class hkArrayBase
{
public:
    // Element-wise assignment of n objects.
    // src: PC_PDB_2019 0x141e1fb80
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpBodyIdDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant>
{
};

class hkContactPoint
{
public:
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

template<typename T>
struct hkDebugOnlyMember
{
    T m_value;
};

class hknpCharacterRigidBody
{
public:
    enum ContactType
    {
    };

    struct ContactPointInfo
    {
        hkContactPoint m_contactPoint;
        hknpBodyId m_otherBodyId;
        float m_stickyFactor;
        hkUint32 m_characterShapeKey;
        hkUint32 m_otherBodyShapeKey;
        hkEnum<ContactType, hkUint8> m_contactType;
        hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
    };
};

template void hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy(hknpCharacterRigidBody::ContactPointInfo* dst, const hknpCharacterRigidBody::ContactPointInfo* src, int n);
}   // namespace f4m_141e1fb80

// @f4 0x141e1fec0
namespace f4m_141e1fec0 {
int FUN_141e1fec0(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141e1fec0

// @f4 0x141e1fee0
namespace f4m_141e1fee0 {
int FUN_141e1fee0(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141e1fee0

// @f4 0x141e1ff00
namespace f4m_141e1ff00 {
int FUN_141e1ff00(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141e1ff00

// @f4 0x141e1ff20
namespace f4m_141e1ff20 {
class hkMemoryAllocator;

// Havok's success-or-failure value, returned through memory.  src: Havok SDK naming
struct hkResult {
    hkResult();

    int m_enum;
};

// Grows an array's storage to hold at least the given number of elements of the given size.
hkResult FUN_1414d7140(hkMemoryAllocator& allocator, void* array, int numElements, int elementSize);

// The allocator the array takes its storage from.
extern hkMemoryAllocator DAT_14382a4d0;

// A 64-byte element whose two indices start out as "none".
struct Element {
    Element() : m_firstIndex(-1), m_secondIndex(-1) {}

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int m_firstIndex;
    int m_secondIndex;
    uint64_t unk30;
    uint64_t unk38;
};

// Havok's array storage: the elements, their count, and the capacity with its flags.  src: Havok SDK naming
struct ElementArray {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }

    // Constructs a run of elements in place.
    static void Construct(Element* elements, int count)
    {
        for (int i = 0; i < count; ++i) {
            new (&elements[i]) Element;
        }
    }

    void FUN_141e1ff20(int newSize);

    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Sets the number of elements, growing the storage when needed (to at least double the capacity) and constructing
// every new element.
void ElementArray::FUN_141e1ff20(int newSize)
{
    int capacity = getCapacity();
    if (capacity < newSize) {
        int doubled = 2 * capacity;
        int newCapacity = (newSize < doubled) ? doubled : newSize;
        FUN_1414d7140(DAT_14382a4d0, this, newCapacity, sizeof(Element));
    }

    Construct(m_data + m_size, newSize - m_size);
    m_size = newSize;
}
}   // namespace f4m_141e1ff20

// @f4 0x141e1ffc0
namespace f4m_141e1ffc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02f18;
extern const char DAT_142e3d85c[]; // "Ot" timer object-name marker
extern const char DAT_142c630d0[]; // "Et" timer end marker
extern const char DAT_142e3d860[]; // "TtExecute Operators"

enum hkJobType;

struct hkJob
{
    unsigned char m_jobSubType;
    unsigned char m_jobType;
    unsigned char m_jobSpuType;
    unsigned char m_padding[13];
};

class hkJobQueue
{
public:
    enum JobPriority { JOB_HIGH_PRIORITY, JOB_LOW_PRIORITY };
    enum WaitStatus { WAIT_FOR_NEXT_JOB, DO_NOT_WAIT_FOR_NEXT_JOB };
    enum JobStatus { GOT_NEXT_JOB, NO_JOBS_AVAILABLE, ALL_JOBS_FINISHED };

    struct JobQueueEntry : hkJob
    {
        unsigned char m_data[240];
    };

    JobStatus finishAddAndGetNextJob(hkJobType type, JobPriority priority, JobQueueEntry& job, WaitStatus wait);
    JobStatus finishJobAndGetNextJob(const JobQueueEntry* finishedJob, JobQueueEntry& nextJob, WaitStatus wait);
};

class hclWorld
{
public:
    bool _reusingBuffers() const;
    void* _getNextAvailableBuffer();
};

class hclOperator;
class hclClothInstance;

class hclOperatorExecutionData
{
public:
    char m_padding[8];
    hclWorld* m_world;
    hclClothInstance* m_clothInstance;
    void* m_buffer;
    char m_paddingBeforeTime[4];
    float m_executionTime;
};

class hclOperatorDispatcher
{
public:
    static void _dispatchCpu(const hclOperator* op, const hclOperatorExecutionData& executionData);
};

class hclOperatorSequence
{
public:
    char m_padding[0x18];
    const int* m_operatorIndices;
    int m_numOperators;
};

class hclClothData
{
public:
    char m_padding[0x10];
    uintptr_t m_name;
    char m_paddingBeforeOperators[0x30];
    const hclOperator** m_operators;
    char m_paddingBeforeSequences[8];
    const hclOperatorSequence** m_operatorSequences;
};

class hclClothInstance
{
public:
    void _preExecuteCloth(hclOperatorExecutionData& executionData);
    void _postExecuteCloth(hclOperatorExecutionData& executionData);

    char m_padding[0x10];
    const hclClothData* m_clothData;
    int m_operatorSequenceIndex;
};

// src: reasoned (per-thread Havok timer stream, read through TlsGetValue)
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_time1;
    };

    struct ObjectNameCommand : TimerCommand
    {
        const char* m_objectName;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

extern uint64_t FUN_141a772f0(); // hkStopwatch::getTickCounter
extern uint64_t FUN_141a77300(); // hkStopwatch::getTicksPerSecond

class hkStopwatch
{
public:
    hkStopwatch(const char* name = 0)
        : m_name(name)
    {
        reset();
    }

    void reset()
    {
        m_ticks_at_start = 0;
        m_ticks_total = 0;
        m_ticks_at_split = 0;
        m_split_total = 0;
        m_running_flag = false;
        m_num_timings = 0;
    }

    void start();
    void stop();
    uint64_t getElapsedTicks() const;
    float getElapsedSeconds() const;

protected:
    static float divide64(uint64_t elapsedTicks, uint64_t ticksPerSecond);

    uint64_t m_ticks_at_start;
    uint64_t m_ticks_total;
    uint64_t m_ticks_at_split;
    uint64_t m_split_total;
    bool m_running_flag;
    int m_num_timings;
    const char* m_name;
};

// @f4-second-body 0x1419c8110
inline void hkStopwatch::start()
{
    m_running_flag = true;
    m_ticks_at_start = FUN_141a772f0();
    m_ticks_at_split = m_ticks_at_start;
}

// @f4-second-body 0x1419c8130
inline void hkStopwatch::stop()
{
    m_running_flag = false;
    uint64_t ticksNow = FUN_141a772f0();
    m_ticks_total += ticksNow - m_ticks_at_start;
    m_split_total += ticksNow - m_ticks_at_split;
    ++m_num_timings;
}

// @f4-second-body 0x1419c7c40
inline uint64_t hkStopwatch::getElapsedTicks() const
{
    uint64_t ticks = m_ticks_total;
    if (m_running_flag)
    {
        ticks += FUN_141a772f0() - m_ticks_at_start;
    }
    return ticks;
}

// @f4-second-body 0x1419c7c00
inline float hkStopwatch::getElapsedSeconds() const
{
    return divide64(getElapsedTicks(), FUN_141a77300());
}

// src: reasoned (the job entry viewed as the cloth job; execution data follows the 16-byte hkJob header)
struct hclFullClothJob : public hkJob
{
    hclOperatorExecutionData m_executionData;
};

// src: PC_PDB_2019 0x141e1ffc0
hkJobQueue::JobStatus hclFullClothJobCpu(hkJobQueue& jobQueue, hkJobQueue::JobQueueEntry& jobInOut)
{
    hclFullClothJob& job = static_cast<hclFullClothJob&>(static_cast<hkJob&>(jobInOut));
    hclClothInstance* instance = job.m_executionData.m_clothInstance;
    const hclClothData* clothData = instance->m_clothData;
    const int sequenceIndex = instance->m_operatorSequenceIndex;
    const hclOperatorSequence* sequence = clothData->m_operatorSequences[sequenceIndex];

    if (job.m_executionData.m_world->_reusingBuffers())
    {
        void* buffer = job.m_executionData.m_world->_getNextAvailableBuffer();
        job.m_executionData.m_buffer = buffer;
        if (!buffer)
        {
            return jobQueue.finishAddAndGetNextJob(static_cast<hkJobType>(jobInOut.m_jobType),
                hkJobQueue::JOB_LOW_PRIORITY, jobInOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
        }
    }

    hkStopwatch stopwatch;
    stopwatch.start();

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    if (stream->m_end < stream->m_capacityMinus16)
    {
        hkMonitorStream* objectStream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
        const hclClothInstance* cloth = job.m_executionData.m_clothInstance;
        hkMonitorStream::ObjectNameCommand* command =
            reinterpret_cast<hkMonitorStream::ObjectNameCommand*>(objectStream->m_end);
        command->m_commandAndMonitor = DAT_142e3d85c;
        command->m_objectName = reinterpret_cast<const char*>(cloth->m_clothData->m_name & ~uintptr_t(1));
        const uint64_t ticks = __rdtsc();
        const unsigned long tlsIndex = DAT_145b02f18; // the timer macro reads the TLS slot again before the store
        command->m_time0 = static_cast<uint32_t>(ticks);
        static_cast<hkMonitorStream*>(TlsGetValue(tlsIndex))->m_end = reinterpret_cast<char*>(command + 1);
    }

    job.m_executionData.m_clothInstance->_preExecuteCloth(job.m_executionData);

    stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    if (stream->m_end < stream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream->m_end);
        command->m_commandAndMonitor = DAT_142e3d860;
        command->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(command + 1);
    }

    for (int i = 0; i < sequence->m_numOperators; ++i)
    {
        const hclOperator* op = clothData->m_operators[sequence->m_operatorIndices[i]];
        hclOperatorDispatcher::_dispatchCpu(op, job.m_executionData);
    }

    stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    if (stream->m_end < stream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream->m_end);
        command->m_commandAndMonitor = DAT_142c630d0;
        command->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(command + 1);
    }

    stopwatch.stop();
    job.m_executionData.m_executionTime = stopwatch.getElapsedSeconds();
    job.m_executionData.m_clothInstance->_postExecuteCloth(job.m_executionData);

    stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    if (stream->m_end < stream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream->m_end);
        command->m_commandAndMonitor = DAT_142c630d0;
        command->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(command + 1);
    }

    return jobQueue.finishJobAndGetNextJob(&jobInOut, jobInOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}
}   // namespace f4m_141e1ffc0
