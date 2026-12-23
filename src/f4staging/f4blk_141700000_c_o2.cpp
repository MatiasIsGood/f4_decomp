// src/f4staging/f4blk_141700000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14170c200
namespace f4m_14170c200 {
// Havok memory allocator interface; slot 4 frees a buffer of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 16-byte array element.
struct Element16
{
    uint64_t data[2];
};

// hkArray<Element16> (hkArrayBase layout: data, size, capacity with the "don't deallocate" flag in the top bit).
struct Element16Array
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    Element16* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    void FUN_14170c200();
};

// The container heap allocator (hkContainerHeapAllocator::s_alloc).
extern hkMemoryAllocator DAT_14382a4d0;

// Empties the array and returns its buffer to the container heap unless the buffer is not owned.
void Element16Array::FUN_14170c200()
{
    hkMemoryAllocator& allocator = DAT_14382a4d0;
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Element16));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_14170c200

// @f4 0x14170c330
namespace f4m_14170c330 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void FUN_14170c330(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_14170c330

// @f4 0x14170c390
namespace f4m_14170c390 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void FUN_14170c390(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_14170c390

// @f4 0x14170c420
namespace f4m_14170c420 {
struct EntryNode_14170c420 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_14170c420* apEntry);
extern "C" void FUN_140005280(void* apQueue, EntryNode_14170c420* apEntry);

struct QueueSlot_14170c420 {
    EntryNode_14170c420* pHead;
    EntryNode_14170c420** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_14170c420* apEntry) {
        FUN_140005280(this, apEntry);
    }
};

struct BucketQueue_14170c420 {
    QueueSlot_14170c420 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_14170c420* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_14170c420 {
    uint64_t aHeader[17632];
    BucketQueue_14170c420 ReleaseQueue;
};

extern "C" EntryDBMgr_14170c420* DAT_1438ccfd0;

struct RHandle_14170c420 {
    uint64_t prefix;
    EntryNode_14170c420* pEntry;
    ~RHandle_14170c420();
};

// src: PC_PDB_2019 0x14170c420
RHandle_14170c420::~RHandle_14170c420() {
    EntryNode_14170c420* entry = pEntry;
    if (entry) {
        EntryDBMgr_14170c420* db = DAT_1438ccfd0;
        if (FUN_141b6e100(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_14170c420

// @f4 0x14170c490
namespace f4m_14170c490 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An object holding an hkRefPtr<T> at +0x10.  src: reasoned
struct HavokReferenceOwner_14170c490 {
    void ClearReference();

    uint8_t unk000[0x10];
    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
void HavokReferenceOwner_14170c490::ClearReference()
{
    if (object)
        object->removeReference();
    object = 0;
}
}   // namespace f4m_14170c490

// @f4 0x14170c530
namespace f4m_14170c530 {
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
void FUN_14170c530(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_14170c530

// @f4 0x14170c5c0
namespace f4m_14170c5c0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void FUN_14170c5c0(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_14170c5c0

// @f4 0x14170c650
namespace f4m_14170c650 {
struct HavokClass;
struct StatisticsCollector;

union ReferenceState
{
    long word;
    struct
    {
        uint32_t count : 16;
        uint32_t allocationSize : 16;
    } fields;
};

struct HavokObject
{
    virtual ~HavokObject();
    virtual const HavokClass* GetClassType() const;
    virtual void CalculateContentStatistics(StatisticsCollector* collector) const;
    virtual void DeleteThisReferencedObject() const;

    union
    {
        volatile long word;
        struct
        {
            uint16_t count;
            uint16_t allocationSize;
        } halves;
    } state;

    void AddReference()
    {
        if (!state.halves.allocationSize)
            return;

        ReferenceState previous;
        ReferenceState incremented;
        do
        {
            previous.word = state.word;
            incremented = previous;
            ++incremented.fields.count;
        }
        while (_InterlockedCompareExchange(&state.word, incremented.word, previous.word) != previous.word);
    }

    void RemoveReference()
    {
        if (!state.halves.allocationSize)
            return;

        long previous;
        long decremented;
        do
        {
            previous = state.word;
            decremented = (previous & ~0xffff) | ((previous - 1) & 0xffff);
        }
        while (_InterlockedCompareExchange(&state.word, decremented, previous) != previous);

        if (!static_cast<uint16_t>(decremented))
            DeleteThisReferencedObject();
    }
};

struct HavokReference
{
    HavokObject* object;
    void FUN_14170c650(HavokObject* replacement);
};

void HavokReference::FUN_14170c650(HavokObject* replacement)
{
    if (replacement)
        replacement->AddReference();
    HavokObject* previous = object;
    if (previous)
        previous->RemoveReference();
    object = replacement;
}
}   // namespace f4m_14170c650

// @f4 0x14170c6e0
namespace f4m_14170c6e0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// A reference-counted pointer and a 32-bit value; FUN_14170c6e0 is its copy assignment: the pointer as a counted
// assignment written out (new reference taken before the old one is dropped), then the value.
struct PointerWithValuec6e0
{
	NiPointer<NiRefObject> m_object;  // 00
	unsigned int           m_value;   // 08

	PointerWithValuec6e0& FUN_14170c6e0(const PointerWithValuec6e0& a_source);
};

PointerWithValuec6e0& PointerWithValuec6e0::FUN_14170c6e0(const PointerWithValuec6e0& a_source)
{
	NiRefObject* object = a_source.m_object.m_object;
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_source.m_value;
	return *this;
}
}   // namespace f4m_14170c6e0

// @f4 0x14170c7a0
namespace f4m_14170c7a0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_14170c7a0 {
    // Starts empty.
    hkRefPtr_14170c7a0() : object(0) {}
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_14170c7a0& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// A value with a reference-counted Havok object.  src: reasoned
struct HavokValueReference_14170c7a0 {
    void Assign(const HavokValueReference_14170c7a0& other);

    int32_t value;
    hkRefPtr_14170c7a0 object;
};

// src: reasoned (assignment: copies the value and the reference)
void HavokValueReference_14170c7a0::Assign(const HavokValueReference_14170c7a0& other)
{
    value = other.value;
    object = other.object.object;
}
}   // namespace f4m_14170c7a0

// @f4 0x14170c8d0
namespace f4m_14170c8d0 {
namespace hkString
{
    int strCmp(const char* a, const char* b);
}

// src: PC_PDB_2019 0x14170c8d0
class hkStringPtr
{
public:
    unsigned int operator!=(const char* cptr) const;

private:
    const char* m_stringAndFlag;

    const char* cString() const
    {
        return (const char*)((uintptr_t)m_stringAndFlag & ~(uintptr_t)1);
    }

    int compareTo(const char* rhs) const
    {
        const char* lhs = cString();
        if (lhs && rhs)
            return hkString::strCmp(lhs, rhs);
        if (lhs)
            return 1;
        if (rhs)
            return -1;
        return 0;
    }
};

unsigned int hkStringPtr::operator!=(const char* cptr) const
{
    return compareTo(cptr) != 0;
}
}   // namespace f4m_14170c8d0

// @f4 0x14170cc00
namespace f4m_14170cc00 {
// src: reasoned; a form whose type byte (+0x43) is checked against 0x49 before calling vtable slot 14
class Form_14170cc00 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    char unk08[0x3b];
    unsigned char type;  // 43
};

// src: reasoned; calls slot 14 on forms of type 0x49, always returns true (a visitor). Name unknown.
bool FUN_14170cc00(void* unused0, void* unused1, Form_14170cc00* form)
{
    if (form->type == 0x49) {
        form->Slot14();
    }
    return true;
}
}   // namespace f4m_14170cc00

// @f4 0x14170cc20
namespace f4m_14170cc20 {
extern "C" uint8_t DAT_142c49db8;
extern "C" uint8_t DAT_142c496c8;

struct Trailer_14170cc20
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

struct Context_14170cc20
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct CapView_14170cc20
{
    volatile uint32_t cap;
};

struct SourceItem_14170cc20
{
    uint8_t unk00[0x50];
    Trailer_14170cc20* unk50;
    void* unk58;
    uint8_t unk60[8];
    volatile uint32_t unk68;
};

struct Source_14170cc20
{
    uint8_t unk00[0xd0];
    SourceItem_14170cc20** items;
    int32_t count;
    Trailer_14170cc20* trailer;
};

struct Meta_14170cc20
{
    uint8_t unk00[8];
    uint16_t unk08;
};

struct Owner_14170cc20
{
    uint8_t unk00[8];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Entry_14170cc20
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t unk14;
};

struct Functor_14170cc20
{
    void* vtable;
    Owner_14170cc20* allocator;
};

extern "C" void FUN_1418b52f0(Context_14170cc20* context, void* data);
extern "C" void FUN_141b10f40(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor,
                              uint32_t capacity, uint32_t count, uint32_t itemSize);
extern "C" uint32_t FUN_141b10d80(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor,
                                  uint32_t capacity, uint32_t itemSize);

// src: PC_PDB_2019 0x14170cc20
bool FUN_14170cc20(void* unused, Context_14170cc20* context, Source_14170cc20* source,
                   Meta_14170cc20* meta, Owner_14170cc20* owner)
{
    int32_t count = source->count;
    void* contextValue = context->unk10;
    uint32_t capacity = owner->allocator.capacity;

    Functor_14170cc20 functor;
    functor.vtable = &DAT_142c49db8;
    functor.allocator = owner;
    FUN_141b10f40(&owner->base, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                  capacity, static_cast<uint32_t>(count), 0x18);

    int64_t index = 0;
    for (; index < static_cast<int64_t>(count); ++index)
    {
        SourceItem_14170cc20* item = source->items[index];
        Trailer_14170cc20* first = item->unk50;
        void* second = item->unk58;
        if (first)
            FUN_1418b52f0(context, &first->unk10);
        if (second)
        {
            CapView_14170cc20* capView = (CapView_14170cc20*)&owner->allocator.capacity;
            uint32_t itemCapacity = capView->cap;
            uint16_t code = meta->unk08;
            uint32_t field = item->unk68;
            functor.allocator = owner;
            functor.vtable = &DAT_142c49db8;
            uint32_t slot = FUN_141b10d80(&owner->base,
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), itemCapacity, 0x18);
            functor.vtable = &DAT_142c496c8;
            if (slot != 0xffffffff)
            {
                Entry_14170cc20* entry = static_cast<Entry_14170cc20*>(owner->allocator.data) + slot;
                if (entry)
                {
                    entry->unk00 = second;
                    entry->unk10 = field;
                    entry->unk08 = contextValue;
                    entry->unk14 = code;
                }
            }
        }
    }

    Trailer_14170cc20* tail = source->trailer;
    void* pending = 0;
    if (tail)
        pending = &tail->unk10;
    if (pending)
        FUN_1418b52f0(context, pending);
    return true;
}
}   // namespace f4m_14170cc20

// @f4 0x14170cee0
namespace f4m_14170cee0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14170cee0(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14170cee0

// @f4 0x14170cf40
namespace f4m_14170cf40 {
// FUN_14170cf40: clears a 16-bit-counted resource pointer (dropping its reference, deleting the
// resource with the last one) and returns the pointer holder.

struct Ref16Resource
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    long refWord;
};

struct Ref16Ptr
{
    Ref16Ptr* FUN_14170cf40();

    Ref16Resource* ptr;
};

Ref16Ptr* Ref16Ptr::FUN_14170cf40()
{
    Ref16Resource* resource = ptr;
    if (resource && reinterpret_cast<unsigned short*>(&resource->refWord)[1] != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = resource->refWord;
            newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
        } while (_InterlockedCompareExchange(&resource->refWord, newValue, oldValue) != oldValue);
        if (static_cast<unsigned short>(newValue) == 0) {
            resource->DeleteThis();
        }
    }
    ptr = 0;
    return this;
}
}   // namespace f4m_14170cf40

// @f4 0x14170cfb0
namespace f4m_14170cfb0 {
void FUN_1417061f0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSResourceAssetLoader; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSResourceAssetLoader(void* object, uint32_t flags) {
    FUN_1417061f0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 120 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_14170cfb0
