// src/f4staging/f4blk_140d10000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include "TESObjectREFR.h"
#include "BSTArray.h"

// @f4 0x140d12010
namespace f4m_140d12010 {
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long uiRefCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class TESObjectREFR
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRef;
};

struct ObjectRefHandle
{
    uint32_t handle;

    ObjectRefHandle() {}
    ObjectRefHandle(uint32_t value) : handle(value) {}
    ObjectRefHandle(const ObjectRefHandle& other) : handle(other.handle) {}

    bool operator!=(const ObjectRefHandle& other) const
    {
        return handle != other.handle;
    }
};

struct ASpaceRefData
{
    ObjectRefHandle handle;
    uint32_t extra;
};

struct SpaceRefStack
{
    uint32_t capacity;
    uint32_t pad04;
    union
    {
        ASpaceRefData* heapData;
        char inlineStorage[64];
    };
    uint32_t size;

    ASpaceRefData* Data()
    {
        return (capacity & 0x80000000u)
            ? reinterpret_cast<ASpaceRefData*>(inlineStorage)
            : heapData;
    }
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* ptr;
};

struct RemoveLambda
{
};

extern SpaceRefStack DAT_14378a750;
extern ObjectRefHandle DAT_1438cce04;
extern BSSpinLock DAT_145a73a60;

bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& out);
void FUN_140d12f40(SpaceRefStack* stack, RemoveLambda& pred, unsigned int flag);

namespace TESAudio
{
    void EnterAcousticSpaceBound(TESObjectREFR& ref);
}

namespace BGSAcousticSpaceListener
{
    // src: PC_PDB_2019 0x140d12010
    void Update()
    {
        DAT_145a73a60.Lock();

        const ObjectRefHandle* oldTop;
        ObjectRefHandle topCopy;
        ObjectRefHandle emptyCopy;
        if (DAT_14378a750.size)
        {
            topCopy = DAT_14378a750.Data()[DAT_14378a750.size - 1].handle;
            oldTop = &topCopy;
        }
        else
        {
            emptyCopy = DAT_1438cce04;
            oldTop = &emptyCopy;
        }

        RemoveLambda pred;
        FUN_140d12f40(&DAT_14378a750, pred, 0);

        ObjectRefHandle hnewTopRef(DAT_14378a750.size
            ? ObjectRefHandle(DAT_14378a750.Data()[DAT_14378a750.size - 1].handle)
            : ObjectRefHandle(DAT_1438cce04));

        if (*oldTop != hnewTopRef && hnewTopRef != DAT_1438cce04)
        {
            SmartPtr_14000ac90 spref = { 0 };
            ResolveHandle_14000ac90(&hnewTopRef.handle, spref);
            TESObjectREFR* ref = spref.ptr;
            if (ref)
            {
                TESAudio::EnterAcousticSpaceBound(*ref);
                ref->handleRef.DecRefCount();
            }
        }

        DAT_145a73a60.Unlock();
    }
}
}   // namespace f4m_140d12010

// @f4 0x140d12150
namespace f4m_140d12150 {
void FUN_1400244d0(void* lock, const char* id);

extern unsigned char DAT_14378a700;
extern int DAT_145a73a60;
extern long DAT_145a73a64;

void FUN_140d12150(uint8_t value)
{
    FUN_1400244d0(&DAT_145a73a60, 0);
    DAT_14378a700 = value;
    int count = DAT_145a73a64;
    int remaining = count - 1;
    if (remaining == 0)
    {
        DAT_145a73a60 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a73a64, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_145a73a64);
    }
}
}   // namespace f4m_140d12150

// @f4 0x140d121b0
namespace f4m_140d121b0 {
// src: PC_PDB_2019 0x140d121b0

class hknpBSWorld {};
struct hknpBodyId {
    uint32_t m_id;
};

namespace TESHavokUtilities {
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& a_world, hknpBodyId a_bodyId);
}

struct GlobalMgr_140d121b0 {
    uint8_t m_unk00[0x148];
    uint32_t m_val148;
};

extern GlobalMgr_140d121b0* DAT_1458ceb28;
extern BSSpinLock DAT_145a73a60;

extern "C" void __fastcall FUN_140d12950(TESObjectREFR* a_ref);
extern "C" void __fastcall FUN_140d12a20(TESObjectREFR* a_ref);

struct Event_140d121b0 {
    uint8_t m_unk00[0x08];
    hknpBodyId m_bodies[2];
    uint8_t m_unk10;
    uint8_t m_state;
};

class Host_140d121b0 {
public:
    void Handle_140d121b0(const Event_140d121b0* a_event);

    hknpBSWorld* m_world;
    uint8_t m_unk08[0x20 - 0x08];
    uint32_t m_idx;
};

void Host_140d121b0::Handle_140d121b0(const Event_140d121b0* a_event) {
    uint8_t state = a_event->m_state;
    if (state == 0) {
        uint32_t idx = m_idx;
        if (a_event->m_bodies[1 - idx].m_id == DAT_1458ceb28->m_val148) {
            TESObjectREFR* ref = TESHavokUtilities::FindBodyIdRef(*m_world, a_event->m_bodies[idx]);
            if (ref) {
                DAT_145a73a60.Lock();
                FUN_140d12950(ref);
                DAT_145a73a60.Unlock();
            }
        }
    } else if (state == 1) {
        uint32_t idx = m_idx;
        if (a_event->m_bodies[1 - idx].m_id == DAT_1458ceb28->m_val148) {
            TESObjectREFR* ref = TESHavokUtilities::FindBodyIdRef(*m_world, a_event->m_bodies[idx]);
            if (ref) {
                DAT_145a73a60.Lock();
                FUN_140d12a20(ref);
                DAT_145a73a60.Unlock();
            }
        }
    }
}
}   // namespace f4m_140d121b0

// @f4 0x140d122a0
namespace f4m_140d122a0 {
template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class TESObjectREFR
{
public:
	BSPointerHandle<TESObjectREFR> GetHandle();
};


// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore
{
public:
	void* QBuffer() { return uiUsingInternalBuffer ? &pBuffer : pBuffer; }

	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

	union
	{
		BSTSmallArrayHeapAllocatorCore Core;
		char cStorage[N + sizeof(uint64_t)];
	} ExtendedBuffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* QData() { return static_cast<T*>(Allocator::QBuffer()); }
	T& operator[](unsigned int i) { return QData()[i]; }
	void Clear()
	{
		if (QData())
			size = 0;
	}
	void RemoveAt(unsigned int auiIndex)
	{
		if (size == 1)
			Clear();
		else
		{
			unsigned int uiCount = size - auiIndex - 1;
			T* pData = QData();
			MoveItems(pData, auiIndex, auiIndex + 1, uiCount, sizeof(T));
			--size;
		}
	}

};

namespace
{
	struct ASpaceRefData
	{
		BSPointerHandle<TESObjectREFR> hRef;
		char cState;
	};
}

// BSTSmallArray<`anonymous namespace'::ASpaceRefData,64> SpaceStack
typedef BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64> > ASpaceRefDataArray;
extern ASpaceRefDataArray DAT_14378a750;

namespace BGSAcousticSpaceListener
{
	// src: PC_PDB_2019 0x140d122a0
	void Evict(TESObjectREFR& arRef)
	{
		BSPointerHandle<TESObjectREFR> href = arRef.GetHandle();
		unsigned int uiIndex = (unsigned int)-1;
		const unsigned int uiSize = DAT_14378a750.size;
		for (unsigned int i = 0; i < uiSize && uiIndex == (unsigned int)-1; ++i)
		{
			if (DAT_14378a750[i].hRef == href)
				uiIndex = i;
		}
		if (uiIndex != (unsigned int)-1)
			DAT_14378a750.RemoveAt(uiIndex);
	}
}
}   // namespace f4m_140d122a0

// @f4 0x140d12390
namespace f4m_140d12390 {
extern "C" void FUN_1400244d0(void* lock, int flag);
extern "C" void FUN_141b11be0(void* self);
extern "C" volatile long DAT_145a73a60;
extern "C" volatile long DAT_145a73a64;
extern "C" uint32_t DAT_14378a750;
extern "C" void* DAT_14378a758;
extern "C" uint32_t DAT_14378a798;

extern "C" void FUN_140d12390()
{
    FUN_1400244d0(const_cast<long*>(&DAT_145a73a60), 0);
    if ((DAT_14378a750 & 0x80000000U) != 0 || DAT_14378a758 != nullptr) {
        FUN_141b11be0(&DAT_14378a750);
        DAT_14378a798 = 0;
    }
    long eax = DAT_145a73a64;
    long ecx = eax - 1;
    if (ecx == 0) {
        DAT_145a73a60 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a73a64, 0, eax);
    } else {
        _InterlockedDecrement(&DAT_145a73a64);
    }
}
}   // namespace f4m_140d12390

// @f4 0x140d12950
namespace f4m_140d12950 {
// src: PC_PDB_2019 0x140d12950

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class TESObjectREFR
{
public:
	BSPointerHandle<TESObjectREFR> GetHandle();
};

namespace TESAudio
{
	void EnterAcousticSpaceBound(TESObjectREFR& arRef);
}

// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore
{
public:
	void* QBuffer() { return uiUsingInternalBuffer ? &pBuffer : pBuffer; }

	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

	union
	{
		BSTSmallArrayHeapAllocatorCore Core;
		char cStorage[N + sizeof(uint64_t)];
	} ExtendedBuffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* QData() { return static_cast<T*>(Allocator::QBuffer()); }
	T& operator[](unsigned int i) { return QData()[i]; }

};

namespace
{
	struct ASpaceRefData
	{
		BSPointerHandle<TESObjectREFR> hRef;
		char cState;
	};
}

// BSTSmallArray<`anonymous namespace'::ASpaceRefData,64> SpaceStack
typedef BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64> > ASpaceRefDataArray;
extern ASpaceRefDataArray DAT_14378a750;

// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::Add<BSPointerHandle<TESObjectREFR> >
unsigned int FUN_140d12eb0(ASpaceRefDataArray* apArray, BSPointerHandle<TESObjectREFR> aP0);

namespace
{
	// src: PC_PDB_2019 0x140d12950
	void HandleBoundEnter(TESObjectREFR& arRef)
	{
		BSPointerHandle<TESObjectREFR> href = arRef.GetHandle();
		unsigned int uiIndex = (unsigned int)-1;
		const unsigned int uiSize = DAT_14378a750.size;
		for (unsigned int i = 0; i < uiSize && uiIndex == (unsigned int)-1; ++i)
		{
			if (DAT_14378a750[i].hRef == href)
				uiIndex = i;
		}
		if (uiIndex != (unsigned int)-1)
		{
			DAT_14378a750[uiIndex].cState = -1;
		}
		else
		{
			FUN_140d12eb0(&DAT_14378a750, href);
			TESAudio::EnterAcousticSpaceBound(arRef);
		}
	}
}

void (*FUN_140d12950_ref)(TESObjectREFR&) = &HandleBoundEnter;
}   // namespace f4m_140d12950

// @f4 0x140d12a20
namespace f4m_140d12a20 {
// addr: 0x140d12a20
// src: public symbol (anonymous namespace)::HandleBoundExit, PC_PDB_2019 0x140d12a20

struct TESObjectREFR;
struct ObjectRefHandle_140d12a20 { uint32_t value; };

extern void FUN_140411410(TESObjectREFR* arRef, ObjectRefHandle_140d12a20* out);
extern void FUN_140c8d6e0(TESObjectREFR& arRef);

struct BoundEntry_140d12a20 {
    uint32_t handle;  // +0x00
    uint8_t state;    // +0x04
};

// BSTSmallArray<BoundEntry, 8>
struct BoundArray_140d12a20 {
    uint32_t capacity;  // +0x00, top bit set when the inline buffer is in use
    uint32_t pad04;
    union {
        BoundEntry_140d12a20* heap;
        BoundEntry_140d12a20 local[8];
    };                  // +0x08
    BSTArrayBase base;  // +0x48
};

extern BoundArray_140d12a20 DAT_14378a750;
extern bool DAT_14378a700;

void FUN_140d12a20(TESObjectREFR& arRef)
{
    ObjectRefHandle_140d12a20 href;
    FUN_140411410(&arRef, &href);

    uint32_t iIndex = (uint32_t)-1;
    uint32_t uiSize = DAT_14378a750.base.size;
    for (int32_t i = 0; (uint32_t)i < uiSize && iIndex == (uint32_t)-1; ++i) {
        if (((DAT_14378a750.capacity & 0x80000000u) ? &DAT_14378a750.local[0] : DAT_14378a750.heap)[i].handle == href.value)
            iIndex = i;
    }
    uint32_t uiIndex = iIndex;
    if (uiIndex == (uint32_t)-1)
        return;

    if (DAT_14378a700) {
        ((DAT_14378a750.capacity & 0x80000000u) ? &DAT_14378a750.local[0] : DAT_14378a750.heap)[uiIndex].state = 10;
        return;
    }

    if (DAT_14378a750.base.size == 1) {
        if (((DAT_14378a750.capacity & 0x80000000u) ? &DAT_14378a750.local[0] : DAT_14378a750.heap))
            DAT_14378a750.base.size = 0;
    } else {
        uint32_t uiMove = DAT_14378a750.base.size - uiIndex - 1;
        DAT_14378a750.base.MoveItems(((DAT_14378a750.capacity & 0x80000000u) ? &DAT_14378a750.local[0] : DAT_14378a750.heap), uiIndex, uiIndex + 1, uiMove, sizeof(BoundEntry_140d12a20));
        --DAT_14378a750.base.size;
    }
    FUN_140c8d6e0(arRef);
}
}   // namespace f4m_140d12a20

// @f4 0x140d12b70
namespace f4m_140d12b70 {
struct HandleRefObject_140d12b70
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct TESObjectREFR_140d12b70
{
    char pad00[0x20];
    HandleRefObject_140d12b70 handleRefObject;   // 0x20
};

struct SmartPtr_14000ac90
{
    TESObjectREFR_140d12b70* ptr;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
void FUN_140c8d6e0(TESObjectREFR_140d12b70* refr);

struct Entry_140d12b70
{
    uint32_t handle;                  // 0x00
    uint8_t remaining;                // 0x04

    bool Countdown()
    {
        bool result = false;
        if (remaining != 0xff)
        {
            --remaining;
            result = remaining == 0;
        }
        return result;
    }
};

// lambda in BGSAcousticSpaceListener.cpp (PC_PDB_2019 0x140d12b70: params arData, arRemove)
int FUN_140d12b70(void* self, Entry_140d12b70* entry, bool* fired)
{
    if (entry->Countdown())
    {
        *fired = true;
        uint32_t handle = entry->handle;
        SmartPtr_14000ac90 sp;
        sp.ptr = 0;
        ResolveHandle_14000ac90(&handle, sp);
        TESObjectREFR_140d12b70* refr = sp.ptr;
        if (refr)
        {
            FUN_140c8d6e0(refr);
            HandleRefObject_140d12b70* o = &refr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
    return 1;
}
}   // namespace f4m_140d12b70

// @f4 0x140d12c40
namespace f4m_140d12c40 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d12c40(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d12c40

// @f4 0x140d12cc0
namespace f4m_140d12cc0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d12cc0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d12cc0

// @f4 0x140d12d90
namespace f4m_140d12d90 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d12d90 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d12d90 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d12d90* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140d12d90* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140d12d90(void* context, Entry140d12d90** item)
{
    EntryManager140d12d90* manager = DAT_1438ccfd0;
    Entry140d12d90* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d12d90

// @f4 0x140d12de0
namespace f4m_140d12de0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d12de0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d12de0

// @f4 0x140d12e60
namespace f4m_140d12e60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d12e60(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d12e60

// @f4 0x140d12e80
namespace f4m_140d12e80 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d12e80(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d12e80

// @f4 0x140d12eb0
namespace f4m_140d12eb0 {
// addr: 0x140d12eb0
// src: RTTI

template <uint32_t N>
class BSTSmallArrayHeapAllocator;

struct Handle_140d12eb0 { uint32_t v; };

struct ASpaceRefData_140d12eb0 {
    Handle_140d12eb0 handle;
    uint8_t flag;
};

struct Arr_140d12eb0 {
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad;
    union {
        void* heap;
        char buf[64];
    };
    BSTArrayBase base;
};

uint32_t FUN_140d12eb0(Arr_140d12eb0* self, const Handle_140d12eb0* handle)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64> > functor(
        reinterpret_cast<BSTSmallArrayHeapAllocator<64>*>(self));
    uint32_t index = self->base.AddUninitialized(functor, self->capacity, 8);
    if (index != 0xffffffff) {
        Handle_140d12eb0 h = *handle;
        ASpaceRefData_140d12eb0* items = self->local ? (ASpaceRefData_140d12eb0*)self->buf : (ASpaceRefData_140d12eb0*)self->heap;
        ASpaceRefData_140d12eb0* e = items + index;
        if (e) {
            e->handle = h;
            e->flag = 0xff;
        }
    }
    return index;
}
}   // namespace f4m_140d12eb0

// @f4 0x140d12f40
namespace f4m_140d12f40 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct TESObjectREFR {
  char form[0x20];
  BSHandleRefObject handleRef;
  void FUN_140c8d6e0();
};

extern bool FUN_14000ac90(const unsigned &handle, TESObjectREFR *&reference);

struct TimedHandle {
  unsigned handle;
  unsigned char remaining;
  bool tick() {
    if (remaining == 0xff)
      return false;
    return --remaining == 0;
  }
};

struct HandleList;
struct HandleIterator {
  TimedHandle *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    TimedHandle *heap;
    TimedHandle stored[8];
  };
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : (list.local ? list.stored : list.heap) + index;
}

enum VisitAction { Stop, Continue };

struct ExpirationVisitor {
  VisitAction operator()(TimedHandle &entry, bool &remove) const {
    remove = entry.tick();
    if (!remove)
      return Continue;
    unsigned handle = entry.handle;
    TESObjectREFR *resolved = 0;
    FUN_14000ac90(handle, resolved);
    TESObjectREFR *reference = resolved;
    if (reference) {
      reference->FUN_140c8d6e0();
      reference->handleRef.release();
    }
    return Continue;
  }
};

// src: small-array visitor and reference-handle expiration callback
void FUN_140d12f40(HandleList &list, const ExpirationVisitor &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(
            it.entry - (list.local ? list.stored : list.heap));
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.local ? list.stored : list.heap, index,
                             source, moved, sizeof(TimedHandle));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(
            it.entry - (list.local ? list.stored : list.heap));
        if (list.count.size == 1) {
          if (list.local ? list.stored : list.heap)
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.local ? list.stored : list.heap, index,
                               index + 1, remaining, sizeof(TimedHandle));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_140d12f40
