// src/f4staging/f4blk_140670000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x14067f080
namespace f4m_14067f080 {
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);

public:
    void Deallocate(void* ptr, bool aligned);

    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

class BSNonReentrantSpinLock {
public:
    bool TryLock() {
        bool locked = (_InterlockedCompareExchange(&uiLock, 1, 0) == 0);
        if (locked) {
            _mm_mfence();
        }
        return locked;
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;
};

class NiRefObject {
public:
    void* vtbl;
    volatile long m_uiRefCount;
    uint32_t pad;
};

class BSFaceGenModelMeshData {
public:
    ~BSFaceGenModelMeshData();

    volatile long m_uiRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* p) {
        if (m_pObject != p) {
            T* old = m_pObject;
            m_pObject = p;
            if (old && _InterlockedDecrement(&old->m_uiRefCount) == 0) {
                old->~T();
                MemoryManager::GetSingleton()->Deallocate(old, false);
            }
        }
        return *this;
    }

    T* m_pObject;
};

class BSFaceGenModel : public NiRefObject {
public:
    void UnloadMeshData();

    BSTSmartPointer<BSFaceGenModelMeshData> spMeshData;
    BSNonReentrantSpinLock MeshProtect;
};

// src: PC_PDB_2019 0x14067f080
void BSFaceGenModel::UnloadMeshData() {
    if (MeshProtect.TryLock()) {
        spMeshData = 0;
        MeshProtect.Unlock();
    }
}
}   // namespace f4m_14067f080

// @f4 0x14067f4e0
namespace f4m_14067f4e0 {
// One 8-byte smart-pointer slot.
struct RefSlot {
    void* ptr;
};

// An array object whose element storage begins at offset 0x20.
struct RefSlotArray {
    char header[0x20];
    RefSlot slots[1];
};

// Assigns the smart pointer in the source slot into the destination slot.
void FUN_141b41ed0(void* destination, void* source);

// Assign element `index` of the array from the given smart-pointer slot.
void FUN_14067f4e0(RefSlotArray* self, uint32_t index, void* value)
{
    FUN_141b41ed0(&self->slots[index], value);
}
}   // namespace f4m_14067f4e0

// @f4 0x14067f500
namespace f4m_14067f500 {
extern "C" void* FUN_141b41d40(void* self, const char* str);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b41fc0(void* self, void* str);
extern "C" char DAT_142ceae80;
extern "C" char DAT_145a00ea0;

extern "C" void FUN_14067f500()
{
    char buffer[8];
    void* str = FUN_141b41d40(buffer, &DAT_142ceae80);
    FUN_141b41fc0(&DAT_145a00ea0, str);
    FUN_141b41e60(buffer);
}
}   // namespace f4m_14067f500

// @f4 0x14067f590
namespace f4m_14067f590 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d08a0;
void FUN_1400f2d90(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14067f590(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_1400f2d90(&DAT_1458d08a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14067f590

// @f4 0x14067f620
namespace f4m_14067f620 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458d08a0;

void FUN_1400ee940(DispatchSink* sink, Record* record);

bool FUN_14067f620(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400ee940(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14067f620

// @f4 0x14067f670
namespace f4m_14067f670 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14067f670(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14067f670

// @f4 0x14067f750
namespace f4m_14067f750 {
// Stand-in for the engine string type whose constructor runs first.
class BSFixedString
{
public:
    BSFixedString(const char* str);

private:
    const char* m_data;
};

// Stand-in record; the target is its constructor (no PDB name).
struct Object_14067f750
{
    BSFixedString name;     // +0x00
    unsigned int field08;   // +0x08
    unsigned char field0C;  // +0x0c
    unsigned char field0D;  // +0x0d
    unsigned char field0E;  // +0x0e

    Object_14067f750(unsigned char arg2, unsigned int arg3,
                     unsigned char arg4, unsigned char arg5,
                     const char* text);
};

// src: reasoned name (record constructor)
Object_14067f750::Object_14067f750(unsigned char arg2, unsigned int arg3,
                                   unsigned char arg4, unsigned char arg5,
                                   const char* text)
    : name(text)
{
    field08 = arg3;
    field0C = arg2;
    field0D = arg4;
    field0E = arg5;
}
}   // namespace f4m_14067f750

// @f4 0x14067f850
namespace f4m_14067f850 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_14067e8b0(RefCountedBlock* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_14067f850(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_14067e8b0(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_14067f850

// @f4 0x14067f8d0
namespace f4m_14067f8d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
    uint8_t pad20[0x400];
    unsigned char m420; // +0x420
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_141b41e60(void*);
void FUN_141b96670(void*);

void FUN_14067f8d0(Object* apArg1)
{
    void* cur = &apArg1->m420;
    int cur2 = 0x7f;
    do
    {
        auto t1 = (uint8_t*)cur;
        cur = (char*)cur - 0x8;
        FUN_141b41e60(t1 - 0x8);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    if (0 != (&apArg1->m18)[0])
    {
        Object2* value3 = (&apArg1->m18)[0];
        unsigned long count0 = _InterlockedDecrement((long*)&apArg1->m18->m8);
        if (count0 == 0)
        {
            value3->vf1();
        }
    }
    FUN_141b96670(apArg1);
}
}   // namespace f4m_14067f8d0

// @f4 0x14067f950
namespace f4m_14067f950 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_14067e8b0(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_14067f950(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_14067e8b0(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_14067f950

// @f4 0x14067f9d0
namespace f4m_14067f9d0 {
// BSFaceGenModelMeshData and its intrusive-refcount smart pointer.  // src: PDB 1.10.155
struct BSFaceGenModelMeshData {
    long uiRefCount;
};

struct BSTSmartPointer {
    BSFaceGenModelMeshData* pPtr;
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_14067e8b0(BSFaceGenModelMeshData* p);            // ~BSFaceGenModelMeshData
void FUN_141b0f2e0(unsigned char* pool, void* p, bool b);  // MemoryManager::Deallocate
void FUN_141b0f450(unsigned char* pool, unsigned* fence);  // MemoryManager::UpdateInitState

// BSTSmartPointer<BSFaceGenModelMeshData,BSTSmartPointerIntrusiveRefCount>::operator=  // src: PDB 1.10.155
BSTSmartPointer* FUN_14067f9d0(BSTSmartPointer* self, BSFaceGenModelMeshData* apRhs)
{
    BSFaceGenModelMeshData* pPtr = self->pPtr;
    if (apRhs != pPtr) {
        if (apRhs != nullptr)
            _InterlockedIncrement(&apRhs->uiRefCount);
        self->pPtr = apRhs;
        if (pPtr != nullptr && _InterlockedDecrement(&pPtr->uiRefCount) == 0) {
            FUN_14067e8b0(pPtr);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, pPtr, false);
        }
    }
    return self;
}
}   // namespace f4m_14067f9d0

// @f4 0x14067fa40
namespace f4m_14067fa40 {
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
RefCell42a* FUN_14067fa40(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_14067fa40

// @f4 0x14067fa80
namespace f4m_14067fa80 {
// addr: 0x14067fa80
// src: PC_PDB_2019 0x14067fa80
// src: public symbol name, PC_PDB_2019 0x14067fa80

// BSResource::EntryBase
struct EntryBase_14067fa80;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool FUN_141b6e100(EntryBase_14067fa80* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_14067fa80
{
    EntryBase_14067fa80* pHead;
    EntryBase_14067fa80* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void FUN_1400f0620(EntryBase_14067fa80* apEntry) throw();
};

// BSResource::EntryDB for face gen tri data
struct EntryDB_14067fa80
{
    uint8_t pad00000[0x11700];
    EntryQueue_14067fa80 queues[32];
    uint32_t uiQueueIndex;
};

extern EntryDB_14067fa80* DAT_1458d08a0;

// BSResource::RHandleType
struct RHandle_14067fa80
{
    EntryBase_14067fa80* pEntry;

    // operator=
    RHandle_14067fa80* FUN_14067fa80(RHandle_14067fa80* apRhs);
};

RHandle_14067fa80* RHandle_14067fa80::FUN_14067fa80(RHandle_14067fa80* apRhs)
{
    EntryBase_14067fa80* pNew = apRhs->pEntry;
    EntryBase_14067fa80* pOld = pEntry;
    if (pNew != pOld)
    {
        apRhs->pEntry = 0;
        pEntry = pNew;
        if (pOld)
        {
            EntryDB_14067fa80* pDB = DAT_1458d08a0;
            if (FUN_141b6e100(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 31;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~31u);
                ((EntryQueue_14067fa80*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->FUN_1400f0620(pOld);
            }
        }
    }
    return this;
}
}   // namespace f4m_14067fa80

// @f4 0x14067fb80
namespace f4m_14067fb80 {
// Forward declarations from DECLS.txt
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// Callees
void __fastcall FUN_14067e9b0(void *thisPtr);
void __fastcall FUN_141b0f450(unsigned char *cbuffer, unsigned *uiinitFence);
void __fastcall FUN_141b0f2e0(unsigned char *cbuffer, void *ptr, int bSub);

// BSFaceGenModel scalar deleting destructor // src: PDB 1.10.155
void *__fastcall FUN_14067fb80(void *thisPtr, int flags)
{
    FUN_14067e9b0(thisPtr);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace f4m_14067fb80

// @f4 0x14067fbe0
namespace f4m_14067fbe0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* __restrict m18; // +0x18
    bool pad20[0x400];
    unsigned char m420; // +0x420
};

struct Object2
{
    virtual void vf0() throw();
    virtual void* vf1() throw();
    unsigned int m8; // +0x8
};


extern int DAT_1438cce00;
extern bool DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_141b96670(void*);

void* FUN_14067fbe0(Object* apArg1, int apArg2)
{
    void* cur = &apArg1->m420;
    int32_t cur2 = 0x7f;
    do
    {
        auto t1 = (int8_t*)cur;
        auto t2 = (uint8_t*)cur;
        cur = (t1) - 0x8;
        FUN_141b41e60(t2 - 0x8);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    if ((&apArg1->m18)[0] != 0)
    {
        Object2* __restrict value4 = (&apArg1->m18)[0];
        long fc_t1 = _InterlockedDecrement ( ( long * ) & apArg1 -> m18 -> m8 ) ;
        if ( !fc_t1 ) {
            value4->vf1();
        }
    }
    FUN_141b96670(apArg1);
    if ((1 & apArg2) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14067fbe0

// @f4 0x14067fc90
namespace f4m_14067fc90 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14067e8b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14067fc90(void* object, uint32_t flags)
{
    FUN_14067e8b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14067fc90

// @f4 0x14067fd10
namespace f4m_14067fd10 {
struct NiRTTI;
extern const NiRTTI DAT_145a00e90;

class BSFaceGenModelExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenModelExtraData::GetRTTI() const
{
    return &DAT_145a00e90;
}
}   // namespace f4m_14067fd10

// @f4 0x14067fd20
namespace f4m_14067fd20 {
// FUN_14067fd20: returns the address of the part at +0x20 of the object held at +0x18.
// src: reasoned (name unknown)
struct Part_14067fd20 {
    uint64_t unk00;  // 00
};

struct Inner_14067fd20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Part_14067fd20 part;  // 20
};

struct Object_14067fd20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Inner_14067fd20* inner;  // 18

    Part_14067fd20* FUN_14067fd20();
};

Part_14067fd20* Object_14067fd20::FUN_14067fd20()
{
    return &inner->part;
}
}   // namespace f4m_14067fd20

// @f4 0x14067fd30
namespace f4m_14067fd30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_14067fd30(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14067fd30

// @f4 0x14067fd40
namespace f4m_14067fd40 {
struct InnerData
{
    uint8_t unk00[0x58];
    uint64_t value;
};

struct MiddleData
{
    uint8_t unk00[0x20];
    InnerData* innerData;
};

struct TargetStruct
{
    uint8_t unk00[0x18];
    MiddleData* middleData;
};

extern "C" uint64_t FUN_14067fd40(TargetStruct* self)
{
    if (self->middleData != nullptr)
    {
        if (self->middleData->innerData != nullptr)
        {
            return self->middleData->innerData->value;
        }
    }

    return 0;
}
}   // namespace f4m_14067fd40

// @f4 0x14067fd60
namespace f4m_14067fd60 {
struct Object;
struct Type1_18;

struct Object
{
	char pad00[0x18];
	Type1_18* p18;
};

struct Type1_18
{
	char pad00[0x20];
	unsigned __int64 u20;
};



unsigned __int64 FUN_14067fd60(Object* apThis)
{

	return apThis->p18->u20 + 0x10;
}
}   // namespace f4m_14067fd60

// @f4 0x14067fd70
namespace f4m_14067fd70 {
class MemoryManager;

struct ReferencedResourceStorage14067fd70 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_14067e8b0(ReferencedResourceStorage14067fd70* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_14067fd70(ReferencedResourceStorage14067fd70* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_14067e8b0(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_14067fd70

// @f4 0x14067fe20
namespace f4m_14067fe20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14067fe20(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14067fe20

// @f4 0x14067fe70
namespace f4m_14067fe70 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14067fe70(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14067fe70

// @f4 0x14067fec0
namespace f4m_14067fec0 {
class BSFixedString;
template <class T> class NiPointer;

class BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lockState;

public:
    BSReadWriteLock();
};

template <class Key, class Value> struct BSTScatterTableEntry;
template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* terminator;

protected:
    explicit BSTScatterTableKernel(const Entry* endEntry)
        : size(0), freeCount(0), lastFree(0), terminator(endEntry) {}
};

template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;

protected:
    explicit BSTDefaultScatterTable(const Entry* endEntry)
        : BSTScatterTableKernel<Key, Value>(endEntry), entries(nullptr) {}
};

template <class Key, class Value, template <class, class> class Table> class BSTHashMap
    : BSTHashMapTraits<Key, Value>, Table<Key, Value> {
public:
    explicit BSTHashMap(const BSTScatterTableEntry<Key, Value>* endEntry) : Table<Key, Value>(endEntry) {}
};

class BSFaceGenModelMap {
public:
    class Entry;
    BSFaceGenModelMap();

private:
    BSTHashMap<BSFixedString, NiPointer<Entry>, BSTDefaultScatterTable> Map;
    BSReadWriteLock Lock;
    bool bHasFaceGenData;
};

extern "C" const BSTScatterTableEntry<BSFixedString, NiPointer<BSFaceGenModelMap::Entry>> DAT_1437340b0;

// src: PC_PDB_2019 0x14067fec0
BSFaceGenModelMap::BSFaceGenModelMap()
    : Map(&DAT_1437340b0), Lock(BSReadWriteLock()), bHasFaceGenData(false)
{
    static_assert(offsetof(BSFaceGenModelMap, Lock) == 0x30, "FaceGen map lock layout");
    static_assert(offsetof(BSFaceGenModelMap, bHasFaceGenData) == 0x38, "FaceGen data flag layout");
}
}   // namespace f4m_14067fec0

// @f4 0x14067ff00
namespace f4m_14067ff00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140681300(void*);

void FUN_14067ff00(Object* apArg1)
{
    FUN_140681300(&apArg1->m8);
}
}   // namespace f4m_14067ff00
