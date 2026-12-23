// src/f4staging/f4blk_1414d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1414d2210
namespace f4m_1414d2210 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef unsigned int Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_1414d2210(Allocator& allocator, const Element& value);
};
void Array::FUN_1414d2210(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_1414d2210

// @f4 0x1414d2350
namespace f4m_1414d2350 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_1414d2350(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d2350

// @f4 0x1414d23a0
namespace f4m_1414d23a0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_1414d23a0(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d23a0

// @f4 0x1414d23f0
namespace f4m_1414d23f0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_1414d23f0(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d23f0

// @f4 0x1414d2440
namespace f4m_1414d2440 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_1414d2440(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d2440

// @f4 0x1414d2490
namespace f4m_1414d2490 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_1414d2490(hkArray16* self, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace f4m_1414d2490

// @f4 0x1414d24f0
namespace f4m_1414d24f0 {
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
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1414d24f0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        Range() : m_numElements(0) {}

        Block* m_startBlock;
        int    m_startByteLocation;
        int    m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange() : m_next(0) {}

        LinkedRange* m_next;
        int          m_startBlockNumElements;
    };
};

template void hkArrayBase<hkBlockStreamBase::LinkedRange>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1414d24f0

// @f4 0x1414d25c0
namespace f4m_1414d25c0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct WriteAccessGuard
{
    WriteAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireWriteAccess(); }
    ~WriteAccessGuard() throw() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};

template <class T, int INVALID, class D>
struct hkHandle
{
    T m_value;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpConstraint
{
public:
    char pad[0x38];
};

class hknpConstraintManager
{
public:
    char pad00[8];
    hknpConstraint* m_constraints;              // 0x08
    char pad10[0x30 - 0x10];
};

class hknpWorld
{
public:
    hknpConstraint& accessConstraint(hknpConstraintId constraintId);

    char pad00[0x120];
    hknpConstraintManager m_constraintManager;  // 0x120
    char pad150[0x690 - 0x150];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x1414d25c0
hknpConstraint& hknpWorld::accessConstraint(hknpConstraintId constraintId)
{
    WriteAccessGuard guard(m_threadSafetyCheck);
    {
        ReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    return m_constraintManager.m_constraints[constraintId.m_value];
}
}   // namespace f4m_1414d25c0

// @f4 0x1414d2630
namespace f4m_1414d2630 {
// src: PC_PDB_2019 0x1414d2630
// src: Havok Content Tools 2012.1.0

class hkMemoryAllocator {};
class hkTask;

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore, bound in the shared symbol map)
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int itemSize);
};

extern "C" hkMemoryAllocator DAT_14382a4d0;

template <class T, int N, class D>
struct hkHandle {
    T m_value;
};

// src: Havok Content Tools 2012.1.0 (hkReferencedObject layout)
class hkTask {
public:
    void* m_vtable;                 // +0
    unsigned short m_refCount;      // +8
    unsigned short m_flags;         // +0xa

    // src: Havok Content Tools 2012.1.0 (hkReferencedObject::addReference)
    inline void addReference() {
        if (m_flags == 0) return;
        long* ref = (long*)&m_refCount;
        for (;;) {
            long old = *ref;
            long next = (((old + 1) ^ old) & 0xffff) ^ old;
            if (_InterlockedCompareExchange(ref, next, old) == old) break;
        }
    }

    // src: Havok Content Tools 2012.1.0 (hkReferencedObject::removeReference)
    inline void removeReference() {
        if (m_flags == 0) return;
        long* ref = (long*)&m_refCount;
        long next;
        for (;;) {
            long old = *ref;
            next = (((old - 1) ^ old) & 0xffff) ^ old;
            if (_InterlockedCompareExchange(ref, next, old) == old) break;
        }
        if ((unsigned short)next == 0) {
            void** vt = (void**)m_vtable;
            typedef void (__fastcall *DestroyFn)(hkTask*);
            ((DestroyFn)vt[3])(this);
        }
    }
};

struct hkTaskInfo {
    hkTask* m_task;          // +0
    int m_multiplicity;      // +8
    int m_pad;               // +12
};

struct hkTaskGraph {
    struct TaskIdDiscriminant {};

    hkTaskInfo* m_tasks_data;        // +0
    int m_tasks_size;                // +8
    int m_tasks_capacityAndFlags;    // +12
    char m_dependencies[16];         // +16

    // src: PC_PDB_2019 0x1414d2630
    hkHandle<unsigned short, 65535, TaskIdDiscriminant> addTask(hkTask* task, int multiplicity);
};

hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>
hkTaskGraph::addTask(hkTask* task, int multiplicity)
{
    hkHandle<unsigned short, 65535, TaskIdDiscriminant> handle;
    handle.m_value = (unsigned short)m_tasks_size;

    if (m_tasks_size == (m_tasks_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, (int)sizeof(hkTaskInfo));
    }

    hkTaskInfo* p = m_tasks_data + m_tasks_size;
    if (p) *(void**)p = 0;

    hkTaskInfo& info = m_tasks_data[m_tasks_size];
    ++m_tasks_size;

    if (task) task->addReference();

    hkTask* old = info.m_task;
    if (old) old->removeReference();

    info.m_task = task;
    info.m_multiplicity = multiplicity;

    return handle;
}
}   // namespace f4m_1414d2630

// @f4 0x1414d28e0
namespace f4m_1414d28e0 {
// src: reasoned layout: a counted array of 32-bit values
struct Array_1414d28e0 {
    unsigned int* data;  // 00
    int count;  // 08
};

// src: reasoned; fills every element with the negated value. Name unknown.
void FUN_1414d28e0(Array_1414d28e0* array, unsigned int value)
{
    unsigned int* p = array->data;
    for (int i = array->count - 1; i >= 0; --i) {
        *p++ = 0u - value;
    }
}
}   // namespace f4m_1414d28e0

// @f4 0x1414d2990
namespace f4m_1414d2990 {
struct Object_1414d2990
{
    void FUN_1414d2990();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_1414d2990::FUN_1414d2990()
{
    callback(context);
}
}   // namespace f4m_1414d2990

// @f4 0x1414d29a0
namespace f4m_1414d29a0 {
struct hknpBodyQualityId
{
    uint32_t value;
};

class hknpWorldEx {};

struct BodyQualityMemberSlot
{
    const void* dispatch;
    BodyQualityMemberSlot* next;
    hknpWorldEx* world;
    void (hknpWorldEx::*callback)(hknpBodyQualityId);

    void FUN_1414d29a0(hknpBodyQualityId quality);
};

void BodyQualityMemberSlot::FUN_1414d29a0(hknpBodyQualityId quality)
{
    (world->*callback)(quality);
}
}   // namespace f4m_1414d29a0

// @f4 0x1414d29c0
namespace f4m_1414d29c0 {
// FUN_1414d29c0: a Havok signal's member slot passes the fired argument on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    virtual ~hkSlot() {}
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
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void FUN_1414d29c0(P0 p0) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal); a private stand-in, its contents are not used here
struct hknpMaterialId
{
    uint32_t unknown000;
};

class __single_inheritance hknpWorldEx;  // src: RTTI

template void hkSignal1<hknpMaterialId>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpMaterialId)>::FUN_1414d29c0(hknpMaterialId p0);
}   // namespace f4m_1414d29c0

// @f4 0x1414d29e0
namespace f4m_1414d29e0 {
// src: PC_PDB_2019 0x1414d29e0
class hknpWorld;
class hknpSimulation
{
public:
	virtual void checkConsistency(hknpWorld* world, int checkFlags);
};

void hknpSimulation::checkConsistency(hknpWorld* world, int checkFlags)
{
}
}   // namespace f4m_1414d29e0

// @f4 0x1414d29f0
namespace f4m_1414d29f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1414d29f0(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1414d29f0

// @f4 0x1414d2a00
namespace f4m_1414d2a00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1414d2a00(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1414d2a00

// @f4 0x1414d2a10
namespace f4m_1414d2a10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1414d2a10(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1414d2a10

// @f4 0x1414d2a20
namespace f4m_1414d2a20 {
// src: PC_PDB_2019 0x1414d2a20
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	~hkRefPtr()
	{
		if (m_pntr != 0)
			m_pntr->removeReference();
	}
};

namespace hkTaskGraph
{
	struct TaskInfo
	{
		hkReferencedObject* m_ptr;
		char m_pad[8];

		~TaskInfo()
		{
			if (m_ptr != 0)
				m_ptr->removeReference();
			m_ptr = 0;
		}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x1414d2a20
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkTaskGraph::TaskInfo>;
}   // namespace f4m_1414d2a20

// @f4 0x1414d2b60
namespace f4m_1414d2b60 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_1414d2b60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1414d2b60 DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_1414d2b60 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_1414d2b60(PointerArray_1414d2b60* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_1414d2b60* allocator = &DAT_14382a4d0;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414d2b60

// @f4 0x1414d2bc0
namespace f4m_1414d2bc0 {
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
void FUN_1414d2bc0(ValueBuffer* buffer)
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
}   // namespace f4m_1414d2bc0

// @f4 0x1414d2c20
namespace f4m_1414d2c20 {
// A task held by a graph entry.  The fourth virtual function (vtable slot 3)
// runs when the last reference is released; the two 16-bit counters share one
// 32-bit word.
struct hkTask {
    virtual void fn0();
    virtual void fn1();
    virtual void fn2();
    virtual void onReleased();

    void removeReference() {
        if (m_activeCount == 0) {
            return;
        }
        uint32_t* word = reinterpret_cast<uint32_t*>(&m_refCount);
        for (;;) {
            uint32_t oldWord = *word;
            uint32_t newWord = (oldWord & 0xFFFF0000u) | ((oldWord - 1) & 0xFFFFu);
            if (_InterlockedCompareExchange(reinterpret_cast<long*>(word), (long)newWord, (long)oldWord) == (long)oldWord) {
                if (static_cast<uint16_t>(newWord) == 0) {
                    onReleased();
                }
                break;
            }
        }
    }

    uint16_t m_refCount;
    uint16_t m_activeCount;
};

struct hkTaskInfo {
    hkTask* m_task;
    void* m_owner;
};

// The heap allocator singleton the graph arrays are bound to.
class hkContainerHeapAllocator {
public:
    virtual void fn0();
    virtual void fn1();
    virtual void fn2();
    virtual void fn3();
    virtual void deallocate(void* memory, int bytes);
    virtual void fn5();
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct hkArray {
    hkTaskInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d2c20(hkArray* array) {
    hkTaskInfo* data = array->m_data;
    for (int i = array->m_size - 1; i >= 0; --i) {
        hkTaskInfo* info = &data[i];
        if (info->m_task != 0) {
            info->m_task->removeReference();
        }
        info->m_task = 0;
    }
    array->m_size = 0;
    if (array->m_capacityAndFlags >= 0) {
        hkContainerHeapAllocator& allocator = DAT_14382a4d0;
        allocator.deallocate(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * 16);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace f4m_1414d2c20

// @f4 0x1414d2cf0
namespace f4m_1414d2cf0 {
// src: PC_PDB_2019 0x0x1414d2cf0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_1414d2cf0
{
	char m_pad[144];
};

template <typename T, typename A>
class hkArray_1414d2cf0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray_1414d2cf0<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray_1414d2cf0<Elem_1414d2cf0, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2cf0

// @f4 0x1414d2d50
namespace f4m_1414d2d50 {
// src: PC_PDB_2019 0x0x1414d2d50
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_1414d2d50
{
	char m_pad[4];
};

template <typename T, typename A>
class hkArray_1414d2d50
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray_1414d2d50<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = DAT_14382a4c8;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray_1414d2d50<Elem_1414d2d50, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2d50

// @f4 0x1414d2db0
namespace f4m_1414d2db0 {
// src: PC_PDB_2019 0x1414d2db0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct BodyIdPair_1414d2db0
{
	char m_pad[8];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<BodyIdPair_1414d2db0, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2db0

// @f4 0x1414d2e10
namespace f4m_1414d2e10 {
// src: PC_PDB_2019 0x1414d2e10
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

namespace hkBlockStreamBase
{
	class LinkedRange
	{
		char m_pad[32];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1414d2e10
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414d2e10
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkBlockStreamBase::LinkedRange, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2e10

// @f4 0x1414d2e70
namespace f4m_1414d2e70 {
// src: PC_PDB_2019 0x1414d2e70
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hknpSolverSumVelocity
{
	char m_pad[32];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1414d2e70
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414d2e70
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2e70

// @f4 0x1414d2ed0
namespace f4m_1414d2ed0 {
// src: PC_PDB_2019 0x1414d2ed0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hknpSolverVelocity
{
	char m_pad[32];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1414d2ed0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414d2ed0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpSolverVelocity, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1414d2ed0

// @f4 0x1414d2fc0
namespace f4m_1414d2fc0 {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBody;
class hknpShape;
struct hknpCollisionCache;
struct hknpCsContactJacInjector;

// hknpCollisionDetector dispatches collision tests through a virtual entry point.
// src: PC_PDB_2019 0x1414d2fc0
class hknpCollisionDetector
{
public:
	virtual void collide(hknpSimulationThreadContext const& tl, hknpModifierSharedData const& sharedData, hknpCdBody* cdBodyA, hknpShape const* shapeA, hknpCdBody* cdBodyB, hknpShape const* shapeB, hknpCollisionCache* collisionCache, hknpCsContactJacInjector* jacInjector);
};

void hknpCollisionDetector::collide(hknpSimulationThreadContext const& tl, hknpModifierSharedData const& sharedData, hknpCdBody* cdBodyA, hknpShape const* shapeA, hknpCdBody* cdBodyB, hknpShape const* shapeB, hknpCollisionCache* collisionCache, hknpCsContactJacInjector* jacInjector)
{
}
}   // namespace f4m_1414d2fc0
