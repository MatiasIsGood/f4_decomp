// src/f4staging/f4blk_140670000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x14067d040
namespace f4m_14067d040 {
void FUN_14067dbc0(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_14067d040(void* apArg1)
{
    FUN_14067dbc0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_14067d040

// @f4 0x14067d060
namespace f4m_14067d060 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct SharedState
{
    long references;
};

void FUN_14067d160(SharedState* state);

struct StatePointer
{
    SharedState* state;

    void FUN_14067d060();
};

void StatePointer::FUN_14067d060()
{
    SharedState* shared = state;
    if (shared && !_InterlockedDecrement(&shared->references))
    {
        FUN_14067d160(shared);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0f2e0(&DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_14067d060

// @f4 0x14067d120
namespace f4m_14067d120 {
typedef uint8_t SlotStorage38[0x38];
extern void FUN_14067a3d0(SlotStorage38*);

// src: REASONED invokes the per-slot cleanup in reverse order over the fixed-stride storage.
void Destroy128SlotsInReverse(SlotStorage38* slots) {
    SlotStorage38* end = slots + 128;
    for (int remaining = 127; remaining >= 0; --remaining) {
        FUN_14067a3d0(--end);
    }
}
}   // namespace f4m_14067d120

// @f4 0x14067d1f0
namespace f4m_14067d1f0 {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSFaceGenDB::TRI::QueuedHandles
extern void* DAT_142cea9a8[];
extern void* DAT_142ceaa60[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void FUN_141ca7c70(QueueBase* base) throw();
void FUN_141b6d090(LockBase* lock) throw();
void FUN_14067dbc0(HandleArray* array, bool freeMemory) throw();
void FUN_141b10fc0(ArrayBase* base) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { FUN_141ca7c70(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { FUN_141b6d090(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { FUN_141b10fc0(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { FUN_14067dbc0(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSFaceGenDB::TRI::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142cea9a8;
        LockBase::vtable = DAT_142ceaa60;
    }
    HandleArray handles;
};

void FUN_14067d1f0(QueuedHandles* self)
{
    self->~QueuedHandles();
}
}   // namespace f4m_14067d1f0

// @f4 0x14067d260
namespace f4m_14067d260 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_14067d160(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_14067d260(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_14067d160(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_14067d260

// @f4 0x14067d2e0
namespace f4m_14067d2e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_14067d160(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void** FUN_14067d2e0(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            FUN_14067d160(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_14067d2e0

// @f4 0x14067d350
namespace f4m_14067d350 {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_14067d350(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_14067d350(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_14067d350

// @f4 0x14067d390
namespace f4m_14067d390 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_14067d390(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14067d390

// @f4 0x14067d3d0
namespace f4m_14067d3d0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_14067d3d0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14067d3d0

// @f4 0x14067d410
namespace f4m_14067d410 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_14067d410(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_14067d410

// @f4 0x14067d4d0
namespace f4m_14067d4d0 {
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

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* FUN_14067cda0(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwner67d4d0
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& FUN_14067d4d0();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwner67d4d0::FUN_14067d4d0()
{
	if (!m_object.m_object) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = DAT_1438cc980.Allocate(0xd0, 0, false);
		RefObjectCountAt30* object = memory ? FUN_14067cda0(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace f4m_14067d4d0

// @f4 0x14067d5e0
namespace f4m_14067d5e0 {
extern "C" void* DAT_1458d0880;
extern "C" void FUN_140679160(void* a, void* b, void* c, void* d, float e);

struct FUN_14067d5e0_Struct {
    void* unk00;
    uint64_t unk08;
    void* unk10;
    float unk18;
};

extern "C" int FUN_14067d5e0(FUN_14067d5e0_Struct* self, void* param)
{
    if (param != nullptr) {
        float f = self->unk18;
        void* r9 = self->unk10;
        void* r8 = param;
        void* rdx = self->unk00;
        void* rcx = DAT_1458d0880;
        FUN_140679160(rcx, rdx, r8, r9, f);
    }
    return 1;
}
}   // namespace f4m_14067d5e0

// @f4 0x14067d614
namespace f4m_14067d614 {
// src: RTTI for the collection, database and notification interface.
namespace BSFaceGenDB {
    namespace TRI {
        struct DBTraits;
    }
}

namespace BSResource {
    template <class Traits> class EntryDB;

    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify();
        };
    };
}

// src: PC_PDB_2019 0x141ca7bd0
enum IO_TASK_PRIORITY : int;

// src: RTTI, layout inferred from the child list and queue operations.
// The child list keeps up to five file pointers in its inline storage.
class QueuedFile : public NiRefObject {
public:
    QueuedFile(IO_TASK_PRIORITY priority, QueuedFile* parent, bool queueing);
    virtual ~QueuedFile();

private:
    unsigned int taskState;
    IO_TASK_PRIORITY priority;
    QueuedFile* parent;
    BSSpinLock childLock;
    unsigned int childCapacity;
    union {
        QueuedFile* inlineChildren[5];
        QueuedFile** heapChildren;
    };
    unsigned int childCount;
    bool queueing;
};

static_assert(sizeof(QueuedFile) == 0x60, "QueuedFile base size");

// src: PC_PDB_2019 0x141ca8880
class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY priority, QueuedFile* parent, bool queueing);
    virtual ~BSQueuedResourceCollectionBase();
};

// src: RTTI, both base interfaces dispatch to the collection destructor.
template <class Database, int InlineCount>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    BSQueuedResourceCollection(IO_TASK_PRIORITY priority, QueuedFile* parent, bool queueing)
        : BSQueuedResourceCollectionBase(priority, parent, queueing) {}
    virtual ~BSQueuedResourceCollection();
};

// src: PC_PDB_2019 0x14067d6c0
template BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::BSQueuedResourceCollection(
    IO_TASK_PRIORITY, QueuedFile*, bool);
}   // namespace f4m_14067d614

// @f4 0x14067d620
namespace f4m_14067d620 {
namespace BSFaceGenDB {
namespace TRI {

struct QueuedHandlesPrimaryBase_14067d620 {
    virtual ~QueuedHandlesPrimaryBase_14067d620();
    char pad[0x58];
};

struct QueuedHandlesSecondaryBase_14067d620 {
    virtual ~QueuedHandlesSecondaryBase_14067d620();
};

class QueuedHandles : public QueuedHandlesPrimaryBase_14067d620, public QueuedHandlesSecondaryBase_14067d620 {
public:
    // src: RTTI 0x14067d620
    virtual ~QueuedHandles();
};

} // namespace TRI
} // namespace BSFaceGenDB

template <class T>
void InstantiateVtable_14067d620() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14067d620<BSFaceGenDB::TRI::QueuedHandles>();
}   // namespace f4m_14067d620

// @f4 0x14067d630
namespace f4m_14067d630 {
extern "C" void* DAT_142ceac30[];
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" void FUN_141ca7d50(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct HandleBlock_14067d630 {
    virtual void DeleteThis(uint32_t freeMem);
    uint8_t pad08[0x28];
    volatile long refCount;
};

// Queued resource collection (QueuedHandles of TRI of BSFaceGenDB): vtable at 0, handle block at 8.
struct QueuedCollection_14067d630 {
    void* vtbl;
    HandleBlock_14067d630* handles;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr_14067d630() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// src: reasoned name
void* QueuedCollection_14067d630::DeletingDtor(uint32_t flags)
{
    vtbl = DAT_142ceac30;
    if (handles) {
        FUN_141ca7d50(handles);
    }
    HandleBlock_14067d630* block = handles;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        block->DeleteThis(1);
    }
    if (flags & 1) {
        FUN_141b0f2e0(GetMemMgr_14067d630(), this, false);
    }
    return this;
}
}   // namespace f4m_14067d630

// @f4 0x14067d6c0
namespace f4m_14067d6c0 {
// src: PC_PDB_2019 0x14067d6c0
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::scalar deleting destructor

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState) throw();
void FUN_141b0f2e0(void* allocator, void* block, bool aligned) throw();
void FUN_14067dbc0(void* state, bool flag) throw();
void FUN_141b10fc0(void* array) throw();
void FUN_141b6d090(void* subObject) throw();
void FUN_141ca7c70(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { FUN_141ca7c70(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { FUN_141b6d090(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA, a two-slot small array of handle entries
struct HandleArray {
    ~HandleArray() throw() {
        FUN_14067dbc0(this, true);
        FUN_141b10fc0(&count);
    }
    uint64_t slot00;
    uint64_t slot08;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// src: PC_PDB_2019 BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>
struct FaceQueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~FaceQueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

// Destroys the queued face collection and, when asked, returns its memory to the heap.
FaceQueuedCollection* FUN_14067d6c0(FaceQueuedCollection* self, unsigned int flags) {
    self->~FaceQueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace f4m_14067d6c0

// @f4 0x14067d750
namespace f4m_14067d750 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142cea7f8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14067d750(void** self, uint32_t flags) {
    self[1552] = nullptr;
    self[0] = DAT_142cea7f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14067d750

// @f4 0x14067d7b0
namespace f4m_14067d7b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cea7f8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14067d7b0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cea7f8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14067d7b0

// @f4 0x14067d800
namespace f4m_14067d800 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1400eaa30(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14067d800(void* object, uint32_t flags)
{
    FUN_1400eaa30(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14067d800

// @f4 0x14067d860
namespace f4m_14067d860 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14067d160(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14067d860(void* object, uint32_t flags)
{
    FUN_14067d160(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14067d860

// @f4 0x14067d8c0
namespace f4m_14067d8c0 {
namespace BSFaceGenDB
{
    namespace TRI
    {
        struct DBTraits;
        class TriData;
    }
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy> class BSTSmartPointer
{
};

namespace BSResource
{
    struct EntryBase
    {
    };

    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class CArgs> class Entry : public EntryBase
    {
    };

    template <class EntryT> struct EntryQueue
    {
        void Push(EntryT* apEntry);

        unsigned int Lock;
        EntryT* pHead;
        EntryT** ppTail;
    };

    template <class EntryT, unsigned int BUCKETS> struct EntryBucketQueue
    {
        EntryQueue<EntryT> Buckets[BUCKETS];
        volatile unsigned int uiStep;

        void Push(EntryT* apEntry)
        {
            unsigned int s = uiStep + (BUCKETS - 1U);
            Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
        }
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* pEntry);
    };

    typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs> TriEntry;

    template <class Traits> class EntryDB
    {
    public:
        unsigned long long unk0000[0x22e0];

        EntryBucketQueue<TriEntry, 32> ReleaseQueue;
    };
}

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void Deallocate(void* apObject, bool abFlag);

    static void Free(void* apObject, bool abFlag)
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(apObject, abFlag);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitFence);
};

extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* DAT_1458d08a0;

namespace
{
    class HandleEntry
    {
    public:
        void* pUnk00;
        uint64_t name;

        void* FUN_14067d8c0(unsigned int uiFlags);
    };
}

// src: PC_PDB_2019 0x14067d8c0
void* HandleEntry::FUN_14067d8c0(unsigned int uiFlags)
{
    extern void FUN_141b41e60(void*);
    FUN_141b41e60(reinterpret_cast<uint8_t*>(this) + 8);

    BSResource::TriEntry* pResource = reinterpret_cast<BSResource::TriEntry*>(pUnk00);
    if (pResource)
    {
        BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* pDatabase = DAT_1458d08a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pResource))
        {
            pDatabase->ReleaseQueue.Push(pResource);
        }
    }

    if (uiFlags & 1)
    {
        MemoryManager::Free(this, false);
    }

    return this;
}
}   // namespace f4m_14067d8c0

// @f4 0x14067d970
namespace f4m_14067d970 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14067a3d0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14067d970(void* object, uint32_t flags)
{
    FUN_14067a3d0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14067d970

// @f4 0x14067d9d0
namespace f4m_14067d9d0 {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSFaceGenDB::TRI::QueuedHandles
extern void* DAT_142cea9a8[];
extern void* DAT_142ceaa60[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void FUN_141ca7c70(QueueBase* base) throw();
void FUN_141b6d090(LockBase* lock) throw();
void FUN_14067dbc0(HandleArray* array, bool freeMemory) throw();
void FUN_141b10fc0(ArrayBase* base) throw();

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { FUN_141ca7c70(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { FUN_141b6d090(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { FUN_141b10fc0(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { FUN_14067dbc0(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSFaceGenDB::TRI::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142cea9a8;
        LockBase::vtable = DAT_142ceaa60;
    }
    HandleArray handles;
};

// Destroys the queue and, when asked, frees its memory.
QueuedHandles* FUN_14067d9d0(QueuedHandles* self, uint32_t flags)
{
    self->~QueuedHandles();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14067d9d0

// @f4 0x14067dab0
namespace f4m_14067dab0 {
extern "C" void* FUN_14067e500(void* self);
extern "C" void FUN_14067a350(void* self, void* arg);

struct Cls_14067dab0 {
    uint8_t unk00[0x30];
    uint32_t count;
};

extern "C" uint32_t FUN_14067dab0(Cls_14067dab0* self, void* arg)
{
    void* p = FUN_14067e500(self);
    if (p != nullptr) {
        FUN_14067a350(p, arg);
    }
    return self->count - 1;
}
}   // namespace f4m_14067dab0

// @f4 0x14067daf0
namespace f4m_14067daf0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer_14067daf0(LockFreePointerRing* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_14067daf0

// @f4 0x14067dc90
namespace f4m_14067dc90 {
struct QueueElem_14067dc90;
extern void FUN_14067a3d0(QueueElem_14067dc90* elem);
struct QueueElem_14067dc90 {
    uint64_t payload[7];
    ~QueueElem_14067dc90() {
        FUN_14067a3d0(this);
    }
};

struct QueuePage_14067dc90 {
    QueueElem_14067dc90 items[128];
    QueuePage_14067dc90* next;
};

struct PagedQueue_14067dc90 {
    QueuePage_14067dc90* headPage;
    QueuePage_14067dc90** tailNextPtr;
    QueuePage_14067dc90* tailPage;
    QueuePage_14067dc90* freePages;
    QueueElem_14067dc90* writePtr;
    QueueElem_14067dc90* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_14067dc90* queue, QueuePage_14067dc90* page);

inline void PagedQueue_14067dc90::ReleaseHeadPage(bool freeMem) {
    QueuePage_14067dc90* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear object-destructed paged queue entries and optionally release page pool)
void ClearPagedQueue_14067dc90(PagedQueue_14067dc90* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_14067dc90();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 128) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_14067dc90* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_14067dc90

// @f4 0x14067ddd0
namespace f4m_14067ddd0 {
// FUN_14067ddd0: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Bucket_14067ddd0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_14067ddd0 {
    void FUN_14067ddd0();

    uint64_t         table[0x100];  // 000
    Bucket_14067ddd0 buckets[4];    // 800
};

void Object_14067ddd0::FUN_14067ddd0()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_14067ddd0

// @f4 0x14067de10
namespace f4m_14067de10 {
extern "C" void FUN_14067a3d0(void* self);
extern "C" void FUN_14067e480(void* self, uint8_t flag);

struct FUN_14067de10_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" void FUN_14067de10(FUN_14067de10_Struct* self, uint8_t flag)
{
    FUN_14067a3d0(reinterpret_cast<void*>(self->unk28));
    uint64_t limit = self->unk00 + 0x1C00;
    self->unk28 += 0x38;
    if (self->unk28 >= limit) {
        FUN_14067e480(self, flag);
    }
    --self->unk30;
}
}   // namespace f4m_14067de10

// @f4 0x14067df10
namespace f4m_14067df10 {
void FUN_14067dbc0(void*, bool);

void FUN_14067df10(void* apArg1)
{
    FUN_14067dbc0((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace f4m_14067df10

// @f4 0x14067df20
namespace f4m_14067df20 {
void FUN_14067c5c0(void* apThis, void* apOut);

void FUN_14067df20(char* apThis)
{
	char acBuffer[8];
	FUN_14067c5c0(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_14067df20

// @f4 0x14067df40
namespace f4m_14067df40 {
struct UnkTarget_14067df40
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot_14067df40
{
    UnkTarget_14067df40* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray_14067df40
{
    unsigned int capacity;  // 0x00
    UnkSlot_14067df40* heapSlots;     // 0x08

    UnkSlot_14067df40* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot_14067df40*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList_14067df40
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    int count;                // 0x78
    unsigned int unk7C;
    unsigned long long unk80;
    UnkSlotArray_14067df40 slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int head;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int FUN_14067df40(UnkSlotList_14067df40* list)
{
    unsigned int* link = &list->head;
    for (unsigned int index = list->head; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget_14067df40* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->count;
    }
    return list->count;
}
}   // namespace f4m_14067df40

// @f4 0x14067dfe0
namespace f4m_14067dfe0 {
void FUN_14067c4a0(void* apThis, int* apValue);

void FUN_14067dfe0(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	FUN_14067c4a0(apThis, &iValue);
}
}   // namespace f4m_14067dfe0
