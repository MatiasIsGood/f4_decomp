// src/f4staging/f4blk_141870000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x141877010
namespace f4m_141877010 {
struct Allocator_141877010 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* FUN_141877010(Allocator_141877010* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141877010

// @f4 0x141877050
namespace f4m_141877050 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkaSkeletonMapperData {
    struct SimpleMapping {
        uint8_t unknown000[1];
    };
};

struct hkMemoryAllocator {
    virtual void* unknown000(unsigned int);
    virtual void* unknown008(int);
    virtual void unknown010(void*, int);
    virtual void* unknown018(int&);
    virtual void unknown020(void*, int);
    virtual void* unknown028(void*, int, int&);
    virtual void unknown030(void**, int, int);
    virtual void unknown038(void**, int, int);
    virtual void unknown040(void*);
    virtual int unknown048(const void*, int);
    virtual void unknown050();
    virtual void* unknown058();
};

hkaSkeletonMapperData::SimpleMapping* FUN_141877050(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut * 64;
    void* memory = object->unknown018(n);
    reqNumInOut = n / 64;
    return (hkaSkeletonMapperData::SimpleMapping*)memory;
}
}   // namespace f4m_141877050

// @f4 0x141877150
namespace f4m_141877150 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_141877150 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

void* FUN_141877150(int count)
{
    hkLifoAllocator_141877150* stack = (hkLifoAllocator_141877150*)TlsGetValue(DAT_145b02960);
    return stack->fastBlockAlloc(count * 16);
}
}   // namespace f4m_141877150

// @f4 0x1418771a0
namespace f4m_1418771a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void FUN_141507190(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            FUN_141507190(this, p, numBytes);
        }
    }
};

struct Element_1418771a0 {
    char bytes[0x10];
};

// src: PC_PDB_2019 0x1418771a0 (hkDeallocateStack<hkaSkeleton::Partition>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void FUN_1418771a0(Element_1418771a0* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element_1418771a0) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(DAT_145b02960))->fastBlockFree(ptr, numBytes);
}
}   // namespace f4m_1418771a0

// @f4 0x141877210
namespace f4m_141877210 {
extern unsigned DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    template <class T> friend struct hkLocalArray;
};

struct hkaSkeleton { struct Partition { char data[16]; }; };

template <class T>
struct hkLocalArray
{
    hkLocalArray(int capacity);

    T* m_data;           // 0x00
    int m_size;                             // 0x08
    int m_capacityAndFlags;                 // 0x0c
    T* m_localMemory;    // 0x10
    int m_initialCapacity;                  // 0x18
};

// src: PC_PDB_2019 0x141877210
template <>
hkLocalArray<hkaSkeleton::Partition>::hkLocalArray(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;
    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
        int bytes = (capacity * (int)sizeof(hkaSkeleton::Partition) + 127) & ~127;
        char* p = allocator->cur;
        char* next = p + bytes;
        if (bytes > allocator->slabSize || next > allocator->end)
            memory = allocator->allocateFromNewSlab(bytes);
        else
        {
            allocator->cur = next;
            memory = p;
        }
    }
    m_data = (hkaSkeleton::Partition*)memory;
    m_localMemory = (hkaSkeleton::Partition*)memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace f4m_141877210

// @f4 0x141877290
namespace f4m_141877290 {
struct hkStringPtr
{
    void* m_stringAndFlags;
    ~hkStringPtr();
};

struct Partition
{
    hkStringPtr m_name;
    void* m_unused;
};

struct LocalArray
{
    Partition* m_data;             // +0x00
    int m_size;                    // +0x08
    int m_capacity;                // +0x0c
    Partition* m_localMemory;      // +0x10
    int m_initialCapacity;         // +0x18
    char m_pad1c[4];
};

class hkLifoAllocator
{
public:
    void* m_vtable;
    char m_pad08[8];
    int m_blockSize;          // +0x10
    char m_pad14[4];
    void* m_top;              // +0x18
    char m_pad20[8];
    void* m_block;            // +0x28

protected:
    void slowBlockFree(void* p, int size);
    friend void FUN_141877290(LocalArray* self, int dummy);
};

extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;
extern void* DAT_14382a4d0;

// src: PC_PDB_2019 0x141877290
void FUN_141877290(LocalArray* self, int dummy)
{
    Partition* data = self->m_data;

    if (self->m_localMemory == data)
    {
        for (int i = self->m_size - 1; i >= 0; --i)
            data[i].m_name.~hkStringPtr();
        self->m_size = 0;
    }

    void* local = self->m_localMemory;
    const int blockSize = ((self->m_initialCapacity * 16) + 127) & ~127;
    hkLifoAllocator* tls = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
    const int allocSize = (blockSize + 15) & ~15;

    if (blockSize <= tls->m_blockSize &&
        (char*)local + allocSize == tls->m_top &&
        tls->m_block != local)
    {
        tls->m_top = local;
    }
    else
    {
        tls->slowBlockFree(local, allocSize);
    }

    int n = self->m_size - 1;
    Partition* heap = self->m_data;
    if (n >= 0)
    {
        for (; n >= 0; --n)
            heap[n].m_name.~hkStringPtr();
    }

    int cap = self->m_capacity;
    self->m_size = 0;
    if (cap >= 0)
    {
        void** vtable = (void**)DAT_14382a4d0;
        void* block = self->m_data;
        int bytes = (cap & 0x3fffffff) * 16;
        ((void (__fastcall *)(void*, void*, int))vtable[4])((void*)&DAT_14382a4d0, block, bytes);
    }

    self->m_data = 0;
    self->m_capacity = 0x80000000;
}
}   // namespace f4m_141877290

// @f4 0x141877390
namespace f4m_141877390 {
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

void FUN_141877390(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141877390

// @f4 0x141877510
namespace f4m_141877510 {
struct hkMemoryAllocator_141877510 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char DAT_14382a4d0[];
}

struct hkArray_141877510 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141877510& operator=(const hkArray_141877510& a);
};

// src: PC_PDB_2019 0x141877510
hkArray_141877510& hkArray_141877510::operator=(const hkArray_141877510& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141877510*)DAT_14382a4d0)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141877510*)DAT_14382a4d0)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141877510

// @f4 0x1418775c0
namespace f4m_1418775c0 {
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator() = 0;
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern char DAT_14382a4d0[];

struct hkQsTransformf
{
    __m128 m_translation;
    __m128 m_rotation;
    __m128 m_scale;

    hkQsTransformf& operator=(const hkQsTransformf& other)
    {
        m_translation = other.m_translation;
        m_rotation = other.m_rotation;
        m_scale = other.m_scale;
        return *this;
    }
};

namespace hkaSkeletonMapperData
{
struct __declspec(align(16)) SimpleMapping
{
    int16_t m_boneA;
    int16_t m_boneB;
    hkQsTransformf m_aFromBTransform;
};
}

template <class T>
class hkArrayBase
{
protected:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1418775c0
template <>
hkArray<hkaSkeletonMapperData::SimpleMapping, hkContainerHeapAllocator>&
hkArray<hkaSkeletonMapperData::SimpleMapping, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < a.m_size)
    {
        hkMemoryAllocator& alloc = *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, capacity * static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping)));
        }

        int numBytes = a.m_size * static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping));
        m_data = static_cast<hkaSkeletonMapperData::SimpleMapping*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping));
    }

    int count = a.m_size;
    m_size = count;
    hkaSkeletonMapperData::SimpleMapping* dest = m_data;
    const hkaSkeletonMapperData::SimpleMapping* source = a.m_data;
    for (int i = 0; i < count; ++i)
    {
        dest[i].m_boneA = source[i].m_boneA;
        dest[i].m_boneB = source[i].m_boneB;
        dest[i].m_aFromBTransform = source[i].m_aFromBTransform;
    }
    return *this;
}
}   // namespace f4m_1418775c0

// @f4 0x1418776a0
namespace f4m_1418776a0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418776a0)

struct hkRefObj_1418776a0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_1418776a0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_1418776a0 {
    const hkRefObj_1418776a0* m_pntr;

    void FUN_1418776a0(const hkRefPtr_1418776a0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_1418776a0(hkRefPtr_1418776a0* a, const hkRefPtr_1418776a0& b) {
    a->FUN_1418776a0(b);
}
}   // namespace f4m_1418776a0

// @f4 0x1418777d0
namespace f4m_1418777d0 {
// Mapping data between two skeletons: the two skeletons, the partition map and ranges, the simple and chain
// mappings, the unmapped bones and the extracted motion transform. Assignment copies every member.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

class hkaSkeleton : public hkReferencedObject
{
};

class hkaSkeletonMapperData
{
public:
    enum MappingType
    {
        HK_RAGDOLL_MAPPING,
        HK_RETARGETING_MAPPING
    };

    struct PartitionMappingRange
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        int m_startMappingIndex;
        int m_numMappings;
    };

    struct SimpleMapping
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        hkInt16 m_boneA;
        hkInt16 m_boneB;
        hkQsTransformf m_aFromBTransform;
    };

    struct ChainMapping
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        hkInt16 m_startBoneA;
        hkInt16 m_endBoneA;
        hkInt16 m_startBoneB;
        hkInt16 m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };

    hkaSkeletonMapperData& operator=(const hkaSkeletonMapperData& other);

    hkRefPtr<const hkaSkeleton> m_skeletonA;
    hkRefPtr<const hkaSkeleton> m_skeletonB;
    hkArray<hkInt16, ContainerHeap> m_partitionMap;
    hkArray<PartitionMappingRange, ContainerHeap> m_simpleMappingPartitionRanges;
    hkArray<PartitionMappingRange, ContainerHeap> m_chainMappingPartitionRanges;
    hkArray<SimpleMapping, ContainerHeap> m_simpleMappings;
    hkArray<ChainMapping, ContainerHeap> m_chainMappings;
    hkArray<hkInt16, ContainerHeap> m_unmappedBones;
    hkQsTransformf m_extractedMotionMapping;
    hkBool m_keepUnmappedLocal;
    hkEnum<MappingType, hkInt32> m_mappingType;
};

// src: PC_PDB_2019 0x1418777d0
hkaSkeletonMapperData& hkaSkeletonMapperData::operator=(const hkaSkeletonMapperData& other)
{
    m_skeletonA = other.m_skeletonA;
    m_skeletonB = other.m_skeletonB;
    m_partitionMap = other.m_partitionMap;
    m_simpleMappingPartitionRanges = other.m_simpleMappingPartitionRanges;
    m_chainMappingPartitionRanges = other.m_chainMappingPartitionRanges;
    m_simpleMappings = other.m_simpleMappings;
    m_chainMappings = other.m_chainMappings;
    m_unmappedBones = other.m_unmappedBones;
    m_extractedMotionMapping = other.m_extractedMotionMapping;
    m_keepUnmappedLocal = other.m_keepUnmappedLocal;
    m_mappingType = other.m_mappingType;
    return *this;
}
}   // namespace f4m_1418777d0

// @f4 0x141877d70
namespace f4m_141877d70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1418733a0(void* self);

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

hkObj* target_141877d70(hkObj* self, uint32_t flags) {
    FUN_1418733a0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141877d70

// @f4 0x141877dd0
namespace f4m_141877dd0 {
struct Object_141877dd0
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
};

struct EntryArray_141877dd0
{
    Object_141877dd0* data;
    int32_t size;
    uint32_t capacityBits;
};

void FUN_1414d7200(void* lock, void* owner, int size);
void FUN_1414b0180(void*,void*);

void FUN_141877dd0(EntryArray_141877dd0* array, void* lock, const Object_141877dd0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, array, 0x10);

    Object_141877dd0* slot = &array->data[array->size];
    if (slot != 0)
    {
        FUN_1414b0180((void*)slot, (void*)entry);
        slot->unk08 = entry->unk08;
        slot->unk0a = entry->unk0a;
    }

    array->size++;
}
}   // namespace f4m_141877dd0

// @f4 0x141877e50
namespace f4m_141877e50 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x141877e50
template <>
void hkArrayBase<short>::_setSize(hkMemoryAllocator& alloc, int n, short const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(short)));
    }
    hkArrayUtil::destruct<short>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<short>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace f4m_141877e50
