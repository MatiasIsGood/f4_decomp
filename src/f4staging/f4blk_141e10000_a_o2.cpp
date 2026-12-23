// src/f4staging/f4blk_141e10000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <cstdint>
#include <intrin.h>
#include <new>
#include <emmintrin.h>

// @f4 0x141e1a200
namespace f4m_141e1a200 {
struct IntArrayOwner_141e1a200
{
    char unk00[0x28];
    int* items;          
    int count;           
    uint32_t unk34;      
    uint8_t flag;        
};

void FUN_141e1a200(IntArrayOwner_141e1a200* owner)
{
    int index = 0;
    if (owner->count > 0) {
        do {
            owner->items[index] = 1;
            ++index;
        } while (index < owner->count);
    }
    owner->flag = 0;
}
}   // namespace f4m_141e1a200

// @f4 0x141e1a240
namespace f4m_141e1a240 {
struct Rotation_141e1a240 {
    __m128 column0;
    __m128 column1;
    __m128 column2;
};

// Copies the rotation into `count` consecutive slots (placement copies; null slots are skipped).
void FUN_141e1a240(Rotation_141e1a240* slot, int count, const Rotation_141e1a240* value)
{
    int64_t left = count;
    if (count > 0) {
        do {
            if (slot) {
                *slot = *value;
            }
            ++slot;
        } while (--left);
    }
}
}   // namespace f4m_141e1a240

// @f4 0x141e1a270
namespace f4m_141e1a270 {
// Copies one source value into a run of destination slots.  src: reasoned name
void FUN_141e1a270(uint32_t* puiDst, int32_t iCount, const uint32_t* puiSrc)
{
    int64_t iLeft = iCount;
    if (iLeft > 0)
    {
        do
        {
            if (puiDst != NULL)
                *puiDst = *puiSrc;
            ++puiDst;
        } while (--iLeft != 0);
    }
}
}   // namespace f4m_141e1a270

// @f4 0x141e1a290
namespace f4m_141e1a290 {
// Does nothing (an empty override or callback).
void FUN_141e1a290()
{
}
}   // namespace f4m_141e1a290

// @f4 0x141e1a2a0
namespace f4m_141e1a2a0 {
void* FUN_141e1a2a0(void* self, long long off)
{
    return (char*)self + off;
}
}   // namespace f4m_141e1a2a0

// @f4 0x141e1a2b0
namespace f4m_141e1a2b0 {
void* FUN_141e1a2b0(void* self, long long off)
{
    return (char*)self + off;
}
}   // namespace f4m_141e1a2b0

// @f4 0x141e1a2c0
namespace f4m_141e1a2c0 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* FUN_141e1a2c0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace f4m_141e1a2c0

// @f4 0x141e1a2e0
namespace f4m_141e1a2e0 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* FUN_141e1a2e0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace f4m_141e1a2e0

// @f4 0x141e1a300
namespace f4m_141e1a300 {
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
void FUN_141e1a300(ValueBuffer* buffer)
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
}   // namespace f4m_141e1a300

// @f4 0x141e1a370
namespace f4m_141e1a370 {
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;
extern const void* const DAT_142c4a7c0[];

struct BaseObjectWithBuffer {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* data;
    uint32_t unk30;
    int32_t count;
};

void FUN_141e1a370(BaseObjectWithBuffer* object)
{
    int32_t count = object->count;
    object->unk30 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(object->data, bytes);
    }
    object->vtable = DAT_142c4a7c0;
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141e1a370

// @f4 0x141e1a3d0
namespace f4m_141e1a3d0 {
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
void FUN_141e1a3d0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e1a3d0

// @f4 0x141e1a430
namespace f4m_141e1a430 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;   // memory router TLS slot

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

class hkMemoryAllocator_141e1a430
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};

struct hkMemoryRouter_141e1a430
{
    char pad00[0x58];
    hkMemoryAllocator_141e1a430* heap;   // 0x58
};

class hkReferencedObject : public hkBaseObject
{
public:
    static void operator delete(void* memory, size_t bytes)
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(memory);
        int size = object->memSizeAndFlags == 0xffff ? (int)bytes : object->memSizeAndFlags;
        static_cast<hkMemoryRouter_141e1a430*>(TlsGetValue(DAT_145b02960))->heap->BlockFree(memory, size);
    }

    uint16_t referenceCount;    // 0x08
    uint16_t memSizeAndFlags;   // 0x0A
};

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class __declspec(novtable) hkaNpRagdollPenetrationDetector : public hkReferencedObject
{
public:
    virtual ~hkaNpRagdollPenetrationDetector() throw() {}
    void* FUN_141e1a430(uint32_t flags);

    char m_setup[0x10];             // 0x10
    int m_numBones;                 // 0x20
    hkArray<int> m_boneStates;      // 0x28
    bool m_ragdollIsOut;            // 0x38
};

// src: PC_PDB_2019 0x141e1a430
void* hkaNpRagdollPenetrationDetector::FUN_141e1a430(uint32_t flags)
{
    this->hkaNpRagdollPenetrationDetector::~hkaNpRagdollPenetrationDetector();
    if (flags & 1)
        operator delete(this, sizeof(hkaNpRagdollPenetrationDetector));
    return this;
}
}   // namespace f4m_141e1a430

// @f4 0x141e1a4d0
namespace f4m_141e1a4d0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141e1a4d0)

struct hkMemoryAllocator_141e1a4d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141e1a4d0 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141e1a4d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141e1a4d0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141e1a4d0<Elem_141e1a4d0>;
}   // namespace f4m_141e1a4d0

// @f4 0x141e1a530
namespace f4m_141e1a530 {
struct Object_141e1a530
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

struct EntryArray_141e1a530
{
    Object_141e1a530* data;
    int32_t size;
    uint32_t capacityBits;
};

void FUN_1414d7200(void* lock, void* owner, int size);

void FUN_141e1a530(EntryArray_141e1a530* array, void* lock, const Object_141e1a530* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, array, 0x30);

    Object_141e1a530* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
        slot->unk20 = entry->unk20;
    }

    array->size++;
}
}   // namespace f4m_141e1a530

// @f4 0x141e1a5a0
namespace f4m_141e1a5a0 {
struct HashSlot_141e1a5a0
{
    uint32_t value;
};

struct HashTable_141e1a5a0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141e1a5a0* slot, void* key, HashTable_141e1a5a0* table, int capacity, int mode);

HashSlot_141e1a5a0* FUN_141e1a5a0(HashTable_141e1a5a0* table, HashSlot_141e1a5a0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141e1a5a0

// @f4 0x141e1a5f0
namespace f4m_141e1a5f0 {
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
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copy-constructs n elements from tcopy (the non-POD path).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x141e1a5f0
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaNpRagdollPenetrationDetector
{
public:
    enum BonePenetrationStatus
    {
        HK_NOP = 0
    };
};

template void hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::_setSize(hkMemoryAllocator& alloc, int n, hkaNpRagdollPenetrationDetector::BonePenetrationStatus const& fill);
}   // namespace f4m_141e1a5f0

// @f4 0x141e1a690
namespace f4m_141e1a690 {
// src: PC_PDB_2019 0x140060630 (twin 0x141e1a690)

struct hkMemoryAllocator_141e1a690 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141e1a690 {
    uint32_t f;
};

template <typename T>
struct hkArray_141e1a690 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e1a690*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e1a690<Elem_141e1a690>;
}   // namespace f4m_141e1a690

// @f4 0x141e1a710
namespace f4m_141e1a710 {
class hkMemoryAllocator;
extern char DAT_14382a4d0[];   // hkContainerHeapAllocator::s_alloc
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0); }
};
class hkVector4f {
public:
    __m128 m_quad;
};
class hkaNpRagdollPenetrationDetector {
public:
    struct BonePenetration {
        int16_t m_boneBeginIndex;
        int16_t m_boneEndIndex;
        hkVector4f m_penetrationPoint;    // 10
        hkVector4f m_penetrationNormal;   // 20
    };
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
};

typedef hkaNpRagdollPenetrationDetector::BonePenetration BonePenetration;

// src: PC_PDB_2019 0x141e1a710
template <>
void hkArray<BonePenetration, hkContainerHeapAllocator>::pushBack(const BonePenetration& e) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(BonePenetration));
    new (m_data + m_size) BonePenetration(e);
    m_size++;
}
}   // namespace f4m_141e1a710

// @f4 0x141e1a780
namespace f4m_141e1a780 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

struct hkResult
{
    int m_value;
};

extern hkResult FUN_1414d7140(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

class hkaNpRagdollPenetrationDetector
{
public:
    enum BonePenetrationStatus
    {
        BONE_PENETRATION_STATUS_NONE
    };
};

template <class T, class A>
class hkArray
{
public:
    void setSize(int size, const T& fill);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141e1a780
template <>
void hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus, hkContainerHeapAllocator>::setSize(int size, const hkaNpRagdollPenetrationDetector::BonePenetrationStatus& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        hkResult result;
        FUN_1414d7140(&result, DAT_14382a4d0, this, size < doubled ? doubled : size, 4);
    }
    int count = size - m_size;
    __int64 remaining = count;
    hkaNpRagdollPenetrationDetector::BonePenetrationStatus* dst = m_data + m_size;
    if (count > 0)
    {
        do
        {
            if (dst)
                *dst = fill;
            ++dst;
            --remaining;
        } while (remaining);
    }
    m_size = size;
}
}   // namespace f4m_141e1a780

// @f4 0x141e1a810
namespace f4m_141e1a810 {
// src: PC_PDB_2019 0x141e1a810
// hkbBehaviorJobQueueUtils::registerWithJobQueue: fills the behaviour job's process
// function table and registers the behaviour job handlers with the job queue.

enum hkJobType
{
    HK_JOB_TYPE_BEHAVIOR = 7
};

class hkJobQueue
{
public:
    enum JobPopFuncResult
    {
        JOB_POP_RESULT_DONE = 0
    };

    enum JobStatus
    {
        JOB_STATUS_DONE = 0
    };

    struct DynamicData
    {
    };

    struct JobQueueEntry
    {
    };

    struct hkJobHandlerFuncs
    {
        void** m_processFuncs;      // 0x00
        int m_numProcessFuncs;      // 0x08
        void* m_popJobFunc;         // 0x10
        void* m_finishJobFunc;      // 0x18
    };

    void registerJobHandler(hkJobType eType, hkJobHandlerFuncs funcs);
};

struct hkbBehaviorJobQueueUtils
{
    static hkJobQueue::JobPopFuncResult popBehaviorJob(hkJobQueue& arQueue, hkJobQueue::DynamicData* apData,
                                                       hkJobQueue::JobQueueEntry& arEntry,
                                                       hkJobQueue::JobQueueEntry& arOther);
    static void registerWithJobQueue(hkJobQueue* jobQueue);
};

struct hkbCpuBehaviorJob
{
    static hkJobQueue::JobStatus processGenerateBehaviorGraphJob(hkJobQueue& arQueue,
                                                                 hkJobQueue::JobQueueEntry& arEntry);
    static hkJobQueue::JobStatus processUpdateCharacterJob(hkJobQueue& arQueue,
                                                           hkJobQueue::JobQueueEntry& arEntry);
};

extern void* DAT_1465772f0[3];      // the behaviour process function table
extern char DAT_141e1a940[];        // the behaviour job's finish function
extern char DAT_141fae520[];        // the second behaviour process function

void hkbBehaviorJobQueueUtils::registerWithJobQueue(hkJobQueue* jobQueue)
{
    hkJobQueue::hkJobHandlerFuncs jobHandlerFuncs;
    jobHandlerFuncs.m_numProcessFuncs = 3;
    jobHandlerFuncs.m_popJobFunc = (void*)&hkbBehaviorJobQueueUtils::popBehaviorJob;
    jobHandlerFuncs.m_finishJobFunc = DAT_141e1a940;
    jobHandlerFuncs.m_processFuncs = DAT_1465772f0;

    DAT_1465772f0[0] = (void*)&hkbCpuBehaviorJob::processGenerateBehaviorGraphJob;
    DAT_1465772f0[1] = DAT_141fae520;
    DAT_1465772f0[2] = (void*)&hkbCpuBehaviorJob::processUpdateCharacterJob;

    jobQueue->registerJobHandler(HK_JOB_TYPE_BEHAVIOR, jobHandlerFuncs);
}
}   // namespace f4m_141e1a810

// @f4 0x141e1a8a0
namespace f4m_141e1a8a0 {
struct hkJobQueue
{
    struct DynamicData;
    struct JobQueueEntry;
    enum JobPopFuncResult
    {
        JOB_QUEUE_RESULT_OK = 0
    };
};

struct hkJobQueue::JobQueueEntry
{
    char data[0x100];
};

struct hkJobQueue::DynamicData;

struct hkbBehaviorJobQueueUtils
{
    static hkJobQueue::JobPopFuncResult popBehaviorJob(hkJobQueue& queue, hkJobQueue::DynamicData* data, hkJobQueue::JobQueueEntry& jobIn, hkJobQueue::JobQueueEntry& jobOut);
};

// src: PC_PDB_2019 0x141e1a8a0
hkJobQueue::JobPopFuncResult hkbBehaviorJobQueueUtils::popBehaviorJob(hkJobQueue& queue, hkJobQueue::DynamicData* data, hkJobQueue::JobQueueEntry& jobIn, hkJobQueue::JobQueueEntry& jobOut)
{
    memcpy(&jobOut, &jobIn, sizeof(hkJobQueue::JobQueueEntry));
    return hkJobQueue::JOB_QUEUE_RESULT_OK;
}
}   // namespace f4m_141e1a8a0

// @f4 0x141e1a940
namespace f4m_141e1a940 {
// Same code as 0x142302720 (matched). Original name unknown.
int FUN_141e1a940(void* self) { return 1; }
}   // namespace f4m_141e1a940

// @f4 0x141e1a950
namespace f4m_141e1a950 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


bool FUN_141e1a950(Object* apArg1)
{
    return (apArg1->m28 != 0);
}
}   // namespace f4m_141e1a950

// @f4 0x141e1a960
namespace f4m_141e1a960 {
// src: PC_PDB_2019 0x141e1a960
class hknpFixedClosestHitCollector {
public:
    virtual int getNumHits() const;
};

int hknpFixedClosestHitCollector::getNumHits() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x28);
}
}   // namespace f4m_141e1a960

// @f4 0x141e1a970
namespace f4m_141e1a970 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FUN_141e1a970();
};

// FUN_141e1a970: returns the pointer stored at offset 0x20 of the object.
void * Object20::FUN_141e1a970()
{
    return this->unk20;
}
}   // namespace f4m_141e1a970

// @f4 0x141e1a980
namespace f4m_141e1a980 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern __m128 DAT_143828670;

struct hknpFixedClosestHitCollector
{
    uint64_t unknown000;
    uint32_t unknown008;
    uint32_t unknown00c;
    __m128 unknown010;
    uint64_t unknown020;
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
    uint32_t unknown034;
};

void FUN_141e1a980(hknpFixedClosestHitCollector* object)
{
    object->unknown028 = 0;
    __m128 value = DAT_143828670;
    object->unknown008 = 0;
    object->unknown030 = 0x7fffffff;
    object->unknown010 = value;
}
}   // namespace f4m_141e1a980

// @f4 0x141e1ac00
namespace f4m_141e1ac00 {
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e40;
extern __m128 DAT_142db9e50;
extern __m128 DAT_142db9e60;
extern __m128 DAT_142db9e70;
extern __m128i DAT_142db9ec0;
extern __declspec(align(16)) float DAT_142db9dd0[4];
extern __m128 DAT_142db9de0;
extern __m128 DAT_142db9df0;
extern __declspec(align(16)) float DAT_142db9eb0[4];
extern __m128 DAT_142db9e80;
extern __declspec(align(16)) float DAT_142db9da0[4];
extern __m128 DAT_142db9db0;
extern __m128 DAT_142db9dc0;

// Four-lane polynomial approximation with range reduction and quadrant select.
__m128 FUN_141e1ac00(__m128 value)
{
    __m128 magnitude = _mm_andnot_ps(DAT_142db9e00, value);
    __m128i two = _mm_add_epi32(DAT_142db9ec0, DAT_142db9ec0);
    __m128i count = _mm_cvttps_epi32(_mm_mul_ps(DAT_142db9e40, magnitude));
    count = _mm_add_epi32(count, DAT_142db9ec0);
    count = _mm_andnot_si128(DAT_142db9ec0, count);
    __m128 countF = _mm_cvtepi32_ps(count);
    __m128i shifted = _mm_sub_epi32(count, two);
    __m128i quadrant = _mm_and_si128(shifted, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(shifted, four), 29);
    __m128 stepB = _mm_mul_ps(DAT_142db9e60, countF);
    __m128 stepC = _mm_mul_ps(DAT_142db9e70, countF);
    __m128 stepA = _mm_mul_ps(DAT_142db9e50, countF);
    __m128 reduced = _mm_add_ps(stepA, magnitude);
    reduced = _mm_add_ps(reduced, stepB);
    reduced = _mm_add_ps(reduced, stepC);
    __m128 select = _mm_castsi128_ps(_mm_cmpeq_epi32(quadrant, _mm_setzero_si128()));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 damping = _mm_mul_ps(_mm_load_ps(DAT_142db9eb0), square);
    __m128 evenPart = _mm_mul_ps(_mm_load_ps(DAT_142db9dd0), square);
    evenPart = _mm_add_ps(evenPart, DAT_142db9de0);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_add_ps(evenPart, DAT_142db9df0);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_sub_ps(evenPart, damping);
    evenPart = _mm_add_ps(evenPart, DAT_142db9e80);
    __m128 oddPart = _mm_mul_ps(_mm_load_ps(DAT_142db9da0), square);
    oddPart = _mm_add_ps(oddPart, DAT_142db9db0);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_add_ps(oddPart, DAT_142db9dc0);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_mul_ps(oddPart, reduced);
    oddPart = _mm_add_ps(oddPart, reduced);
    __m128 result = _mm_or_ps(_mm_and_ps(oddPart, select), _mm_andnot_ps(select, evenPart));
    result = _mm_min_ps(result, DAT_142db9e80);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_141e1ac00

// @f4 0x141e1ad30
namespace f4m_141e1ad30 {
struct VectorConstant_141e1ad30
{
    union
    {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};

extern const VectorConstant_141e1ad30 DAT_142db9e00;  // sign mask (-0.0f)
extern const VectorConstant_141e1ad30 DAT_142db9e40;  // 4 / pi
extern const VectorConstant_141e1ad30 DAT_142db9e50;  // -pi/4 extended-precision part 1
extern const VectorConstant_141e1ad30 DAT_142db9e60;  // -pi/4 extended-precision part 2
extern const VectorConstant_141e1ad30 DAT_142db9e70;  // -pi/4 extended-precision part 3
extern const VectorConstant_141e1ad30 DAT_142db9e80;  // 1.0f
extern const VectorConstant_141e1ad30 DAT_142db9eb0;  // 0.5f
extern const VectorConstant_141e1ad30 DAT_142db9dd0;  // cosine coefficient 0
extern const VectorConstant_141e1ad30 DAT_142db9de0;  // cosine coefficient 1
extern const VectorConstant_141e1ad30 DAT_142db9df0;  // cosine coefficient 2
extern const VectorConstant_141e1ad30 DAT_142db9da0;  // sine coefficient 0
extern const VectorConstant_141e1ad30 DAT_142db9db0;  // sine coefficient 1
extern const VectorConstant_141e1ad30 DAT_142db9dc0;  // sine coefficient 2
extern const __m128i DAT_142db9ec0; // integer 1

// Cosine of a scalar (Cephes-style polynomial), returned in the low lane.
__m128 FUN_141e1ad30(float angle)
{
    __m128 x = _mm_andnot_ps(DAT_142db9e00, _mm_load_ss(&angle));
    __m128 y = _mm_mul_ps(DAT_142db9e40, x);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i j = _mm_add_epi32(_mm_cvttps_epi32(y), one);
    j = _mm_andnot_si128(one, j);
    y = _mm_cvtepi32_ps(j);
    j = _mm_sub_epi32(j, two);

    __m128i polyMask = _mm_and_si128(j, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(j, four), 29);
    polyMask = _mm_cmpeq_epi32(polyMask, _mm_setzero_si128());

    x = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(DAT_142db9e50, y), x), _mm_mul_ps(DAT_142db9e60, y)),
                   _mm_mul_ps(DAT_142db9e70, y));

    __m128 z = _mm_mul_ps(x, x);
    __m128 halfZ = _mm_mul_ps(z, DAT_142db9eb0);
    __m128 cosPoly = _mm_mul_ps(z, DAT_142db9dd0);
    cosPoly = _mm_add_ps(cosPoly, DAT_142db9de0);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_add_ps(cosPoly, DAT_142db9df0);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_sub_ps(cosPoly, halfZ);
    cosPoly = _mm_add_ps(cosPoly, DAT_142db9e80);

    __m128 sinPoly = _mm_mul_ps(z, DAT_142db9da0);
    sinPoly = _mm_add_ps(sinPoly, DAT_142db9db0);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_add_ps(sinPoly, DAT_142db9dc0);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_mul_ps(sinPoly, x);
    sinPoly = _mm_add_ps(sinPoly, x);

    __m128 mask = _mm_castsi128_ps(polyMask);
    __m128 result = _mm_or_ps(_mm_and_ps(sinPoly, mask), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, DAT_142db9e80);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_141e1ad30
