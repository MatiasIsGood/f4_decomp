// src/f4staging/f4blk_141de0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141deb0a0
namespace f4m_141deb0a0 {
// addr: 0x141a98a50
// src: RTTI (hkxVertexAnimation constructor)

class hkFinishLoadedObjectFlag_141a98a50 { public: int m_finishing; };

extern const void* const DAT_142e66b88[];

extern "C" void FUN_1414b01b0(void* self, hkFinishLoadedObjectFlag_141a98a50 flag);

struct hkxVertexAnimation_141a98a50
{
    const void* m_vtable;
    uint8_t m_pad[0x10];
    uint8_t m_vertData[0x88];
};

void* FUN_141deb0a0(hkxVertexAnimation_141a98a50* self, hkFinishLoadedObjectFlag_141a98a50 flag)
{
    self->m_vtable = DAT_142e66b88;
    FUN_1414b01b0(&self->m_vertData, flag);
    return self;
}
}   // namespace f4m_141deb0a0

// @f4 0x141deb370
namespace f4m_141deb370 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbAuxiliaryNodeInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141deb370
template <>
hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141deb370

// @f4 0x141deb440
namespace f4m_141deb440 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbBehaviorGraph : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141deb440
template <>
hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141deb440

// @f4 0x141deb540
namespace f4m_141deb540 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141deb540 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141deb540();
};

hkRefPtr_141deb540::~hkRefPtr_141deb540() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141deb540

// @f4 0x141deb5a0
namespace f4m_141deb5a0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141deb5a0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141deb5a0();
};

hkRefPtr_141deb5a0::~hkRefPtr_141deb5a0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141deb5a0

// @f4 0x141deb600
namespace f4m_141deb600 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414b01c0(void*);

void FUN_141deb600(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m8);
    FUN_1414b01c0(apArg1);
}
}   // namespace f4m_141deb600

// @f4 0x141deb640
namespace f4m_141deb640 {
class Object_141de0800;
void FUN_1414b01c0(void*);

extern Object_141de0800 DAT_14382a4d0;

class MemoryAllocator_141deb640 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

static inline MemoryAllocator_141deb640* Allocator_141deb640()
{
    return reinterpret_cast<MemoryAllocator_141deb640*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
}

struct Object_141deb640
{
    void* vtable;                 
    uint64_t unk08;               
    uint64_t unk10;               
    uint64_t unk18;               
    void** data;                  
    uint32_t size;                
    uint32_t capacity;            
};

extern char DAT_142c4a7c0;

void FUN_141deb640(Object_141deb640* object)
{
    void** data = object->data;
    for (int index = (int)object->size - 1; index >= 0; --index)
        FUN_1414b01c0(&data[index]);

    uint32_t capacity = object->capacity;
    object->size = 0;
    if ((int)capacity >= 0)
        Allocator_141deb640()->unk20(object->data, (capacity & 0x3fffffff) * 8);
    object->data = 0;
    object->capacity = 0x80000000;
    FUN_1414b01c0(&object->unk18);
    object->vtable = reinterpret_cast<uint8_t*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141deb640

// @f4 0x141deb6d0
namespace f4m_141deb6d0 {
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

class hkContainerHeapAllocator
{
};

template <class T, class Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator* allocator = &DAT_14382a4d0;
            allocator->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern const void* DAT_142c4a7c0[];

class hkbBehaviorEventsInfo
{
public:
    void FUN_141deb6d0();

    const void* const* vtable;
    uint16_t m_referenceCount;
    uint16_t m_memSize;
    uint64_t m_characterId;
    hkArray<short, hkContainerHeapAllocator> m_externalEventIds;
    int m_padding;
};

// Destructor body: release the event id array, then fall back to the hkBaseObject vtable.
void hkbBehaviorEventsInfo::FUN_141deb6d0()
{
    m_externalEventIds.~hkArray();
    vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141deb6d0

// @f4 0x141deb8b0
namespace f4m_141deb8b0 {
class hkbBehaviorGraphData : public hkReferencedObject
{
};

class hkbBehaviorInfo : public hkReferencedObject
{
public:
    struct IdToNamePair
    {
        hkStringPtr m_behaviorName;
        hkStringPtr m_nodeName;
        hkInt16 m_toolType;
        hkInt16 m_id;
    };

    void FUN_141deb8b0() throw();

    hkUint64 m_characterId;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    hkArray<hkbBehaviorInfo::IdToNamePair, hkContainerHeapAllocator> m_idToNamePairs;
};

// src: PC_PDB_2019 0x141deb8b0 (virtual hkbBehaviorInfo::~hkbBehaviorInfo, written as its teardown)
void hkbBehaviorInfo::FUN_141deb8b0() throw()
{
    m_idToNamePairs.clearAndDeallocate();
    m_data.~hkRefPtr<hkbBehaviorGraphData>();
    hkReferencedObject::~hkReferencedObject();
}
}   // namespace f4m_141deb8b0

// @f4 0x141debc10
namespace f4m_141debc10 {
// src: reasoned 0x141debc10
class hkMemoryAllocator {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void* p, int size);
};
extern char DAT_14382a4d0[];
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) {}
    hkBaseObject() {}
};
struct hkArrayRaw { void* data; int size; int capAndFlags; };
struct hkbBlenderGeneratorInternalState_x {
    void* vt; int ref; int pad; char pad2[8];
    hkArrayRaw children;
    hkArrayRaw weights;
};
static void hkArrayClear(hkArrayRaw& a, int elemSize)
{
    a.size = 0;
    if (a.capAndFlags >= 0)
        ((hkMemoryAllocator*)DAT_14382a4d0)->bufFree(a.data, (a.capAndFlags & 0x3fffffff) * elemSize);
    a.data = 0;
    a.capAndFlags = 0x80000000;
}
void FUN_141debc10(hkbBlenderGeneratorInternalState_x* self)
{
    hkArrayClear(self->weights, 8);
    hkArrayClear(self->children, 8);
    new ((void*)self) hkBaseObject();
}
}   // namespace f4m_141debc10

// @f4 0x141debcb0
namespace f4m_141debcb0 {
class Object_141de0800;

class Allocator_141debcb0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141de0800 DAT_14382a4d0;
extern char DAT_142c4a7c0;

struct DynArray_141debcb0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

struct Object_141debcb0 {
    const void* const* vtable;
    uint8_t unk08[0x48];
    DynArray_141debcb0 array50;
    DynArray_141debcb0 array60;
};

static void FreeArray_141debcb0(DynArray_141debcb0* array)
{
    array->field08 = 0;
    if (array->count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(array->count & 0x3fffffff) * 48;
        Allocator_141debcb0* allocator = reinterpret_cast<Allocator_141debcb0*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->count = static_cast<int32_t>(0x80000000u);
}

void FUN_141debcb0(Object_141debcb0* object)
{
    FreeArray_141debcb0(&object->array60);
    FreeArray_141debcb0(&object->array50);
    object->vtable = reinterpret_cast<const void* const*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141debcb0

// @f4 0x141debd50
namespace f4m_141debd50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1414b01c0(void*);

void* FUN_141debd50(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m18);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141debd50

// @f4 0x141debd80
namespace f4m_141debd80 {
// src: PC_PDB_2019 0x141debd80

class __declspec(novtable) hkbLinkedSymbolInfo : public hkReferencedObject {
public:
    virtual ~hkbLinkedSymbolInfo() throw();
    hkArray<hkStringPtr> m_eventNames;     // +0x10
    hkArray<hkStringPtr> m_variableNames;  // +0x20
};

hkbLinkedSymbolInfo::~hkbLinkedSymbolInfo() throw()
{
}
}   // namespace f4m_141debd80
