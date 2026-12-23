// src/f4staging/f4blk_141a60000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <Windows.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x141a6f170
namespace f4m_141a6f170 {
struct hknpBodyId
{
	unsigned int m_value;
};

struct HkArrayBase
{
	unsigned int* m_data;
	int m_size;
	int m_capacity;
};

struct HkBitFieldStorage
{
	HkArrayBase m_words;
	unsigned int m_numBits;
};

struct HkBitField
{
	HkBitFieldStorage m_storage;
};

struct PropertyBuffer
{
	int m_bufferSize;
	int m_propertySize;
	HkBitField m_occupancy;
	void* m_properties;
};

PropertyBuffer* FUN_1416e6080(void* map, unsigned __int16 key, void* defaultValue);

// hknpBodyManager::getProperty<hknpCharacterProxyProperty>  // src: PDB 1.10.155
void* FUN_141a6f170(void* manager, hknpBodyId bodyId, unsigned __int16 key)
{
	PropertyBuffer* buffer = FUN_1416e6080((char*)manager + 0x48, key, nullptr);
	if (buffer != nullptr
		&& buffer->m_occupancy.m_storage.m_numBits > bodyId.m_value
		&& ((buffer->m_occupancy.m_storage.m_words.m_data[((long long)(int)bodyId.m_value) >> 5] >> (bodyId.m_value & 0x1F)) & 1u) != 0)
	{
		return (char*)buffer->m_properties + (unsigned __int64)bodyId.m_value * 8;
	}
	return nullptr;
}
}   // namespace f4m_141a6f170

// @f4 0x141a6f1f0
namespace f4m_141a6f1f0 {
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

struct Elem { uint32_t d[3]; };

Elem* FUN_141a6f1f0(int numElems) {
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
}   // namespace f4m_141a6f1f0

// @f4 0x141a6f240
namespace f4m_141a6f240 {
struct ScratchArena
{
    void* allocator;
    char* allocation;
    int32_t maximumRequest;
    char* cursor;
    char* end;
};

extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
char* FUN_141506f20(ScratchArena* arena, int32_t bytes);

char* FUN_141a6f240(int32_t count)
{
    ScratchArena* arena = static_cast<ScratchArena*>(TlsGetValue(DAT_145b02960));
    const int32_t bytes = (count * 64 + 127) & ~127;
    char* start = arena->cursor;
    char* next = start + bytes;
    if (bytes <= arena->maximumRequest && next <= arena->end)
    {
        arena->cursor = next;
        return start;
    }
    return FUN_141506f20(arena, bytes);
}
}   // namespace f4m_141a6f240

// @f4 0x141a6f290
namespace f4m_141a6f290 {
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

struct Elem { uint64_t d[2]; };

Elem* FUN_141a6f290(int numElems) {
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
}   // namespace f4m_141a6f290

// @f4 0x141a6f2e0
namespace f4m_141a6f2e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// The thread's scrap heap: a stack of blocks; the newest block can be handed back by moving the top down.
struct ScrapHeapa6f2e0
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest block served from the stack
	int    unk14;    // 14
	char*  m_top;    // 18: end of the newest block
	void*  unk20;    // 20
	void*  m_floor;  // 28
};

// The TLS slot that holds the thread's scrap heap.
extern unsigned long DAT_145b02960;

// The scrap heap's general free (block and its 16-byte aligned size).
void FUN_141507190(ScrapHeapa6f2e0* a_heap, void* a_block, int a_size);

// Frees a scrap block of a_count 12-byte elements: when it is the newest block on the thread's scrap stack, the top
// just moves back down to it; otherwise the heap's general free takes it.
void FUN_141a6f2e0(void* a_block, int a_count)
{
	int size = (a_count * 12 + 0x7f) & ~0x7f;
	ScrapHeapa6f2e0* heap = static_cast<ScrapHeapa6f2e0*>(TlsGetValue(DAT_145b02960));
	int aligned = (size + 0xf) & ~0xf;
	if (size <= heap->m_limit && static_cast<char*>(a_block) + aligned == heap->m_top && heap->m_floor != a_block) {
		heap->m_top = static_cast<char*>(a_block);
		return;
	}
	FUN_141507190(heap, a_block, aligned);
}
}   // namespace f4m_141a6f2e0

// @f4 0x141a6f350
namespace f4m_141a6f350 {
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

// class key unknown (no RTTI)
class hkSurfaceConstraintInfo {
    uint8_t data[64];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkSurfaceConstraintInfo>(hkSurfaceConstraintInfo* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkSurfaceConstraintInfo)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141a6f350

// @f4 0x141a6f3c0
namespace f4m_141a6f3c0 {
// src: reasoned name for the per-thread allocator state.
struct ThreadLocalStackAllocator
{
    const void* vtable;
    void* implementation;
    int slabSize;
    char* cursor;
    char* slabEnd;
    char* deferredFreeEnd;
};

extern "C" DWORD DAT_145b02960;
void FUN_141507190(ThreadLocalStackAllocator* allocator, void* block, int size);

// src: reasoned name from the size rounding and cursor rewind.
void ReleaseThreadLocalBlocks(char* block, int count)
{
    int size = (count * 16 + 127) & ~127;
    ThreadLocalStackAllocator* allocator =
        static_cast<ThreadLocalStackAllocator*>(TlsGetValue(DAT_145b02960));
    int alignedSize = (size + 15) & ~15;
    if (size <= allocator->slabSize && block + alignedSize == allocator->cursor &&
        allocator->deferredFreeEnd != block)
    {
        allocator->cursor = block;
        return;
    }
    FUN_141507190(allocator, block, alignedSize);
}
}   // namespace f4m_141a6f3c0

// @f4 0x141a6f440
namespace f4m_141a6f440 {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId_14063fbd0 {
    unsigned int value;
    BodyId_14063fbd0() {}
};

struct ThreadSafetyCheck_14063fbd0 {
    uint8_t unk00[8];
};

struct BodyManager_14063fbd0 {
    uint8_t unk00[0x680];
};

void FUN_1414b2700(ThreadSafetyCheck_14063fbd0* check) throw();
void FUN_1414b28c0(ThreadSafetyCheck_14063fbd0* check) throw();
void FUN_141a6f4b0(BodyManager_14063fbd0* manager, BodyId_14063fbd0 id, unsigned short key, const float& value) throw();

struct World_14063fbd0 {
    uint8_t unk00[0x10];
    BodyManager_14063fbd0 bodyManager;
    ThreadSafetyCheck_14063fbd0 threadSafety;
    void FUN_141a6f440(BodyId_14063fbd0 bodyId, unsigned short key, const float& value);
};

struct WriteGuard_14063fbd0 {
    ThreadSafetyCheck_14063fbd0& check;
    WriteGuard_14063fbd0(ThreadSafetyCheck_14063fbd0& c) : check(c) { FUN_1414b2700(&check); }
    ~WriteGuard_14063fbd0() { FUN_1414b28c0(&check); }
};

void World_14063fbd0::FUN_141a6f440(BodyId_14063fbd0 bodyId, unsigned short key, const float& value)
{
    WriteGuard_14063fbd0 guard(threadSafety);
    FUN_141a6f4b0(&bodyManager, bodyId, key, value);
}
}   // namespace f4m_141a6f440

// @f4 0x141a6f4b0
namespace f4m_141a6f4b0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator DAT_14382a4d0;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    int get(int index) const { return (m_words.m_data[index >> 5] >> (index & 31)) & 1; }
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

class hknpCharacterProxy;

struct hknpCharacterProxyProperty
{
    hknpCharacterProxy* m_proxyController;
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

        // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
    // src: PC_PDB_2019 0x141a6f4b0
    template<typename T>
    void setProperty(hknpBodyId id, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (id.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(id.value());
        static_cast<T*>(buffer->m_properties)[id.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template void hknpBodyManager::setProperty<hknpCharacterProxyProperty>(hknpBodyId id, hkUint16 key, const hknpCharacterProxyProperty& value);
}   // namespace f4m_141a6f4b0

// @f4 0x141a6f590
namespace f4m_141a6f590 {
// FUN_141a6f590: subscribes a member function of a hknpCharacterProxy to a Havok one-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *DAT_145b02960.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the one-argument signal)
template <typename P0>
struct hkSignal1 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* FUN_141a6f590(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;

// src: RTTI (class name)
class __single_inheritance hknpCharacterProxy;

typedef hkSignal1<hknpWorld*> SignalType;
typedef void (hknpCharacterProxy::*SlotMethod)(hknpWorld*);

template SignalType::Slot* SignalType::FUN_141a6f590<hknpCharacterProxy, SlotMethod>(hknpCharacterProxy* object, SlotMethod method, const char* name);
}   // namespace f4m_141a6f590

// @f4 0x141a6f810
namespace f4m_141a6f810 {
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
class hknpCharacterProxy {
public:
    // class key unknown (no RTTI)
    struct TriggerShape {
        uint8_t data[0xC];  // src: reasoned (the size the code uses)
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
hkLocalArray<hknpCharacterProxy::TriggerShape>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpCharacterProxy::TriggerShape>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a6f810

// @f4 0x141a6f8a0
namespace f4m_141a6f8a0 {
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

// class key unknown (no RTTI)
struct hkSurfaceConstraintInfo {
    uint8_t data[0x40];  // src: reasoned (the size the code uses)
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
hkLocalArray<hkSurfaceConstraintInfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkSurfaceConstraintInfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a6f8a0

// @f4 0x141a6f920
namespace f4m_141a6f920 {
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

// class key unknown (no RTTI)
struct hkSurfaceConstraintInteraction {
    uint8_t data[0x10];  // src: reasoned (the size the code uses)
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
hkLocalArray<hkSurfaceConstraintInteraction>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkSurfaceConstraintInteraction>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a6f920

// @f4 0x141a6fa50
namespace f4m_141a6fa50 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141a6fa50(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a6fa50

// @f4 0x141a6fab0
namespace f4m_141a6fab0 {
// Base interface of the Havok memory system; only the virtuals up to bufFree
// matter for the array.  // src: PDB 1.10.155
struct hkMemoryAllocator
{
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// Allocator that hands the request to the heap.  // src: PDB 1.10.155
struct hkContainerHeapAllocator : hkMemoryAllocator
{
	static hkContainerHeapAllocator s_alloc;
};

// A character-proxy contact record; the buffer is freed in 64-byte blocks.
// src: PDB 1.10.155
struct CharacterProxyContact
{
	unsigned char m_pad[0x40];
};

// src: PDB 1.10.155
struct CharacterProxyContactArray
{
	CharacterProxyContact* m_data;   // 0x00
	int m_size;                      // 0x08
	int m_capacityAndFlags;          // 0x0C, top two bits carry flags
};

extern hkContainerHeapAllocator DAT_14382a4d0;

// Destroys the array and returns its buffer to the heap.  A negative capacity
// means the array still uses inplace storage, so only the bookkeeping is reset.
// src: PDB 1.10.155  hkArray<hknpCharacterProxy::Contact,
// hkContainerHeapAllocator>::~hkArray
void FUN_141a6fab0(CharacterProxyContactArray* array)
{
	hkMemoryAllocator& allocator = DAT_14382a4d0;
	int capacityAndFlags = array->m_capacityAndFlags;

	array->m_size = 0;
	if (capacityAndFlags >= 0)
	{
		allocator.bufFree(array->m_data, (capacityAndFlags & 0x3FFFFFFF) * 64);
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
	else
	{
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
}
}   // namespace f4m_141a6fab0

// @f4 0x141a6fb10
namespace f4m_141a6fb10 {
struct HeapAllocator
{
    virtual ~HeapAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern HeapAllocator DAT_14382a4d0;

struct HavokArray
{
    void* elements;
    int32_t count;
    int32_t capacityAndFlags;

    void FUN_141a6fb10();
};

void HavokArray::FUN_141a6fb10()
{
    const int32_t elementSize = 16;
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HeapAllocator* heap = &DAT_14382a4d0;
        heap->BufferFree(elements, (capacity & 0x3fffffff) * elementSize);
    }
    elements = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a6fb10

// @f4 0x141a6fb70
namespace f4m_141a6fb70 {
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

void FUN_141a6fb70(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 12);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141a6fb70

// @f4 0x141a6fbd0
namespace f4m_141a6fbd0 {
// The global Havok memory allocator singleton: RTTI ??_R0?AVhkMemoryAllocator@@@8 at 0x14382a4e0,
// vtable ??_7hkMemoryAllocator@@6B@ at 0x142dbce88.  src: RTTI in the executable.
struct AllocVTable {
    void* rtti;                                     // +0x00
    void* (*BlockAlloc)(void*, int);                // +0x08
    void (*BlockFree)(void*, void*, int);           // +0x10
    void* (*BufAlloc)(void*, int);                  // +0x18
    void (*BufFree)(void*, void*, int);             // +0x20
};

struct AllocObject {
    AllocVTable* vtable;                            // +0x00
};

extern AllocObject DAT_14382a4d0;

// An array whose backing block is released in units of 64-byte items.  src: layout read from the call site.
struct Target {
    void* data;          // +0x00
    uint32_t size;       // +0x08
    int32_t capacity;    // +0x0c, high bit set means the block is not owned
};

void FUN_141a6fbd0(Target* self) {
    int32_t cap = self->capacity;
    self->size = 0;
    if (cap >= 0) {
        DAT_14382a4d0.vtable->BufFree(&DAT_14382a4d0, self->data, (cap & 0x3fffffff) * 64);
    }
    self->data = nullptr;
    self->capacity = 0x80000000;
}
}   // namespace f4m_141a6fbd0

// @f4 0x141a6fc30
namespace f4m_141a6fc30 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141a6fc30 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item141a6fc30 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141a6fc30 {
    Item141a6fc30* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_141a6fc30();
};

// hkArray::clearAndDeallocate.
void HavokArray141a6fc30::FUN_141a6fc30()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141a6fc30*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141a6fc30)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141a6fc30

// @f4 0x141a6fcf0
namespace f4m_141a6fcf0 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141a6fcf0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item141a6fcf0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141a6fcf0 {
    Item141a6fcf0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_141a6fcf0();
};

// hkArray::clearAndDeallocate.
void HavokArray141a6fcf0::FUN_141a6fcf0()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141a6fcf0*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141a6fcf0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141a6fcf0

// @f4 0x141a6fd50
namespace f4m_141a6fd50 {
// src: Havok (hkLocalArray<T>::~hkLocalArray): returns the local buffer to the thread's LIFO allocator (hkDeallocateStack; frees in place when it is the
// in place when it is the last block of the slab, otherwise hkLifoAllocator::slowBlockFree, FUN_141507190), then
// the hkArray base frees heap storage through hkContainerHeapAllocator::s_alloc (DAT_14382a4d0).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            FUN_141507190(p, numBytes);
    }

    void FUN_141507190(void* p, int numBytes) throw();   // hkLifoAllocator::slowBlockFree

    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot; its LIFO stack comes first)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

template <class T>
void hkDeallocateStack141a6fd50(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);   // slot 4
};

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

struct Element141a6fd50
{
    char data[0xc];
};

// src: Havok (hkArrayBase<T> / hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray141a6fd50
{
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray141a6fd50() { _clearAndDeallocate(DAT_14382a4d0); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkLocalArray<T>: an hkArray whose first buffer comes from the thread's LIFO allocator)
template <class T>
class hkLocalArray141a6fd50 : public hkArray141a6fd50<T>
{
public:
    ~hkLocalArray141a6fd50()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack141a6fd50(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;          // 10
    int m_initialCapacity;     // 18
};

template class hkLocalArray141a6fd50<Element141a6fd50>;
}   // namespace f4m_141a6fd50

// @f4 0x141a6ff90
namespace f4m_141a6ff90 {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;
extern const void* const DAT_142c4a7c0[];


struct PairBuffer {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* data;
    uint32_t unk28;
    int32_t count;
};

void FUN_141a6ff90(PairBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk28 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141a6ff90

// @f4 0x141a6fff0
namespace f4m_141a6fff0 {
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
void* FUN_141a6fff0()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141a6fff0
