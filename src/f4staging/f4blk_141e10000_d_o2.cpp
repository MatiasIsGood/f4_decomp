// src/f4staging/f4blk_141e10000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141e1d040
namespace f4m_141e1d040 {
// The physics world a proxy runs in; this code only reads the previous AABB data.
struct PhysicsWorld
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    const void* previousAabbs;   // 0x38
};

// A character proxy: the physics proxy it drives sits at 0x10.
struct CharacterProxy
{
    uint64_t unk00;
    uint64_t unk08;
    PhysicsWorld* physicsProxy;   // 0x10
};

// Returns the world the character proxy runs in, or null when it has no physics proxy.
const void* FUN_141e1d040(const CharacterProxy* proxy)
{
    const PhysicsWorld* world = proxy->physicsProxy;
    if (world != NULL)
        return world->previousAabbs;
    return world;
}
}   // namespace f4m_141e1d040

// @f4 0x141e1d060
namespace f4m_141e1d060 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void* FUN_141e1d060(Obj* self) { return self->m_value ? *(void**)(self->m_value + 0x38) : 0; }
}   // namespace f4m_141e1d060

// @f4 0x141e1d080
namespace f4m_141e1d080 {
extern __declspec(thread) volatile int DAT_146a8c9c0[1];

struct ProxyBase
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
};

struct Proxy
{
    char pad00[0x20];
    ProxyBase base;
};

// src: PC_PDB_2019 0x141e1d080
void FUN_141e1d080(Proxy* self)
{
    int saved = DAT_146a8c9c0[0];
    DAT_146a8c9c0[0] = saved;
    self->base.v02();
}
}   // namespace f4m_141e1d080

// @f4 0x141e1d0c0
namespace f4m_141e1d0c0 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffffu, hknpBodyIdBaseDiscriminant> {
    explicit hknpBodyId(int value) : hkHandle(value) {}
};

class hknpCharacterProxy : public hkReferencedObject {
public:
    hknpBodyId getBodyId() const { return m_bodyId; }

private:
    unsigned char m_initialProxyState[0x20];
    hknpBodyId m_bodyId;
};

class bhkCharacterProxy {
public:
    void SyncCharCollectorBodyId();

private:
    hknpBodyId GethkBodyId() const
    {
        return spCharacterProxy ? spCharacterProxy->getBodyId() : hknpBodyId(hknpBodyId::InvalidValue);
    }

    unsigned char m_baseState[0x10];
    hknpCharacterProxy* spCharacterProxy;
    unsigned char m_collectorState[0x410 - 0x18];
    hknpBodyId m_collectorBodyId;
};

// src: PC_PDB_2019 0x141e1d0c0
void bhkCharacterProxy::SyncCharCollectorBodyId()
{
    m_collectorBodyId = GethkBodyId();
}
}   // namespace f4m_141e1d0c0

// @f4 0x141e1d100
namespace f4m_141e1d100 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_141e1bae0(void*);

void FUN_141e1d100(Object* apArg1)
{
    FUN_141e1bae0(&apArg1->m20);
}
}   // namespace f4m_141e1d100

// @f4 0x141e1d110
namespace f4m_141e1d110 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_141e1bb10(void*);

void FUN_141e1d110(Object* apArg1)
{
    FUN_141e1bb10(&apArg1->m20);
}
}   // namespace f4m_141e1d110

// @f4 0x141e1d120
namespace f4m_141e1d120 {
// Fields set by the hknpBSCharacterProxy constructor.
struct hknpBSCharacterProxy
{
    const void* const* vtable;
    char pad008[0xc8];
    __m128 orientation;
    char pad0e0[0x50];
    void* listener;
    bool registered;
};

extern const void* const DAT_142e9b010[];  // hknpBSCharacterProxy vtable
extern const __m128 DAT_142c66a90;

void FUN_141a6c310(hknpBSCharacterProxy* proxy);

// src: RTTI (hknpBSCharacterProxy vtable stored after the base constructor)
hknpBSCharacterProxy* hknpBSCharacterProxy_Construct(hknpBSCharacterProxy* proxy)
{
    FUN_141a6c310(proxy);
    proxy->orientation = DAT_142c66a90;
    proxy->listener = 0;
    proxy->registered = false;
    proxy->vtable = DAT_142e9b010;
    return proxy;
}
}   // namespace f4m_141e1d120

// @f4 0x141e1d170
namespace f4m_141e1d170 {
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
void* FUN_141e1d170(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141e1d170

// @f4 0x141e1d1a0
namespace f4m_141e1d1a0 {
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
void FUN_141e1d1a0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e1d1a0

// @f4 0x141e1d1f0
namespace f4m_141e1d1f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141e1cda0(void* self);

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

hkObj* target_141e1d1f0(hkObj* self, uint32_t flags) {
    FUN_141e1cda0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e1d1f0

// @f4 0x141e1d3f0
namespace f4m_141e1d3f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x80];
    unsigned char ma8; // +0xa8
};


void* FUN_141e1e240(Object*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141e1d3f0(Object* apArg1, void* apArg2)
{
    if ((void*)apArg1->m20 != (void*)apArg2)
    {
        if (apArg1->m20 != 0)
        {
            if (apArg1->ma8 != 0)
            {
                FUN_141e1e240(apArg1, apArg2);
            }
            HkRemoveReference(apArg1->m20);
        }
        apArg1->m20 = apArg2;
        if (apArg2 != 0)
        {
            HkAddReference(apArg2);
        }
    }
}
}   // namespace f4m_141e1d3f0
