// src/f4staging/f4blk_140120000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <functional>
#include "BSSpinLock.h"

// @f4 0x140125010
namespace f4m_140125010 {
struct FUN_140125010_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct FUN_140125010_Object {
    FUN_140125010_Array first;
    FUN_140125010_Array second;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destructor: tears down the second array and then the first.
void FUN_140125010(FUN_140125010_Object* object)
{
    if (object->second.allocator.data) {
        object->second.allocator.Deallocate();
        object->second.base.size = 0;
    }
    FUN_141b10fc0(&object->second.base);
    FUN_141b11250(&object->second.allocator);
    if (object->first.allocator.data) {
        object->first.allocator.Deallocate();
        object->first.base.size = 0;
    }
    FUN_141b10fc0(&object->first.base);
    FUN_141b11250(&object->first.allocator);
}
}   // namespace f4m_140125010

// @f4 0x140125080
namespace f4m_140125080 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_140125080(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_140125080

// @f4 0x1401250f0
namespace f4m_1401250f0 {
extern "C" void FUN_141b41ed0(void* self);
extern "C" void FUN_140125260(void* self, void* other);

extern "C" void* FUN_1401250f0(void* self, void* other)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* src = reinterpret_cast<uint8_t*>(other);
    FUN_141b41ed0(self);
    FUN_140125260(dst + 8, src + 8);
    *reinterpret_cast<uint64_t*>(dst + 0x10) = *reinterpret_cast<uint64_t*>(src + 0x10);
    return self;
}
}   // namespace f4m_1401250f0

// @f4 0x140125130
namespace f4m_140125130 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_140080790(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_140125130(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_140080790(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_140125130

// @f4 0x1401251b0
namespace f4m_1401251b0 {
struct RefCountedObject {
    long referenceCount;
};

struct RefCountedObjectPtr {
    RefCountedObject* object;
};

struct ObjectAllocator;
extern ObjectAllocator DAT_1438cc980;
extern int32_t DAT_1438cce00;

extern void FUN_140080790(RefCountedObject* object);
extern void FUN_141b0f450(ObjectAllocator* allocator, int32_t* initializationState);
extern void FUN_141b0f2e0(ObjectAllocator* allocator, RefCountedObject* object, unsigned int flags);

RefCountedObjectPtr* FUN_1401251b0(RefCountedObjectPtr* pointer, RefCountedObject* replacement)
{
    RefCountedObject* previous = pointer->object;
    if (replacement != previous) {
        if (replacement) {
            _InterlockedIncrement(&replacement->referenceCount);
        }
        pointer->object = replacement;

        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            FUN_140080790(previous);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
        }
    }

    return pointer;
}
}   // namespace f4m_1401251b0

// @f4 0x140125220
namespace f4m_140125220 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted140125220 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer140125220 {
    RefCounted140125220* object;

    SmartPointer140125220* FUN_140125220(const SmartPointer140125220& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer140125220* SmartPointer140125220::FUN_140125220(const SmartPointer140125220& other)
{
    RefCounted140125220* newObject = other.object;
    RefCounted140125220* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_140125220

// @f4 0x140125260
namespace f4m_140125260 {
namespace BSResource {
    class Stream {
    public:
        virtual ~Stream();
        unsigned totalSize;
        long flags;

        void IncRef() {
            long observed = flags;
            long previous;
            do {
                previous = observed;
                observed = _InterlockedCompareExchange(&flags, previous + 0x1000, previous);
            } while (observed != previous);
        }

        void DecRef() {
            long observed = flags;
            long previous;
            long updated;
            do {
                previous = observed;
                updated = previous - 0x1000;
                observed = _InterlockedCompareExchange(&flags, updated, previous);
            } while (observed != previous);
            if ((updated & 0xfffff000u) == 0)
                delete this;
        }
    };
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy>
class BSTSmartPointer {
    T* pPtr;
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs);
};

template<class T, class Policy>
// src: PC_PDB_2019 0x140125260
const BSTSmartPointer<T, Policy>& BSTSmartPointer<T, Policy>::operator=(const BSTSmartPointer& aRhs)
{
    T* incoming = aRhs.pPtr;
    T* outgoing = pPtr;
    if (incoming != outgoing) {
        if (incoming)
            incoming->IncRef();
        pPtr = incoming;
        if (outgoing)
            outgoing->DecRef();
    }
    return *this;
}

template class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>;
}   // namespace f4m_140125260

// @f4 0x1401252d0
namespace f4m_1401252d0 {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* FUN_1401252d0(RefObject* rhs);
};

PtrHolder* PtrHolder::FUN_1401252d0(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace f4m_1401252d0

// @f4 0x140125320
namespace f4m_140125320 {
// src: PC_PDB_2019 0x140125320

class NiTexture;
template <class T> class NiPointer { public: T* m_pObject; };
namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<NiPointer<NiTexture>, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[8800];
    EntryBucketQueue<EntryType, 64> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {

template <>
RHandleType<
    Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    EntryDB<BSTextureDB::DBTraits>
>& RHandleType<
    Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    EntryDB<BSTextureDB::DBTraits>
>::operator=(Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BSTextureDB::DBTraits>* db = DAT_1458d0800;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_140125320

// @f4 0x1401253a0
namespace f4m_1401253a0 {
extern "C" void FUN_141b50370(void* ptr);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct FUN_1401253a0_Struct {
    void* ptr;
};

extern "C" FUN_1401253a0_Struct* FUN_1401253a0(FUN_1401253a0_Struct* self)
{
    void* ptr = self->ptr;
    if (ptr != nullptr) {
        FUN_141b50370(ptr);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
        self->ptr = nullptr;
    }
    return self;
}
}   // namespace f4m_1401253a0

// @f4 0x140125840
namespace f4m_140125840 {
struct Interface
{
    virtual void unknown000(int value) = 0;
};

int FUN_140125840(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140125840

// @f4 0x1401258d0
namespace f4m_1401258d0 {
struct FuncBase {
    virtual void Copy() = 0;
    virtual void Move() = 0;
    virtual void DoCall(const char*& arFirst, const char*& arSecond) = 0;
};

struct FuncClass {
    uint8_t ucStorage[0x18];
    FuncBase* pImpl;

    void FUN_1401258d0(const char* apFirst, const char* apSecond) const;
};

void FuncClass::FUN_1401258d0(const char* apFirst, const char* apSecond) const {
    if (!pImpl) {
        std::_Xbad_function_call();
    }
    pImpl->DoCall(apFirst, apSecond);
}
}   // namespace f4m_1401258d0

// @f4 0x140125910
namespace f4m_140125910 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b50370(void* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void FUN_140125910(void* unused, void* object)
{
    if (object == nullptr)
        return;

    FUN_141b50370(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_140125910

// @f4 0x140125960
namespace f4m_140125960 {
void FUN_140125260(void *object, void *value);

bool FUN_140125960(void *object, void *, void *value) {
  FUN_140125260(*reinterpret_cast<void **>(object), value);
  return true;
}
}   // namespace f4m_140125960

// @f4 0x140125980
namespace f4m_140125980 {
// addr: 0x140125980
// src: reasoned; PC_PDB_2019 0x140125980 (BarterFindFunctor::operator())

struct TESBoundObject_140125980;

struct ObjectRefHandle_140125980 {
    uint32_t iBits;
    bool operator==(const ObjectRefHandle_140125980& rhs) const { return iBits == rhs.iBits; }
};

// null handle value
extern uint32_t DAT_1438cce04;

struct ExtraDataList_140125980 {
    // ExtraDataList::GetOriginalReference
    ObjectRefHandle_140125980 FUN_14008acc0() const;
};

struct TESObjectREFR_140125980 {
    uint8_t pad00[0xe0];
    TESBoundObject_140125980* objectReference;
    // TESObjectREFR::GetHandle
    ObjectRefHandle_140125980 FUN_140411410();
};

enum ForEachResult_140125980 {
    kStop_140125980 = 0,
    kContinue_140125980 = 1
};

struct Stack_140125980 {
    uint8_t pad00[0x10];
    Stack_140125980* nextStack;
    ExtraDataList_140125980* extra;
};

struct BGSInventoryItem_140125980 {
    TESBoundObject_140125980* object;
    Stack_140125980* stackData;
};

struct BarterFindFunctor_140125980 {
    TESObjectREFR_140125980& rRef;
    bool bFound;
    ObjectRefHandle_140125980 hOriginal;

    bool Matches(Stack_140125980* pStack)
    {
        while (pStack) {
            hOriginal = pStack->extra->FUN_14008acc0();
            pStack = pStack->nextStack;
            if (hOriginal.iBits == DAT_1438cce04) continue;
            break;
        }
        ObjectRefHandle_140125980 hCopy = hOriginal;
        return hCopy == rRef.FUN_140411410();
    }
    ForEachResult_140125980 FUN_140125980(const BGSInventoryItem_140125980& arItem);
};

ForEachResult_140125980 BarterFindFunctor_140125980::FUN_140125980(const BGSInventoryItem_140125980& arItem)
{
    bFound = arItem.object == rRef.objectReference && Matches(arItem.stackData);
    return bFound ? kStop_140125980 : kContinue_140125980;
}
}   // namespace f4m_140125980

// @f4 0x140125a10
namespace f4m_140125a10 {
extern const uint32_t *FUN_14008acc0(void *object, uint32_t *handle);
extern uint32_t DAT_1438cce04;

// src: reasoned capture of a resolved handle and test for the invalid sentinel.
uint32_t StoreResolvedObjectHandle(void *capture, void *object) {
  uint32_t handle;
  uint32_t value = *FUN_14008acc0(object, &handle);
  *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(capture) + 0xC) = value;
  return value == DAT_1438cce04;
}
}   // namespace f4m_140125a10

// @f4 0x140125a40
namespace f4m_140125a40 {
extern void* DAT_1458cf080;
void FUN_14010e850(void*);

int FUN_140125a40()
{
    FUN_14010e850(DAT_1458cf080);
    return 1;
}
}   // namespace f4m_140125a40

// @f4 0x140125a60
namespace f4m_140125a60 {
void FUN_140152bc0(void*, void*);

int FUN_140125a60(void* apArg1, void* apArg2)
{
    FUN_140152bc0(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_140125a60

// @f4 0x140125a80
namespace f4m_140125a80 {
void FUN_1403b8210(void*, void*);

int FUN_140125a80(void* apArg1, void* apArg2)
{
    FUN_1403b8210(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_140125a80

// @f4 0x140125aa0
namespace f4m_140125aa0 {
void FUN_1403b8330(void*, void*);

int FUN_140125aa0(void* apArg1, void* apArg2)
{
    FUN_1403b8330(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_140125aa0

// @f4 0x140125ac0
namespace f4m_140125ac0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_14012b960(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140125ac0 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140125ac0* FUN_140125ac0(int flags);
};

Cls140125ac0* Cls140125ac0::FUN_140125ac0(int flags)
{
    FUN_14012b960(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140125ac0

// @f4 0x140125b20
namespace f4m_140125b20 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c57290;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140125b20(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c57290;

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
}   // namespace f4m_140125b20

// @f4 0x140125b70
namespace f4m_140125b70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c56458;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140125b70(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c56458;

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
}   // namespace f4m_140125b70

// @f4 0x140125bc0
namespace f4m_140125bc0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c56428;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140125bc0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c56428;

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
}   // namespace f4m_140125bc0

// @f4 0x140125c10
namespace f4m_140125c10 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, TESForm*>: one slot of the hash table.
struct UintTESFormEntry {
    uint32_t key;
    void* value;
    UintTESFormEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintTESFormEntry* FUN_140125c10(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintTESFormEntry* UintTESFormEntry::FUN_140125c10(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140125c10

// @f4 0x140125c60
namespace f4m_140125c60 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, bool>: one slot of the hash table.
struct UintBoolEntry {
    uint32_t key;
    bool value;
    UintBoolEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBoolEntry* FUN_140125c60(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBoolEntry* UintBoolEntry::FUN_140125c60(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140125c60

// @f4 0x140125cb0
namespace f4m_140125cb0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, char*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* FUN_140125cb0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry::FUN_140125cb0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140125cb0

// @f4 0x140125db0
namespace f4m_140125db0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<unsigned___int64, BGSRelationship*>: one slot of the hash table.
struct Unsigned___int64BGSRelationshipEntry {
    uint64_t key;
    void* value;
    Unsigned___int64BGSRelationshipEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    Unsigned___int64BGSRelationshipEntry* FUN_140125db0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
Unsigned___int64BGSRelationshipEntry* Unsigned___int64BGSRelationshipEntry::FUN_140125db0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140125db0

// @f4 0x140125e00
namespace f4m_140125e00 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Object with an intrusive reference count at 0x30 and a virtual destructor.
class SharedObject
{
public:
    virtual ~SharedObject();

    uint8_t unk08[0x28];
    volatile long refCount;  // 0x30
};

// Heap-allocated holder of one counted reference.
struct SharedHandle
{
    SharedObject* object;

    ~SharedHandle()
    {
        SharedObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    SharedHandle* FUN_140125e00(uint32_t flags);
};

// Deleting destructor: drops the reference and frees the holder when asked to.
SharedHandle* SharedHandle::FUN_140125e00(uint32_t flags)
{
    this->~SharedHandle();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140125e00

// @f4 0x140125e70
namespace f4m_140125e70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c564a8[];
void FUN_141b3d920(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140125e70(void** self, uint32_t flags) {
    self[0] = DAT_142c564a8;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140125e70

// @f4 0x140125ee0
namespace f4m_140125ee0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142c56488[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

class TESObjectCELL;
void FUN_141b3d920(void* storage);

struct CellArray
{
    const void* const* dispatchTable;
    TESObjectCELL** cells;
};

CellArray* FUN_140125ee0(CellArray* object, uint32_t deletionFlags)
{
    object->dispatchTable = DAT_142c56488;
    FUN_141b3d920(object->cells);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140125ee0

// @f4 0x140125f50
namespace f4m_140125f50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c564a8[];
void FUN_141b3d920(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140125f50(void** self, uint32_t flags) {
    self[0] = DAT_142c564a8;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140125f50

// @f4 0x140125fc0
namespace f4m_140125fc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c56488[];
void FUN_141b3d920(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140125fc0(void** self, uint32_t flags) {
    self[0] = DAT_142c56488;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140125fc0
