// src/f4staging/f4blk_1416e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1416e5010
namespace f4m_1416e5010 {
struct hknpBodyIdBaseDiscriminant {};

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    __forceinline hknpBodyId() {}
    explicit __forceinline hknpBodyId(int v) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(v) {}
};

struct hknpBody
{
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    hkUint32 m_flags;
    hkUint32 m_unk44;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint64_t m_unk70;
    int m_activeListIndex;
    hkUint32 m_unk7c;
    uint64_t m_unk80;
    uint64_t m_unk88;
};

// src: PC_PDB_2019 0x1416e5010
class hknpBodyManager
{
protected:
    void removeSingleBodyFromActiveList(hknpBodyId bodyId);

    void* m_world;
    void* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkUint16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<const char*, hkContainerHeapAllocator> m_bodyNames;
    uint64_t m_propertyMap[2];
    hkUint32 m_numAllocatedBodies;
    hkUint32 m_numMarkedBodies;
    hkUint32 m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<hkUint8, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<hkUint64, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<hkUint32, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

void hknpBodyManager::removeSingleBodyFromActiveList(hknpBodyId bodyId)
{
    hknpBody& body = m_bodies[bodyId.value()];
    int lastIndex = m_activeBodyIds.getSize() - 1;
    int activeIndex = body.m_activeListIndex;
    if (activeIndex < lastIndex)
    {
        hknpBodyId lastBodyId = m_activeBodyIds[lastIndex];
        m_bodies[lastBodyId.value()].m_activeListIndex = activeIndex;
        m_activeBodyIds[activeIndex] = lastBodyId;
    }
    m_activeBodyIds.popBack();
    body.m_flags &= ~8u;
    body.m_flags |= 0x1000u;
    body.m_activeListIndex = 0x7fffffff;
    m_bodyIdToCellIndexMap[bodyId.value()] = 0xff;
}
}   // namespace f4m_1416e5010

// @f4 0x1416e5090
namespace f4m_1416e5090 {
// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

// src: PC_PDB_2019 (hknpBody, the fields used here)
class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_SCHEDULED_FOR_ADD = 0x40000
    };

    char m_unused[0x40];
    hkFlags<FlagsEnum, unsigned int> m_flags;    // 40
    char m_unused2[0x4c];
};

// The container heap allocator instance (hkContainerHeapAllocator::s_alloc in the SDK; not in the symbol map).
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

class hknpWorld;
class hknpMotionManager;

// src: PC_PDB_2019 (hknpBodyManager)
class hknpBodyManager
{
public:
    enum ScheduledBodyFlagsEnum
    {
        ADD_ACTIVE = 1,
        ADD_INACTIVE = 4
    };

    enum { INVALID_INDEX = 0x7fffffff };

    struct ScheduledBodyChange
    {
        void clear();

        hknpBodyId m_bodyId;                                                // 0
        hkFlags<ScheduledBodyFlagsEnum, unsigned short> m_scheduledBodyFlags; // 4
        int m_pendingAddIndex;                                              // 8
    };

    void appendToPendingAddList(const hknpBodyId* ids, int numIds, hkFlags<ScheduledBodyFlagsEnum, unsigned short> addFlag);

    hknpWorld* m_world;                                         // 00
    hknpMotionManager* m_motionManager;                         // 08
    hkArray<hknpBody> m_bodies;                                 // 10
    char m_unused[0x68];
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;        // 88
    hkArray<unsigned int> m_scheduledBodyChangeIndices;         // 98
    hkArray<hknpBodyId> m_bodiesToAddAsActive;                  // a8
    hkArray<hknpBodyId> m_bodiesToAddAsInactive;                // b8
};

// src: PC_PDB_2019 0x1416e5090
void hknpBodyManager::appendToPendingAddList(const hknpBodyId* ids, int numIds, hkFlags<ScheduledBodyFlagsEnum, unsigned short> addFlag)
{
    hkArray<hknpBodyId>* pendingList = 0;
    if (addFlag.get() == ADD_ACTIVE)
    {
        pendingList = &m_bodiesToAddAsActive;
    }
    else if (addFlag.get() == ADD_INACTIVE)
    {
        pendingList = &m_bodiesToAddAsInactive;
    }

    for (int i = 0; i < numIds; i++)
    {
        hknpBodyId id = ids[i];
        int& changeIndex = (int&)m_scheduledBodyChangeIndices[id.value()];
        ScheduledBodyChange* change;
        if (changeIndex != INVALID_INDEX)
        {
            change = &m_scheduledBodyChanges[changeIndex];
        }
        else
        {
            changeIndex = m_scheduledBodyChanges.getSize();
            change = &m_scheduledBodyChanges._expandOne(DAT_14382a4d0);
            change->clear();
            change->m_bodyId = id;
        }
        change->m_pendingAddIndex = pendingList->getSize();
        change->m_scheduledBodyFlags.orWith(addFlag.get());
        pendingList->_pushBack(DAT_14382a4d0, id);
        m_bodies[ids[i].value()].m_flags.orWith(hknpBody::IS_SCHEDULED_FOR_ADD);
    }
}
}   // namespace f4m_1416e5090

// @f4 0x1416e5200
namespace f4m_1416e5200 {
class hknpWorld;

struct hknpBodyId {
    hkUint32 m_value;
};

class hknpBodyManager {
protected:
    void clearPendingAddLists();

private:
    enum ScheduledBodyFlagsEnum {
        ADD_BODY = 1,
        ADD_BODY_AND_ACTIVATE = 4
    };
    enum { INVALID_PENDING_ADD_INDEX = 0x7fffffff };

    struct ScheduledBodyChange {
        hknpBodyId m_bodyId;
        hkFlags<ScheduledBodyFlagsEnum, unsigned short> m_flags;
        int m_pendingAddIndex;
    };
    static_assert(sizeof(ScheduledBodyChange) == 12, "Scheduled body change stride");

    hknpWorld* m_world;
    unsigned char precedingScheduledChanges[0x88 - sizeof(hknpWorld*)];
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<int, hkContainerHeapAllocator> m_bodyIdToScheduledChangeIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_pendingAddBodies;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_pendingAddAndActivateBodies;
};

// src: PC_PDB_2019 0x1416e5200
void hknpBodyManager::clearPendingAddLists()
{
    m_pendingAddBodies.clear();
    m_pendingAddAndActivateBodies.clear();

    const int count = m_scheduledBodyChanges.getSize();
    for (int i = 0; i < count; ++i) {
        m_scheduledBodyChanges[i].m_flags.clear(ADD_BODY | ADD_BODY_AND_ACTIVATE);
        m_scheduledBodyChanges[i].m_pendingAddIndex = INVALID_PENDING_ADD_INDEX;
    }
}
}   // namespace f4m_1416e5200

// @f4 0x1416e5250
namespace f4m_1416e5250 {
struct Node_1416e5250
{
    uint8_t unk00[0x88];      
    void* items;              
    int32_t count;            
    uint8_t unk94[4];         
    int32_t* indices;         
};

void FUN_1416e5250(Node_1416e5250* node)
{
    int64_t count = node->count;
    if (count > 0)
    {
        int32_t i = 0;
        do
        {
            int32_t index = *(int32_t*)((uint8_t*)node->items + i);
            node->indices[index] = 0x7fffffff;
            i += 0xc;
            --count;
        } while (count != 0);
        node->count = (int32_t)count;
    }
    else
    {
        node->count = 0;
    }
}
}   // namespace f4m_1416e5250

// @f4 0x1416e52b0
namespace f4m_1416e52b0 {
// src: REASONED returns the larger of two signed integers.
int MaximumSignedInt(int a, int b) {
    return a > b ? a : b;
}
}   // namespace f4m_1416e52b0

// @f4 0x1416e52c0
namespace f4m_1416e52c0 {
// src: REASONED returns the smaller of two signed integers.
int MinimumSignedInt(int a, int b) {
    return a < b ? a : b;
}
}   // namespace f4m_1416e52c0

// @f4 0x1416e52d0
namespace f4m_1416e52d0 {
// src: REASONED returns the smaller of two unsigned integers.
unsigned MinimumUnsignedInt(unsigned a, unsigned b) {
    return a < b ? a : b;
}
}   // namespace f4m_1416e52d0

// @f4 0x1416e52e0
namespace f4m_1416e52e0 {
// src: REASONED returns the larger of two unsigned integers.
unsigned MaximumUnsignedInt(unsigned a, unsigned b) {
    return a > b ? a : b;
}
}   // namespace f4m_1416e52e0

// @f4 0x1416e52f0
namespace f4m_1416e52f0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void FUN_1416e52f0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_1416e52f0

// @f4 0x1416e5300
namespace f4m_1416e5300 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void FUN_1416e5300(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_1416e5300

// @f4 0x1416e5310
namespace f4m_1416e5310 {
// Does nothing (an empty override or callback).
void FUN_1416e5310()
{
}
}   // namespace f4m_1416e5310

// @f4 0x1416e5320
namespace f4m_1416e5320 {
// The source array.  src: reasoned name
struct Src
{
    uint32_t* data;    // +0x00
    int32_t   count;   // +0x08
};

// The destination array.  src: reasoned name
struct Dst
{
    uint32_t* data;      // +0x00
    int32_t   capacity;  // +0x08
};

// Copies up to the destination's capacity of dwords.  src: reasoned name
void FUN_1416e5320(Dst* dst, Src* src)
{
    int32_t count = src->count;
    if (dst->capacity < count)
        count = dst->capacity;

    uint32_t* s = src->data;
    uint32_t* d = dst->data;
    if (count <= 0)
        return;

    uint64_t n = (uint32_t)count;
    do
    {
        *d++ = *s++;
    } while (--n);
}
}   // namespace f4m_1416e5320

// @f4 0x1416e5360
namespace f4m_1416e5360 {
// Does nothing (an empty override or callback).
void FUN_1416e5360()
{
}
}   // namespace f4m_1416e5360

// @f4 0x1416e5370
namespace f4m_1416e5370 {
// Does nothing (an empty override or callback).
void FUN_1416e5370()
{
}
}   // namespace f4m_1416e5370

// @f4 0x1416e5380
namespace f4m_1416e5380 {
// Does nothing (an empty override or callback).
void FUN_1416e5380()
{
}
}   // namespace f4m_1416e5380

// @f4 0x1416e5390
namespace f4m_1416e5390 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

struct ThreadContext_1416e5390 {
    char unk00[0x58];
    void* allocator;  // 58
};

void* FUN_1414ae960(void* allocator, unsigned int size, unsigned int alignment);

// src: Windows import (TlsGetValue); allocates count 144-byte items with the alignment from this thread allocator. Name unknown.
void* FUN_1416e5390(unsigned int alignment, unsigned int count)
{
    ThreadContext_1416e5390* context = static_cast<ThreadContext_1416e5390*>(TlsGetValue(DAT_145b02960));
    return FUN_1414ae960(context->allocator, count * 144, alignment);
}
}   // namespace f4m_1416e5390

// @f4 0x1416e53d0
namespace f4m_1416e53d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void FUN_1414ae9c0(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    void* m_heap;
};

void FUN_1416e53d0(void* p) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    FUN_1414ae9c0(r->m_heap, p);
}
}   // namespace f4m_1416e53d0

// @f4 0x1416e5400
namespace f4m_1416e5400 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

class Allocator_1416e5400 {
public:
    virtual void Slot00();
    virtual void* Slot01(unsigned int size);
};

struct ThreadContext_1416e5400 {
    char unk00[0x58];
    Allocator_1416e5400* allocator;  // 58
};

// src: Windows import (TlsGetValue); allocates the size from this thread allocator (slot 1). Name unknown.
void* FUN_1416e5400(unsigned int size)
{
    ThreadContext_1416e5400* context = static_cast<ThreadContext_1416e5400*>(TlsGetValue(DAT_145b02960));
    return context->allocator->Slot01(size);
}
}   // namespace f4m_1416e5400

// @f4 0x1416e5430
namespace f4m_1416e5430 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t DAT_145b02960;

struct TlsBlock_1414c6a10 {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" void FUN_1416e5430(void* self, uint32_t value)
{
    TlsBlock_1414c6a10* tls = static_cast<TlsBlock_1414c6a10*>(TlsGetValue(DAT_145b02960));
    void** obj = static_cast<void**>(tls->unk58);
    void** vtable = static_cast<void**>(*obj);
    typedef void (*Func)(void*, void*, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[2]);
    func(obj, self, value);
}
}   // namespace f4m_1416e5430

// @f4 0x1416e5570
namespace f4m_1416e5570 {
// The table this map is built from.  src: reasoned name
extern "C" uint8_t DAT_14382a4d0[];

// Builds the map storage for the given bucket count.  src: reasoned name
extern "C" void FUN_1416e6520(void* pMap, void* pTable, uint32_t uiCount);

// The map object.  src: reasoned name
struct Map
{
    void* m_pData;       // 0x00
    uint32_t m_uiSize;   // 0x08
    uint32_t m_uiIndex;  // 0x0c

    Map(int32_t iBucketCount);
};

Map::Map(int32_t iBucketCount) : m_pData(NULL), m_uiSize(0), m_uiIndex(0xFFFFFFFF)
{
    if (iBucketCount != 0)
        FUN_1416e6520(this, DAT_14382a4d0, iBucketCount);
}
}   // namespace f4m_1416e5570

// @f4 0x1416e55c0
namespace f4m_1416e55c0 {
void FUN_1416e6150(void* apThis);

void* FUN_1416e55c0(void* apThis)
{
	FUN_1416e6150(apThis);
	return apThis;
}
}   // namespace f4m_1416e55c0

// @f4 0x1416e5620
namespace f4m_1416e5620 {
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

void FUN_1416e5620(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 12);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1416e5620

// @f4 0x1416e5680
namespace f4m_1416e5680 {
struct Allocator
{
    virtual void Reserved00();
    virtual void Reserved08();
    virtual void Reserved10();
    virtual void Reserved18();
    virtual void Free(void* memory, uint32_t size);
};

extern Allocator DAT_14382a4d0;

struct SixteenByteArray
{
    void* data;
    uint32_t size;
    uint32_t capacityAndFlags; // low 30 bits: capacity in elements; top bit: storage not owned

    void FUN_1416e5680();
};

// Empties the array and releases its storage when it owns it.
void SixteenByteArray::FUN_1416e5680()
{
    size = 0;
    if (static_cast<int32_t>(capacityAndFlags) >= 0)
    {
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Free(data, (capacityAndFlags & 0x3fffffff) * 16);
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1416e5680

// @f4 0x1416e56e0
namespace f4m_1416e56e0 {
struct _1416e56e0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _1416e56e0_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1416e56e0_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1416e56e0_Alloc*)DAT_14382a4d0)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_1416e56e0

// @f4 0x1416e5790
namespace f4m_1416e5790 {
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
void* FUN_1416e5790()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1416e5790

// @f4 0x1416e57f0
namespace f4m_1416e57f0 {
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
void FUN_1416e57f0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_1416e57f0

// @f4 0x1416e5850
namespace f4m_1416e5850 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void FUN_1416e5850(MemoryInterface& memory);
};
void Buffer::FUN_1416e5850(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*12);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_1416e5850

// @f4 0x1416e58a0
namespace f4m_1416e58a0 {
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
    void FUN_1416e58a0(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_1416e58a0(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1416e58a0

// @f4 0x1416e5900
namespace f4m_1416e5900 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void FUN_1416e5900(MemoryInterface& memory);
};
void Buffer::FUN_1416e5900(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*144);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_1416e5900

// @f4 0x1416e5950
namespace f4m_1416e5950 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_1416e5950(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1416e5950

// @f4 0x1416e59c0
namespace f4m_1416e59c0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_1416e59c0(hkArray16* self, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace f4m_1416e59c0

// @f4 0x1416e5b50
namespace f4m_1416e5b50 {
void FUN_1416e5b50(int64_t *argument1)



{

  int value1;

  int64_t value2;

  int64_t value3;

  

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;

  value3 = (int64_t)value1;

  if (0 < value1) {

    value2 = 0;

    do {

      *(uint16_t *)(value2 + *argument1) = 0xffff;

      value3 = value3 + -1;

      value2 = value2 + 0x10;

    } while (value3 != 0);

  }

  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;

  return;

}
}   // namespace f4m_1416e5b50

// @f4 0x1416e5b90
namespace f4m_1416e5b90 {
// src: reasoned name unknown; kept as the placeholder.

// Allocator interface whose fifth virtual releases a block of a given byte size.
struct Allocator1416e5b90 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint8_t DAT_14382a4d0[];

// Array of 12-byte elements; the top bit of the capacity marks storage it does not own.
struct Array1416e5b90 {
    void* data;
    uint32_t size;
    uint32_t capacity;

    void FreeBuffer() {
        if (!(capacity & 0x80000000)) {
            reinterpret_cast<Allocator1416e5b90*>(DAT_14382a4d0)->Deallocate(data, (capacity & 0x3fffffff) * 12);
        }
        data = 0;
        capacity = 0x80000000;
    }

    void FUN_1416e5b90();
};

// Empties the array and releases its buffer when it owns one.
void Array1416e5b90::FUN_1416e5b90()
{
    size = 0;
    FreeBuffer();
}
}   // namespace f4m_1416e5b90

// @f4 0x1416e5bf0
namespace f4m_1416e5bf0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1416e5bf0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1416e5bf0

// @f4 0x1416e5c50
namespace f4m_1416e5c50 {
struct _1416e5c50_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _1416e5c50_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1416e5c50_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1416e5c50_Alloc*)DAT_14382a4d0)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_1416e5c50

// @f4 0x1416e5cb0
namespace f4m_1416e5cb0 {
extern "C" void FUN_1416e5b50(void* self);

struct Cls_1416e5cb0 {
    void* data;
    uint32_t flags;
    uint32_t count;
};

extern "C" void FUN_1416e5cb0(Cls_1416e5cb0* self, void* allocator)
{
    FUN_1416e5b50(self);
    if ((self->flags & 0x80000000U) == 0) {
        uint32_t count = self->count + 1;
        void** vtbl = *reinterpret_cast<void***>(allocator);
        void* data = self->data;
        typedef void (*FreeFn)(void*, void*, uint32_t);
        FreeFn fn = reinterpret_cast<FreeFn>(vtbl[2]);
        fn(allocator, data, count << 4);
    }
    self->count = 0xFFFFFFFFU;
    self->data = nullptr;
    self->flags = 0;
}
}   // namespace f4m_1416e5cb0

// @f4 0x1416e5da0
namespace f4m_1416e5da0 {
struct Cls_1416e5da0 {
    uint8_t* data;
    uint32_t unk08;
    int32_t count;
};

extern "C" int64_t FUN_1416e5da0(Cls_1416e5da0* self, uint16_t key)
{
    int32_t count = self->count;
    uint16_t k = key;
    if (count <= 0) {
        return static_cast<int64_t>(count + 1);
    }
    uint8_t* data = self->data;
    uint32_t idx = (static_cast<uint32_t>(key) >> 4) * 0x9e3779b1U;
    idx &= static_cast<uint32_t>(count);
    for (;;) {
        uint16_t slot = *reinterpret_cast<uint16_t*>(data + static_cast<uint64_t>(idx) * 16);
        if (slot == 0xffff) {
            return static_cast<int64_t>(count + 1);
        }
        if (slot == k) {
            return static_cast<int64_t>(idx);
        }
        idx = (idx + 1) & static_cast<uint32_t>(count);
    }
}
}   // namespace f4m_1416e5da0

// @f4 0x1416e5e00
namespace f4m_1416e5e00 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x1416e5e00
    Iterator findOrInsertKey(hkMemoryAllocator& alloc, KEY key, VAL def)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); true; i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
            if (!OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }

        m_elem[i].key = key;
        m_elem[i].val = def;
        m_numElems++;
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

class hknpBodyManager
{
public:
    struct PropertyBuffer;
};

template Dummy* hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> >::findOrInsertKey(hkMemoryAllocator& alloc, unsigned short key, hknpBodyManager::PropertyBuffer* def);
}   // namespace f4m_1416e5e00

// @f4 0x1416e5ec0
namespace f4m_1416e5ec0 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1416e5ec0
    hkResult get(KEY key, VAL* out) const
    {
        Iterator it = findKey(key);
        if (isValid(it))
        {
            *out = getValue(it);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

class hknpBodyManager
{
public:
    struct PropertyBuffer;
};

template hkResult hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> >::get(unsigned short key, hknpBodyManager::PropertyBuffer** out) const;
}   // namespace f4m_1416e5ec0
