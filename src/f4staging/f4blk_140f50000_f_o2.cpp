// src/f4staging/f4blk_140f50000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <float.h>
#include <new>
#include "BSSpinLock.h"
#include "NiRefObject.h"

// @f4 0x140f5f020
namespace f4m_140f5f020 {
// Object with an intrusive reference count at 0x08.
struct RefCounted
{
    virtual ~RefCounted();
    virtual void DeleteThis();

    long refCount;  // 0x08

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }
};

// Array of counted pointers.
struct RefArray
{
    RefCounted** items;
};

// Drops the references held by count entries starting at first.
void FUN_140f5f020(RefArray* array, uint32_t first, uint32_t count)
{
    RefCounted** item = &array->items[first];
    for (uint32_t i = 0; i < count; ++i, ++item) {
        if (*item)
            (*item)->DecRef();
    }
}
}   // namespace f4m_140f5f020

// @f4 0x140f5f070
namespace f4m_140f5f070 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_140f5f070(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_140f5f070

// @f4 0x140f5f0f0
namespace f4m_140f5f0f0 {
struct NiPointerDetectionListener;  // NiPointer<DetectionListener>

// BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>
struct NiPointerDetectionListenerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerDetectionListenerArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<DetectionListener>) */);
}
}   // namespace f4m_140f5f0f0

// @f4 0x140f5f140
namespace f4m_140f5f140 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class DetectionListener : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>
struct NiPointerDetectionListenerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x140f5f140
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerDetectionListenerArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<DetectionListener>* items = (NiPointer<DetectionListener>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<DetectionListener>();
            }
            size = 0;
        }
    } else {
        NiPointer<DetectionListener>* items = (NiPointer<DetectionListener>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<DetectionListener>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<DetectionListener>));
        size -= count;
    }
}
}   // namespace f4m_140f5f140

// @f4 0x140f5f220
namespace f4m_140f5f220 {
class DetectionListener;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140f5f220
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<DetectionListener> > BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<DetectionListener> >);
}   // namespace f4m_140f5f220

// @f4 0x140f5f290
namespace f4m_140f5f290 {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmartPtr_140f5f290 {
    ~SmartPtr_140f5f290()
    {
        BSIntrusiveRefCounted* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    BSIntrusiveRefCounted* ptr;
};

struct Iterator {
    Iterator(SmartPtr_140f5f290* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr_140f5f290* ptr;
};

struct SmartPtrArray {
    Iterator FUN_140f5f290(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr_140f5f290* Data() { return static_cast<SmartPtr_140f5f290*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::FUN_140f5f290(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr_140f5f290();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr_140f5f290));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140f5f290

// @f4 0x140f5f350
namespace f4m_140f5f350 {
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

// A BSTArray of counted pointers.
struct PointerArray_140f5f350 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void FUN_140f5f350(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_140f5f350::FUN_140f5f350(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_140f5f350

// @f4 0x140f5f440
namespace f4m_140f5f440 {
class DetectionLevels {
public:
    short sVisualLevel;
    short sSoundLevel;

    short GetMaxLevel() const {
        return sVisualLevel > sSoundLevel ? sVisualLevel : sSoundLevel;
    }

    bool IsOutrankedBy(DetectionLevels aOther) const {
        short myMax = GetMaxLevel();
        return aOther.GetMaxLevel() >= myMax;
    }

    bool Merge(DetectionLevels aDetectionLevel);
};

// src: PC_PDB_2019 0x140f5f440
bool DetectionLevels::Merge(DetectionLevels aDetectionLevel) {
    sVisualLevel = sVisualLevel > aDetectionLevel.sVisualLevel ? sVisualLevel : aDetectionLevel.sVisualLevel;
    sSoundLevel = sSoundLevel > aDetectionLevel.sSoundLevel ? sSoundLevel : aDetectionLevel.sSoundLevel;
    return (aDetectionLevel.sVisualLevel > 0 && aDetectionLevel.sVisualLevel >= sVisualLevel) || IsOutrankedBy(aDetectionLevel);
}
}   // namespace f4m_140f5f440

// @f4 0x140f5f4a0
namespace f4m_140f5f4a0 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Cls_140f5f4a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void FUN_140f5f4a0(uint16_t* src, Cls_140f5f4a0* dst)
{
    uint32_t edi = dst->unk14 + 2;
    uint16_t bp = src[0];
    if (edi > dst->unk10) {
        FUN_140d0a110(dst, edi);
    }
    uint32_t ecx = dst->unk14;
    uint8_t* rax = dst->data;
    *reinterpret_cast<uint16_t*>(rax + ecx) = bp;
    dst->unk14 = edi;
    uint16_t si = src[1];
    edi += 2;
    if (edi > dst->unk10) {
        FUN_140d0a110(dst, edi);
    }
    uint32_t ecx2 = dst->unk14;
    uint8_t* rax2 = dst->data;
    *reinterpret_cast<uint16_t*>(rax2 + ecx2) = si;
    dst->unk14 = edi;
}
}   // namespace f4m_140f5f4a0

// @f4 0x140f5f520
namespace f4m_140f5f520 {
extern "C" void FUN_140d06e20(void* self, const void* src, uint32_t a, uint32_t b);

extern "C" void FUN_140f5f520(void* self, void* dst)
{
    FUN_140d06e20(dst, self, 2, 2);
    FUN_140d06e20(dst, static_cast<uint8_t*>(self) + 2, 2, 2);
}
}   // namespace f4m_140f5f520

// @f4 0x140f5f570
namespace f4m_140f5f570 {
uint32_t * FUN_140f5f570(uint32_t *argument1)



{

  *argument1 = 0;

  argument1[1] = 0xff7fffff;

  *(uint64_t *)(argument1 + 2) = 0;

  *(uint64_t *)(argument1 + 4) = 0;

  *(uint64_t *)(argument1 + 6) = 0;

  *(uint64_t *)(argument1 + 8) = 0;

  *(uint64_t *)(argument1 + 10) = 0;

  *(uint64_t *)(argument1 + 0xc) = 0;

  *(uint64_t *)(argument1 + 0xe) = 0;

  *(uint64_t *)(argument1 + 0x10) = 0;

  *(uint64_t *)(argument1 + 0x12) = 0;

  *(uint64_t *)(argument1 + 0x14) = 0;

  *(uint64_t *)(argument1 + 0x18) = 0;

  *(uint64_t *)(argument1 + 0x1a) = 0;

  *(uint16_t *)(argument1 + 0x1c) = 0;

  *(uint64_t *)(argument1 + 0x16) = 0x3f800000;

  return argument1;

}
}   // namespace f4m_140f5f570

// @f4 0x140f5f5d0
namespace f4m_140f5f5d0 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }
};

extern NiPoint3 DAT_145c08da0;

// Search record built on the stack by its owner.
struct TargetRecord
{
    uint32_t id;
    float score;
    void* links[10];
    float scale;
    uint32_t flags;
    void* unk60;
    void* unk68;
    bool active;
    bool pending;
    NiPoint3 position;
    int16_t minLevel;
    int16_t maxLevel;
    uint32_t count;

    TargetRecord* FUN_140f5f5d0();
};

// Constructor body: clears the record with the lowest score, unit scale, the default position and -1000 levels.
TargetRecord* TargetRecord::FUN_140f5f5d0()
{
    id = 0;
    float* slot = &score;
    *slot = -FLT_MAX;
    for (int i = 0; i < 10; ++i)
        links[i] = 0;
    scale = 1.0f;
    flags = 0;
    unk60 = 0;
    unk68 = 0;
    active = false;
    pending = false;
    position = DAT_145c08da0;
    minLevel = -1000;
    maxLevel = -1000;
    count = 0;
    return this;
}
}   // namespace f4m_140f5f5d0

// @f4 0x140f5f710
namespace f4m_140f5f710 {
struct Object_140f5f710
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void Refresh(); // slot 5

    void FUN_140f5f710();

    uint8_t  unk08[0x18];
    uint32_t current; // 0x20
    uint32_t unk24;
    uint32_t target;  // 0x28
    uint32_t flags;   // 0x2c
};

void Object_140f5f710::FUN_140f5f710()
{
    uint32_t f;
    if (current == target || (f = flags, ((uint8_t)(f >> 2) & 1) && ((uint8_t)(f >> 3) & 1)))
    {
        flags |= 2;
        Refresh();
    }
    flags |= 1;
}
}   // namespace f4m_140f5f710

// @f4 0x140f5f7b0
namespace f4m_140f5f7b0 {
// src: PC_PDB_2019 0x140f5f7b0

// Which detection priority the collector reports.
enum DETECTION_PRIORITY
{
    DEPRIORITY_NONE = 0,
    DEPRIORITY_LOW = 1,
    DEPRIORITY_HIGH = 2
};

class ActorKnowledge;
class DetectionState;

// The per-target detection state.  Only the two values this function reads are modelled.
class DetectionState
{
public:
    virtual void Unmodelled();
    void* m_pData;              // 0x08
    void* m_pData2;             // 0x10
    uint8_t m_unk18[0x34];      // 0x18
    uint16_t usDetectionValue;  // 0x4C
    uint16_t usPendingValue;    // 0x4E
};

// A counted reference to an engine object.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* pObject) : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
    T* get() const { return m_pObject; }

private:
    T* m_pObject;
};

// The reference-counted base of the detection objects.
class NiRefObject
{
public:
    virtual void Unmodelled();
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount() { _InterlockedDecrement((long*)&m_uiRefCount); }

    uint32_t m_uiRefCount;      // 0x08
};

// What one actor knows about another one.
class ActorKnowledge : public NiRefObject
{
public:
    uint8_t m_unk10[0x18];              // 0x10
    NiPointer<DetectionState> spDetectionState;  // 0x28
};

// The array of knowledge this collector holds.  The engine's BSTArray keeps the allocator first.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    uint32_t Add(U* pObject)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != (uint32_t)-1)
        {
            T* pItem = (T*)data + index;
            if (pItem)
                new (pItem) T(pObject);
        }
        return index;
    }
};

typedef BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> ActorKnowledgeNiPtrArray;

// A listener of detection updates.
class DetectionListener
{
public:
    virtual ~DetectionListener();
    virtual void DeleteThis();
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge* apKnowledge) = 0;
    virtual void MarkDetected(void* apTarget);
    virtual void ClearDetected(void* apTarget);

    uint32_t m_uiRefCount;      // 0x08
    uint32_t m_uiUnk0C;         // 0x0C
};

// Collects what one observer knows about every actor it looks at.
class DetectionCollector : public DetectionListener
{
public:
    virtual void DetectionFinished() = 0;

protected:
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge* apKnowledge);

    ActorKnowledgeNiPtrArray KnowledgeArray;    // 0x10
    uint32_t uiCount;                           // 0x28
    uint32_t uiFlags;                           // 0x2C
};

DETECTION_PRIORITY DetectionCollector::DetectionUpdated(ActorKnowledge* apKnowledge)
{
    bool bSkip = (uiFlags >> 1) & 1;
    if (bSkip)
        return DEPRIORITY_NONE;

    KnowledgeArray.Add(apKnowledge);

    short sValue = (short)apKnowledge->spDetectionState->usDetectionValue;
    short sPending = (short)apKnowledge->spDetectionState->usPendingValue;
    if (sValue > sPending)
        sPending = sValue;
    if (sPending > 0)
        uiFlags |= 4;

    bool bUpdated = (uiFlags & 1) != 0;
    if (!bUpdated)
        return DEPRIORITY_NONE;

    if (KnowledgeArray.size != uiCount)
    {
        bool bAdd = (uiFlags >> 2) & 1;
        bool bCount = (uiFlags >> 3) & 1;
        if (!bAdd)
            return DEPRIORITY_NONE;
        if (!bCount)
            return DEPRIORITY_NONE;
    }

    uiFlags |= 2;
    DetectionFinished();

    return DEPRIORITY_NONE;
}
}   // namespace f4m_140f5f7b0

// @f4 0x140f5f880
namespace f4m_140f5f880 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
};
void FUN_140f5f880(UnknownRecord* record)
{
    ++record->unk28;
}
}   // namespace f4m_140f5f880

// @f4 0x140f5f890
namespace f4m_140f5f890 {
extern "C" void FUN_140f5ead0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d4b678;
extern "C" void* DAT_142c4cc38;
extern "C" volatile long DAT_145c08e70;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct DetectionCollector_140f5f890 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" DetectionCollector_140f5f890* FUN_140f5f890(DetectionCollector_140f5f890* self, int flags)
{
    self->vtable = &DAT_142d4b678;
    FUN_140f5ead0(&self->unk10);
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140f5f890

// @f4 0x140f5f9b0
namespace f4m_140f5f9b0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f5f9b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f5f9b0

// @f4 0x140f5fa00
namespace f4m_140f5fa00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f5fa00(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f5fa00

// @f4 0x140f5fa80
namespace f4m_140f5fa80 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
struct MemoryScope {
    explicit MemoryScope(uint32_t value) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~MemoryScope() throw() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Object_140f5fa80;
Object_140f5fa80* FUN_140f60250(void* memory) throw();
extern Object_140f5fa80* DAT_145ad4930;

void FUN_140f5fa80()
{
    Object_140f5fa80* object;
    {
        MemoryScope scope(0x56);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x50, 0, false);
        object = memory ? FUN_140f60250(memory) : 0;
    }
    DAT_145ad4930 = object;
}
}   // namespace f4m_140f5fa80

// @f4 0x140f5fb20
namespace f4m_140f5fb20 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern uint64_t DAT_145ad4930;
void FUN_140f61200(uint64_t);
void FUN_140f5ead0(uint64_t);
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_140f5fb20(void)

{
  int64_t value1;
  
  value1 = DAT_145ad4930;
  if (DAT_145ad4930 != 0) {
    FUN_140f61200((uint64_t)(DAT_145ad4930 + 0x38));
    FUN_140f61200((uint64_t)(value1 + 0x20));
    FUN_140f5ead0((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  DAT_145ad4930 = 0;
  return;
}
}   // namespace f4m_140f5fb20

// @f4 0x140f5ff40
namespace f4m_140f5ff40 {
// Reference-counted pointer to a NiRefObject.
template <class T>
class NiPointer
{
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    T* m_pObject;   // 0x0
};

namespace Detection
{
// The engine's dynamic array on the shared allocator and base; only Clear is needed here.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys every element and frees the block.
    void Clear()
    {
        if (data)
        {
            T* pItems = static_cast<T*>(data);
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            Deallocate();
            size = 0;
        }
    }
};
}

class ActorKnowledge : public NiRefObject
{
};

class DetectionState : public NiRefObject
{
};

class DetectionManager
{
public:
    void Clear();

    Detection::BSTArray<NiPointer<ActorKnowledge> > DetectionQueue;           // 0x00 (the heap of the priority queue)
    BSSpinLock DetectionQueueLock;                                            // 0x18
    Detection::BSTArray<NiPointer<DetectionState> > UpdatedDetectionStates;   // 0x20
    Detection::BSTArray<NiPointer<DetectionState> > DetectionStateCache;      // 0x38
};

// src: PC_PDB_2019 0x140f5ff40
void DetectionManager::Clear()
{
    DetectionQueue.Clear();
    UpdatedDetectionStates.Clear();
    DetectionStateCache.Clear();
}
}   // namespace f4m_140f5ff40
