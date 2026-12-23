// src/f4staging/f4blk_1416e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x1416e7140
namespace f4m_1416e7140 {
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpMotionPropertiesId : hkHandle<hkUint16, 65535, hknpMotionPropertiesIdBaseDiscriminant> {
    explicit hknpMotionPropertiesId(int index) { m_value = static_cast<hkUint16>(index); }
};

template <class Arg>
class hkSignal1 {
    struct Slot {
        virtual ~Slot();
        virtual void* getObject() const = 0;
        virtual void call(Arg arg) = 0;
        hkUlong m_next;

        bool isDisconnected() const
        {
            return (reinterpret_cast<const hkUint8&>(m_next) & 3) != 0;
        }
    };

    hkUlong m_slots;

public:
    __forceinline void _fire(Arg arg)
    {
        const unsigned mask = 3;
        m_slots &= ~hkUlong(2);
        m_slots |= 1;
        hkUlong* link = &m_slots;
        for (Slot* slot = reinterpret_cast<Slot*>(m_slots & ~hkUlong(mask)); slot;) {
            Slot* next = reinterpret_cast<Slot*>(slot->m_next & ~hkUlong(mask));
            if (slot->isDisconnected()) {
                delete slot;
                *link = (static_cast<unsigned>(*link) & mask) | reinterpret_cast<hkUlong>(next);
            } else {
                slot->call(arg);
                if (slot->isDisconnected()) {
                    delete slot;
                    *link = (static_cast<unsigned>(*link) & mask) | reinterpret_cast<hkUlong>(next);
                } else {
                    link = &slot->m_next;
                }
            }
            slot = next;
        }
        m_slots &= ~hkUlong(mask);
    }
};

class __declspec(align(16)) hknpMotionProperties {
public:
    __forceinline bool operator==(const hknpMotionProperties& other) const
    {
        hkLong word = 0;
        const hkUint32* entryWords = reinterpret_cast<const hkUint32*>(this);
        const hkUint32* candidateWords = reinterpret_cast<const hkUint32*>(&other);
        do {
            const hkUint32 candidateWord = *candidateWords;
            if ((candidateWord - *entryWords) != 0) {
                return false;
            }
            ++word;
            ++entryWords;
            ++candidateWords;
        } while (word < static_cast<hkLong>(sizeof(*this) / sizeof(*entryWords)));
        return true;
    }

    struct FreeListArrayOperations {
        static int getNext(const hknpMotionProperties& properties) { return properties.m_flags; }
    };

    hkUint32 m_flags;
    unsigned char m_parameters[0x3c];
};

template <class T, class Id, int GrowSize, class Operations>
class hkFreeListArray {
public:
    __forceinline int indexOf(const T& entry) const
    {
        const hkLong count = m_elements.getSize();
        int index = 0;
        hkLong position = 0;
        if (position < count) {
            const T* candidate = m_elements.begin();
            do {
                if (entry == *candidate) {
                    return index;
                }
                ++position;
                ++index;
                ++candidate;
            } while (position < count);
        }
        return -1;
    }
    void grow(int count);

    __forceinline Id allocate(const T& entry)
    {
        if (m_firstFree < 0) {
            grow(GrowSize);
        }
        const int firstFree = m_firstFree;
        T* slot = &m_elements[static_cast<typename Id::Type>(firstFree)];
        m_firstFree = Operations::getNext(*slot);
        new (slot) T(entry);
        return Id(firstFree);
    }

private:
    hkArray<T> m_elements;
    int m_firstFree;
};

class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
    hknpMotionPropertiesId addEntry(const hknpMotionProperties& entry);

private:
    hkSignal1<hknpMotionPropertiesId> m_entryAddedSignal;
    hkSignal1<hknpMotionPropertiesId> m_entryModifiedSignal;
    hkSignal1<hknpMotionPropertiesId> m_entryRemovedSignal;
    hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations> m_entries;
};

// src: PC_PDB_2019 0x1416e7140
hknpMotionPropertiesId hknpMotionPropertiesLibrary::addEntry(const hknpMotionProperties& entry)
{
    if (entry.m_flags == 0) {
        const int existing = m_entries.indexOf(entry);
        if (existing != -1) {
            return hknpMotionPropertiesId(existing);
        }
    }
    const hknpMotionPropertiesId id = m_entries.allocate(entry);
    m_entryAddedSignal._fire(id);
    return id;
}
}   // namespace f4m_1416e7140

// @f4 0x1416e72c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416e72c0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?updateEntry@hknpMotionPropertiesLibrary@@QEAAXUhknpMotionPropertiesId@@AEBVhknpMotionProperties@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Motion/hknpMotionPropertiesLibrary.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
struct hkSignal;
struct hkSlot;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpMotionProperties
{
public:
	struct FreeListArrayOperations;
	enum FlagsEnum {};
	struct FreeListArrayOperations
	{
	};
	unsigned int m_isExclusive;
	hkFlags<hknpMotionProperties::FlagsEnum,unsigned int> m_flags;
	float m_gravityFactor;
	float m_timeFactor;
	float m_maxLinearSpeed;
	float m_maxAngularSpeed;
	float m_linearDamping;
	float m_angularDamping;
	float m_solverStabilizationSpeedReduction;
	float m_solverStabilizationSpeedThreshold;
	float m_maxDistSqrd;
	float m_maxRotSqrd;
	float m_invBlockSize;
	short m_pathingUpperThreshold;
	short m_pathingLowerThreshold;
	bool m_numDeactivationFrequencyPasses;
	unsigned char m_deactivationVelocityScaleSquare;
	unsigned char m_minimumPathingVelocityScaleSquare;
	unsigned char m_spikingVelocityScaleThresholdSquared;
	unsigned char m_minimumSpikingVelocityScaleSquared;
};
template<> struct hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations>
{
	hkArray<hkFreeListArrayElement<hknpMotionProperties>,hkContainerHeapAllocator> m_elements;
	int m_firstFree;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
struct hkSignal
{
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal1<hknpMotionPropertiesId> : public hkSignal
{
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
class hknpMotionPropertiesLibrary : public hkReferencedObject
{
public:
	struct MotionPropertiesAddedSignal;
	struct MotionPropertiesModifiedSignal;
	struct MotionPropertiesRemovedSignal;
	struct MotionPropertiesAddedSignal : public hkSignal1<hknpMotionPropertiesId>
	{
	};
	struct MotionPropertiesModifiedSignal : public hkSignal1<hknpMotionPropertiesId>
	{
	};
	struct MotionPropertiesRemovedSignal : public hkSignal1<hknpMotionPropertiesId>
	{
	};
	void updateEntry(hknpMotionPropertiesId id, hknpMotionProperties const & motionProperties);
	hknpMotionPropertiesLibrary::MotionPropertiesAddedSignal m_entryAddedSignal;
	hknpMotionPropertiesLibrary::MotionPropertiesModifiedSignal m_entryModifiedSignal;
	hknpMotionPropertiesLibrary::MotionPropertiesRemovedSignal m_entryRemovedSignal;
	hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations> m_entries;
};
struct hknpMotionPropertiesIdBaseDiscriminant
{
};
template<> struct hkFreeListArrayElement<hknpMotionProperties>
{
    hknpMotionProperties m_value;
};
typedef void (*hkSlotFn)(hkSlot*, unsigned int);
void hknpMotionPropertiesLibrary::updateEntry(hknpMotionPropertiesId id, hknpMotionProperties const & motionProperties)
{
    hknpMotionProperties const* dst = const_cast<hknpMotionProperties*>(&m_entries.m_elements[(int)id.value()].m_value);
    for (int i = 0; i < 16; i++)
    {
        if (((const int*)dst)[i] - ((const unsigned int*)&motionProperties)[i])
        {
            hkVector4f* d4 = (hkVector4f*)dst;
            const hkVector4f* s4;
            s4 = (const hkVector4f*)&motionProperties;
            d4[0] = s4[0];
            d4[1] = s4[1];
            d4[2] = s4[2];
            d4[0x3] = s4[3];
            hkSignal& sig = m_entryModifiedSignal;
            unsigned __int64* prev = &sig.m_slots.m_ptrAndInt;
            sig.m_slots.m_ptrAndInt &= ~2ULL;
            sig.m_slots.m_ptrAndInt |= 1;
            hkSlot* slot = (hkSlot*)(sig.m_slots.m_ptrAndInt & ~3ULL);
            while (slot)
            {
                hkSlot* next = (hkSlot*)(slot->m_next.m_ptrAndInt & ~3ULL);
                if ((*(unsigned char*)&slot->m_next.m_ptrAndInt & 3) != 0)
                {
                    delete slot;
                    *prev = ((unsigned int)*prev & 3) | (unsigned __int64)next;
                }
                else
                {
                    (*(hkSlotFn**)slot)[2](slot, id.value());
                    if ((*(unsigned char*)&slot->m_next.m_ptrAndInt & 3) != 0)
                    {
                        delete slot;
                        *prev = ((unsigned int)*prev & 3) | (unsigned __int64)next;
                    }
                    else
                    {
                        prev = &slot->m_next.m_ptrAndInt;
                    }
                }
                slot = next;
            }
            sig.m_slots.m_ptrAndInt &= ~3ULL;
            return;
        }
    }
}
}   // namespace f4m_1416e72c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416e77a0
namespace f4m_1416e77a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint32_t Elem;

Elem* FUN_1416e77a0(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_1416e77a0

// @f4 0x1416e77f0
namespace f4m_1416e77f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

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
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<uint32_t>(uint32_t* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(uint32_t)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_1416e77f0

// @f4 0x1416e7ac0
namespace f4m_1416e7ac0 {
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
hkLocalArray<uint32_t>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<uint32_t>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1416e7ac0

// @f4 0x1416e7b90
namespace f4m_1416e7b90 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1416e7b90(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1416e7b90

// @f4 0x1416e7c10
namespace f4m_1416e7c10 {
struct hkLifoAllocator_1416e7c10
{
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28
};

class hkContainerAllocator
{
public:
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* block, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void* bufRealloc(void* block, int oldBytes, int& newBytes);
    virtual void bufFree(void* block, int bytes);
};

struct Element_1416e7c10
{
    char bytes[4];
};

struct hkLocalArray_1416e7c10
{
    Element_1416e7c10* data;            // 0x00
    int size;                           // 0x08
    int capacityAndFlags;               // 0x0c
    Element_1416e7c10* localMemory;     // 0x10
    int localCapacity;                  // 0x18

    void FUN_1416e7c10();
};

extern uint32_t DAT_145b02960;
extern hkContainerAllocator DAT_14382a4d0;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

void FUN_141507190(hkLifoAllocator_1416e7c10* allocator, void* block, int size);

void hkLocalArray_1416e7c10::FUN_1416e7c10()
{
    Element_1416e7c10* local = localMemory;
    if (local == data)
        size = 0;
    int bytes = (localCapacity * (int)sizeof(Element_1416e7c10) + 127) & 0xffffff80;
    hkLifoAllocator_1416e7c10* allocator = (hkLifoAllocator_1416e7c10*)TlsGetValue(DAT_145b02960);
    int aligned = (bytes + 15) & 0xfffffff0;
    if (bytes > allocator->slabSize || (char*)local + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)local)
        FUN_141507190(allocator, local, aligned);
    else
        allocator->current = (char*)local;
    int flags = capacityAndFlags;
    size = 0;
    if (flags >= 0) {
        hkContainerAllocator& container = DAT_14382a4d0;
        container.bufFree(data, (flags & 0x3fffffff) * (int)sizeof(Element_1416e7c10));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1416e7c10

// @f4 0x1416e7cd0
namespace f4m_1416e7cd0 {
// The memory manager singleton used to free the block.  src: reasoned name
struct MemoryManager {
    void** vtable;   // +0x00
};

// The dynamically allocated block.  src: reasoned name
struct BlockArray {
    void* data;        // +0x00
    uint32_t size;     // +0x08
    uint32_t capacity; // +0x0c
};

extern "C" MemoryManager DAT_14382a4d0;

// Frees the block's storage and resets the array.  src: reasoned name
void FUN_1416e7cd0(BlockArray* self)
{
    uint32_t& count = self->size;
    count = 0;

    uint32_t bytes = self->capacity & 0x3fffffff;
    if ((int32_t)self->capacity >= 0) {
        MemoryManager* manager = &DAT_14382a4d0;
        ((void (*)(MemoryManager*, void*, uint32_t))manager->vtable[4])(
            manager, self->data, bytes * 64);
    }

    self->data = NULL;
    self->capacity = 0x80000000;
}
}   // namespace f4m_1416e7cd0

// @f4 0x1416e7d30
namespace f4m_1416e7d30 {
// The process-wide thread store holds the small-block cache used when releasing
// short-lived array blocks.  src: modding community (hkThreadMemory layout)
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
}

extern uint32_t DAT_145b02960;

struct ThreadStore {
    char reserved0[0x10];
    int32_t maxBlockBytes;      // +0x10
    char reserved14[4];
    void* stackTop;             // +0x18
    char reserved20[8];
    void* stackBase;            // +0x28
};

// Releases a block back into the thread-local small-block cache.
void FUN_141507190(ThreadStore* store, void* block, int32_t bytes);

// The heap allocator exposes a function table; slot 5 frees a buffer.
struct AllocatorVTable {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void (*FreeBuffer)(void* allocator, void* buffer, uint32_t byteCount);
};

struct Allocator {
    AllocatorVTable* vtable;
};

extern Allocator DAT_14382a4d0;

// A small array whose block may be recycled through the thread store.
struct CachedArray {
    void* data;          // +0x00
    uint32_t count;      // +0x08
    uint32_t capacity;   // +0x0c
    void* block;         // +0x10
    int32_t blockUnits;  // +0x18
};

// Clears the array and releases both of its blocks.  src: reasoned name (layout, allocator and TLS cache use)
void releaseCachedArray(CachedArray* self)
{
    void* block = self->block;
    if (block == self->data)
        self->count = 0;

    int32_t bytes = (self->blockUnits * 4 + 0x7f) & ~0x7f;
    ThreadStore* store = static_cast<ThreadStore*>(TlsGetValue(DAT_145b02960));
    int32_t aligned = (bytes + 0xf) & ~0xf;

    if (bytes <= store->maxBlockBytes &&
        static_cast<char*>(block) + aligned == store->stackTop &&
        store->stackBase != block) {
        store->stackTop = block;
    } else {
        FUN_141507190(store, block, aligned);
    }

    uint32_t cap = self->capacity;
    self->count = 0;
    if (static_cast<int32_t>(cap) >= 0) {
        DAT_14382a4d0.vtable->FreeBuffer(&DAT_14382a4d0, self->data, (cap & 0x3fffffffu) * 4u);
    }
    self->data = nullptr;
    self->capacity = 0x80000000u;
}
}   // namespace f4m_1416e7d30

// @f4 0x1416e7e30
namespace f4m_1416e7e30 {
class Allocator_1416e7e30 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416e7e30 DAT_14382a4d0;
extern const void* const DAT_142c4a7c0[];

struct SubObject_1416e7e30 {
    uint64_t unk00;              
};

extern "C" void FUN_1416a5580(SubObject_1416e7e30* subObject);

struct ComplexBuffer_1416e7e30 {
    const void* const* vtable;   
    uint64_t unk08;              
    SubObject_1416e7e30 sub10;   
    SubObject_1416e7e30 sub18;   
    SubObject_1416e7e30 sub20;   
    void* data;                  
    uint32_t unk30;              
    int32_t count;               
};

void FUN_1416e7e30(ComplexBuffer_1416e7e30* buffer)
{
    uint32_t* unk30Slot = &buffer->unk30;
    *unk30Slot = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 64;
        Allocator_1416e7e30* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    FUN_1416a5580(&buffer->sub20);
    FUN_1416a5580(&buffer->sub18);
    FUN_1416a5580(&buffer->sub10);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_1416e7e30

// @f4 0x1416e7eb0
namespace f4m_1416e7eb0 {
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
void FUN_1416e7eb0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1416e7eb0

// @f4 0x1416e7f70
namespace f4m_1416e7f70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1416e7e30(void* self);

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

hkObj* target_1416e7f70(hkObj* self, uint32_t flags) {
    FUN_1416e7e30(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1416e7f70

// @f4 0x1416e7fe0
namespace f4m_1416e7fe0 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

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
    void FUN_1416e7fe0(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_1416e7fe0(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1416e7fe0
