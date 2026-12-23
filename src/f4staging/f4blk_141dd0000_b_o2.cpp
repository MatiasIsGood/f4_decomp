// src/f4staging/f4blk_141dd0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x141ddb040
namespace f4m_141ddb040 {
struct Obj {
    char m_pad[0x1c8];
    unsigned char m_value;
};

void FUN_141ddb040(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_141ddb040

// @f4 0x141ddb050
namespace f4m_141ddb050 {
// src: PC_PDB_2019 0x141ddb050
class hclCollidable;
namespace hkString { int strCmp(const char* a, const char* b); }
class hkStringPtr { public: const char* cString() const { return (const char*)((unsigned __int64)m_s & ~1ULL); } const char* m_s; };
class hclCollidable { public: char pad0[0x10]; hkStringPtr m_name; char pad1[0x78]; };
class hclSimClothData { public: char pad[0xb0]; unsigned int m_numCollidables; };
class hclSimClothInstance {
public:
    const hclCollidable* getRuntimeCollidable(const char* collidableName) const;
    char pad0[0x10];
    const hclSimClothData* m_simClothData;
    char pad1[0xe8 - 0x18];
    unsigned int m_nWorld;
    char pad2[0x1b8 - 0xec];
    int m_runtimeCollidablesSize;
    int m_runtimeCollidablesCapacity;
    hclCollidable* m_runtimeCollidables;
};
const hclCollidable* hclSimClothInstance::getRuntimeCollidable(const char* collidableName) const
{
    if (!m_runtimeCollidables) return 0;
    unsigned int n0 = m_simClothData->m_numCollidables;
    unsigned int n1 = m_nWorld;
    for (unsigned int i = 0; i < n0; i++) {
        const hclCollidable* c = &m_runtimeCollidables[i];
        const char* nm = c->m_name.cString();
        int r;
        if (nm) { r = collidableName ? hkString::strCmp(nm, collidableName) : 1; }
        else r = collidableName ? -1 : 0;
        if (r == 0) return c;
    }
    for (unsigned int i = 0; i < n1; i++) {
        const hclCollidable* c = &m_runtimeCollidables[n0 + i];
        const char* nm = c->m_name.cString();
        int r;
        if (nm) { r = collidableName ? hkString::strCmp(nm, collidableName) : 1; }
        else r = collidableName ? -1 : 0;
        if (r == 0) return c;
    }
    return 0;
}
}   // namespace f4m_141ddb050

// @f4 0x141ddb240
namespace f4m_141ddb240 {
template <class T>
struct ObjectArray
{
    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct SlotState
{
    bool enabled;
    uint8_t unk01;
    uint16_t unk02;
    uint32_t unk04;
};

// Owner of the slot table: slot states at +0x118, slot count at +0x148.
struct SlotOwner
{
    SlotState* GetSlots() const { return *reinterpret_cast<SlotState* const*>(reinterpret_cast<const uint8_t*>(this) + 0x118); }
    uint32_t GetSlotCount() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x148); }
};

struct Member
{
    uint8_t IsActive() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x80); }
};

struct Group
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t count;
};

// Settings block returned by the controller; flag byte at +0x1d.
struct Settings
{
    uint8_t IsEnabled() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x1d); }
};

struct Controller
{
    void* vtable;
    void* unk08;
    SlotOwner* owner;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    ObjectArray<void*> slotObjects;
    ObjectArray<Member*> members;
    void* target;
    Group* first;
    Group* second;

    Settings* FUN_141ddaf30();
    bool FUN_141ddb240();
};

// Returns whether more than one participant is active.
bool Controller::FUN_141ddb240()
{
    int count = 0;
    for (int i = 0; i < slotObjects.size; ++i)
    {
        if (slotObjects.data[i] && owner->GetSlots()[i].enabled)
            ++count;
    }
    for (int i = 0; i < members.size; ++i)
    {
        Member* member = members.data[i];
        if (member && member->IsActive())
            ++count;
    }
    if (FUN_141ddaf30()->IsEnabled())
    {
        if ((first && first->count) || (second && second->count))
        {
            if (owner->GetSlotCount() > 0 && target)
                ++count;
        }
    }
    return count > 1;
}
}   // namespace f4m_141ddb240

// @f4 0x141ddb480
namespace f4m_141ddb480 {
struct SpinLockedResource_141ddb480 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
};

struct SpinGuardedBlock_141ddb480 {
    uint8_t unk00[0x08];
    union {
        uint32_t lockWord;
        struct {
            uint16_t lockCount;
            uint16_t waiterCount;
        };
    };
};

struct ResourceOwner_141ddb480 {
    uint8_t unk00[0xf0];
    SpinGuardedBlock_141ddb480* guard;
    void* slotF8;
    void* slot100;
};

void FUN_141ddb040(ResourceOwner_141ddb480* owner, uint32_t mode);

void FUN_141ddb480(ResourceOwner_141ddb480* owner)
{
    SpinGuardedBlock_141ddb480* guard = owner->guard;
    if (guard->waiterCount != 0) {
        uint32_t observed;
        uint32_t desired;
        do {
            observed = guard->lockWord;
            desired = (observed - 1) ^ observed;
            desired = (desired & 0xffff) ^ observed;
        } while (_InterlockedCompareExchange((long*)&guard->lockWord, desired, observed) != observed);
        if ((uint16_t)desired == 0) {
            ((SpinLockedResource_141ddb480*)guard)->unk18();
        }
    }

    owner->guard = nullptr;
    owner->slotF8 = nullptr;
    owner->slot100 = nullptr;
    FUN_141ddb040(owner, 0);
}
}   // namespace f4m_141ddb480

// @f4 0x141ddb560
namespace f4m_141ddb560 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void FUN_1414aea50(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    void* m_heap;
};

void FUN_141ddb560(void* p) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    FUN_1414aea50(r->m_heap, p);
}
}   // namespace f4m_141ddb560

// @f4 0x141ddb710
namespace f4m_141ddb710 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141ddb710(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141ddb710

// @f4 0x141ddb770
namespace f4m_141ddb770 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141ddb770 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item141ddb770 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141ddb770 {
    Item141ddb770* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_141ddb770();
};

// hkArray::clearAndDeallocate.
void HavokArray141ddb770::FUN_141ddb770()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141ddb770*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141ddb770)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141ddb770

// @f4 0x141ddb7d0
namespace f4m_141ddb7d0 {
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
void FUN_141ddb7d0(ValueBuffer* buffer)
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
}   // namespace f4m_141ddb7d0

// @f4 0x141ddb860
namespace f4m_141ddb860 {
extern "C" void FUN_1414b01c0(void* self);
extern "C" void* DAT_142e45bb8;
extern "C" void* DAT_142c4a7c0;

struct Cls_141ddb860 {
    void* vtable;
    uint8_t unk08[0x80];
    void* unk88;
};

struct RefCounted_141ddb860 {
    void* vtable;
    volatile long refCount;
    uint16_t unk0c;
    uint16_t unk0e;
};

extern "C" void FUN_141ddb860(Cls_141ddb860* self)
{
    self->vtable = &DAT_142e45bb8;
    RefCounted_141ddb860* rc = static_cast<RefCounted_141ddb860*>(self->unk88);
    if (*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rc) + 0xa) != 0) {
        long old;
        long val;
        do {
            old = rc->refCount;
            val = old - 1;
            val ^= old;
            val = (val & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(&rc->refCount, val, old) != old);
        if ((val & 0xffff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[3])(rc);
        }
    }
    FUN_1414b01c0(&self->unk08[8]);
    self->vtable = &DAT_142c4a7c0;
}
}   // namespace f4m_141ddb860

// @f4 0x141ddb8d0
namespace f4m_141ddb8d0 {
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
void* FUN_141ddb8d0()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141ddb8d0

// @f4 0x141ddb900
namespace f4m_141ddb900 {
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
void* FUN_141ddb900(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141ddb900

// @f4 0x141ddb930
namespace f4m_141ddb930 {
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
void* FUN_141ddb930(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141ddb930

// @f4 0x141ddb960
namespace f4m_141ddb960 {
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
void FUN_141ddb960(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141ddb960

// @f4 0x141ddb9a0
namespace f4m_141ddb9a0 {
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
void FUN_141ddb9a0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141ddb9a0

// @f4 0x141ddb9f0
namespace f4m_141ddb9f0 {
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
void FUN_141ddb9f0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141ddb9f0

// @f4 0x141ddba90
namespace f4m_141ddba90 {
void FUN_141ddb860(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclCollidable; REASONED destroys the object and conditionally releases its storage.
void* DeletehclCollidable(void* object, uint32_t flags) {
    FUN_141ddb860(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 144 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141ddba90

// @f4 0x141ddbaf0
namespace f4m_141ddbaf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

// Stand-in for hclSimClothInstance (src: RTTI); its destructor is FUN_141dda250.
class hclSimClothInstance_FUN_141dda250
{
public:
    virtual ~hclSimClothInstance_FUN_141dda250();

    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        hclSimClothInstance_FUN_141dda250* object = static_cast<hclSimClothInstance_FUN_141dda250*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* FUN_141ddbaf0(uint32_t flags);

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[0x1E0 - 0xC];
};

// Deleting destructor.

void* hclSimClothInstance_FUN_141dda250::FUN_141ddbaf0(uint32_t flags)
{
    this->hclSimClothInstance_FUN_141dda250::~hclSimClothInstance_FUN_141dda250();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_141ddbaf0

// @f4 0x141ddbb50
namespace f4m_141ddbb50 {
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
    void FUN_141ddbb50(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141ddbb50(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141ddbb50

// @f4 0x141ddbbb0
namespace f4m_141ddbbb0 {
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
    void FUN_141ddbbb0(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141ddbbb0(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141ddbbb0

// @f4 0x141ddbc10
namespace f4m_141ddbc10 {
typedef float Element;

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
    void FUN_141ddbc10(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141ddbc10(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141ddbc10

// @f4 0x141ddbc70
namespace f4m_141ddbc70 {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void FUN_1414d7200(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& FUN_141ddbc70(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::FUN_141ddbc70(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        FUN_1414d7200(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141ddbc70

// @f4 0x141ddbcc0
namespace f4m_141ddbcc0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_141ddbcc0(Allocator& allocator, const Element& value);
};
void Array::FUN_141ddbcc0(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141ddbcc0

// @f4 0x141ddbd50
namespace f4m_141ddbd50 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141ddbd50(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141ddbd50

// @f4 0x141ddbdb0
namespace f4m_141ddbdb0 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141ddbdb0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item141ddbdb0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141ddbdb0 {
    Item141ddbdb0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_141ddbdb0();
};

// hkArray::clearAndDeallocate.
void HavokArray141ddbdb0::FUN_141ddbdb0()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141ddbdb0*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141ddbdb0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141ddbdb0

// @f4 0x141ddbe10
namespace f4m_141ddbe10 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141ddbe10(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141ddbe10

// @f4 0x141ddbe70
namespace f4m_141ddbe70 {
struct Element
{
    uint64_t first;
    uint64_t second;
};

struct Array
{
    Element *data;
    int32_t size;
    uint32_t capacity;
};

extern char DAT_14382a4d0;
void FUN_1414d7200(void *allocator, Array *array, unsigned int elementSize);

Element *FUN_141ddbe70(Array *array)
{
    if (array->size == (array->capacity & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 16);
    return &array->data[array->size++];
}
}   // namespace f4m_141ddbe70

// @f4 0x141ddbf60
namespace f4m_141ddbf60 {
// src: PC_PDB_2019 0x141ddbf60
struct hclSimClothData
{
    struct OverridableSimulationInfo
    {
        char pad[0x1d];
        bool m_landscapeCollision; // 0x1d
    };
    char pad[0x148];
    unsigned int m_numLandscapeParticles; // 0x148
};

struct hclCollidableList_x
{
    char pad[0x18];
    int m_size; // 0x18
};

class hclSimClothInstance
{
public:
    bool isLandscapeCollisionEnabled() const;
    const hclSimClothData::OverridableSimulationInfo& getSimulationInfo() const;
    char pad[0x10];
    const hclSimClothData* m_simClothData;  // 0x10
    char pad18[0xd8];
    void* m_landscapeCollidable;            // 0xf0
    hclCollidableList_x* m_collidablesA;    // 0xf8
    hclCollidableList_x* m_collidablesB;    // 0x100
};

bool hclSimClothInstance::isLandscapeCollisionEnabled() const
{
    if (!getSimulationInfo().m_landscapeCollision)
        return false;
    return ((m_collidablesA && m_collidablesA->m_size) || (m_collidablesB && m_collidablesB->m_size))
        && m_simClothData->m_numLandscapeParticles > 0 && m_landscapeCollidable != 0;
}
}   // namespace f4m_141ddbf60

// @f4 0x141ddbfd0
namespace f4m_141ddbfd0 {
// FUN_141ddbfd0: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_141ddbfd0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141ddbfd0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141ddbfd0(const uint64_t& t);
}   // namespace f4m_141ddbfd0
