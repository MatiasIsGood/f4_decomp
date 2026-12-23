// src/f4staging/f4blk_1403e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>

// @f4 0x1403e3270
namespace f4m_1403e3270 {
struct TargetStruct
{
    uint8_t unk00[0x70];
    void* vtable;
    uint8_t unk78[8];
    uint32_t unk80;
};

extern "C" void* FUN_1403e3270(TargetStruct* self)
{
    if (self->unk80 > 0)
    {
        void** vtable_ptr = (void**)self->vtable;
        return vtable_ptr[0];
    }

    return nullptr;
}
}   // namespace f4m_1403e3270

// @f4 0x1403e3290
namespace f4m_1403e3290 {
extern unsigned char DAT_1436cb140[], DAT_1436cece0[];
extern "C" void* FUN_140152eb0(const void*);
extern "C" void* FUN_1403e3300(void*, void*, bool);
void* FUN_1403e3290(void* self, const char* id, bool skipDeleted) {

    void* form = FUN_140152eb0(id);
    void* obj = __RTDynamicCast(form, 0, DAT_1436cb140, DAT_1436cece0, 0);
    if (!obj) return 0;
    return FUN_1403e3300(self, obj, skipDeleted);
}
}   // namespace f4m_1403e3290

// @f4 0x1403e3400
namespace f4m_1403e3400 {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t inGameFlags;
    uint8_t type;
};

struct ReferenceHandle
{
    virtual ~ReferenceHandle();
    virtual void DeleteThis();

    long references;

    void Retain()
    {
        _InterlockedIncrement(&references);
    }

    void Release()
    {
        const long countMask = 0x3ff;
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & countMask) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    Form form;
    ReferenceHandle handle;
    uint64_t referenceStorage30;
    uint64_t referenceStorage38;
    uint64_t referenceStorage40;
    uint64_t referenceStorage48;
    uint64_t referenceStorage50;
    uint64_t referenceStorage58;
    uint64_t referenceStorage60;
    uint64_t referenceStorage68;
    uint64_t referenceStorage70;
    uint64_t referenceStorage78;
    uint64_t referenceStorage80;
    uint64_t referenceStorage88;
    uint64_t referenceStorage90;
    uint64_t referenceStorage98;
    uint64_t referenceStorageA0;
    uint64_t referenceStorageA8;
    uint64_t referenceStorageB0;
    uint64_t referenceStorageB8;
    uint64_t referenceStorageC0;
    uint64_t referenceStorageC8;
    uint64_t referenceStorageD0;
    uint64_t referenceStorageD8;
    Form* baseForm;

    bool IsDeleted() const
    {
        return (static_cast<uint8_t>(form.flags >> 5) & uint8_t(1)) != 0;
    }
};

struct ObjectReferencePtr
{
    ObjectReference* reference;

    void Retain(ObjectReference* object)
    {
        if (object)
            object->handle.Retain();
        reference = object;
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct ReferenceCollection
{
    uint64_t collectionStorage00;
    uint64_t collectionStorage08;
    uint64_t collectionStorage10;
    uint64_t collectionStorage18;
    uint64_t collectionStorage20;
    uint64_t collectionStorage28;
    uint64_t collectionStorage30;
    uint64_t collectionStorage38;
    uint64_t collectionStorage40;
    uint64_t collectionStorage48;
    uint64_t collectionStorage50;
    uint64_t collectionStorage58;
    uint64_t collectionStorage60;
    uint64_t collectionStorage68;
    ObjectReferencePtr* references;
    uint32_t capacity;
    uint32_t allocationState;
    int32_t count;
};

void FUN_1403c4720(ReferenceCollection* collection);
void FUN_1403c47c0(ReferenceCollection* collection);

ObjectReference* FUN_1403e3400(ReferenceCollection* collection, uint8_t type, bool skipDeleted)
{
    FUN_1403c4720(collection);
    ObjectReferencePtr result = {nullptr};
    for (ptrdiff_t index = collection->count - 1; index >= 0 && !result.reference; --index)
    {
        ObjectReferencePtr entry = collection->references[index];
        ObjectReference* reference = entry.reference;
        if (reference)
        {
            reference->handle.Retain();
            const Form* baseForm = reference->baseForm;
            if (baseForm && (!skipDeleted || !reference->IsDeleted()) && baseForm->type == type)
                result.Retain(reference);
            entry.Release();
        }
    }
    FUN_1403c47c0(collection);
    ObjectReference* reference = result.reference;
    result.Release();
    return reference;
}
}   // namespace f4m_1403e3400

// @f4 0x1403e3500
namespace f4m_1403e3500 {
struct RefCountBlock_1403e3500 {
    virtual void unk00();
    virtual void unk08();
    long refCount;              
};

struct Object_1403e3500 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountBlock_1403e3500 refBlock;   
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Object_1403e3500** array;   
    uint64_t unk78;
    uint32_t count;             
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    void* typeInfo;             
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    void* unk100;
};

struct TypeInfo_1403e3500 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
};

extern void* DAT_1459d6ee8;
extern void* DAT_1459d6f38;
extern void* DAT_1459d6fb0;

void FUN_1403c4720(Object_1403e3500* obj);
void FUN_1403c47c0(Object_1403e3500* obj);
void FUN_140093a10(void* ptr);

int FUN_1403e3500(Object_1403e3500* obj)
{
    FUN_1403c4720(obj);

    int index = (int)obj->count - 1;
    for (; index >= 0; --index) {
        Object_1403e3500* item = obj->array[index];
        if (item) {
            _InterlockedIncrement(&item->refBlock.refCount);

            void* typeInfo = item->typeInfo;
            if (typeInfo != DAT_1459d6ee8 &&
                typeInfo != DAT_1459d6f38 &&
                typeInfo != DAT_1459d6fb0 &&
                ((TypeInfo_1403e3500*)typeInfo)->unk1a != 0x35) {
                FUN_140093a10(item->unk100);
            }

            RefCountBlock_1403e3500* refBlock = &item->refBlock;
            long remaining = _InterlockedDecrement(&refBlock->refCount);
            if ((remaining & 0x3ff) == 0) {
                refBlock->unk08();
            }
        }
    }

    FUN_1403c47c0(obj);
    return 0;
}
}   // namespace f4m_1403e3500

// @f4 0x1403e3a40
namespace f4m_1403e3a40 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1403e3a40;

struct Object_1403e3a40
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};

void* FUN_1403e35c0(void*, Object_1403e3a40*, void*, int);

void* FUN_1403e3a40(Object_1403e3a40* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg1->mb8 != 0)
    {
        return FUN_1403e35c0(apArg1->mb8, apArg1, apArg2, apArg3);
    }
    return apArg1->mb8;
}
}   // namespace f4m_1403e3a40

// @f4 0x1403e3ad0
namespace f4m_1403e3ad0 {
// One tracked reference handle.
struct ReferenceHandle_1403e3ad0
{
    uint32_t value;
};

struct ReferenceSet_1403e3ad0
{
    uint8_t unk00[0x120];
    BSTArrayHeapAllocator pendingHeap;   // +0x120
    BSTArrayBase pending;                // +0x130

    uint32_t FindPending(const ReferenceHandle_1403e3ad0& handle) const
    {
        const uint32_t count = pending.size;
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < count; ++index)
        {
            if (found != UINT32_MAX)
                break;
            if (static_cast<const ReferenceHandle_1403e3ad0*>(pendingHeap.data)[index].value == handle.value)
                found = index;
        }
        return found;
    }

    void RemovePendingAt(uint32_t index)
    {
        uint32_t following = pending.size - index - 1;
        uint32_t moveCount = following < 1 ? following : 1;
        pending.MoveItems(pendingHeap.data, index, pending.size - moveCount, moveCount, sizeof(ReferenceHandle_1403e3ad0));
        --pending.size;
    }
};

struct ReferenceTracker_1403e3ad0
{
    uint8_t unk00[0xd0];
    ReferenceSet_1403e3ad0* set;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_1403e3ad0
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

void FUN_1403e3ad0(ReferenceTracker_1403e3ad0* tracker, const ReferenceHandle_1403e3ad0& handle)
{
    AllocationContext_1403e3ad0 scope;
    scope.Enter(0x67);
    uint32_t index = tracker->set->FindPending(handle);
    if (index != UINT32_MAX)
        tracker->set->RemovePendingAt(index);
    scope.Leave();
}
}   // namespace f4m_1403e3ad0

// @f4 0x1403e3c00
namespace f4m_1403e3c00 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    void FUN_140388290(void* p);
    void FUN_1403e8550(void* p, bool freeMem);
    void FUN_141b10fc0(void* p);
    void FUN_141b11250(void* p);
}

struct ScopedContextGuard {
    uint32_t prev;
    ScopedContextGuard(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~ScopedContextGuard() {
        DAT_146a8c9c0 = prev;
    }
};

struct ArrayAllocDtor {
    BSTArrayHeapAllocator alloc;
    ~ArrayAllocDtor() {
        FUN_141b11250(&alloc);
    }
};

struct ArrayBaseDtor {
    BSTArrayBase base;
    ~ArrayBaseDtor() {
        FUN_141b10fc0(&base);
    }
};

struct QueuedArray {
    ArrayAllocDtor alloc;
    ArrayBaseDtor base;
    ~QueuedArray() {
        FUN_1403e8550(this, true);
    }
};

struct QueuedScatterTable {
    uint8_t data[0x30];
    ~QueuedScatterTable() {
        FUN_140388290(this);
    }
};

struct QueuedCellAttaches {
    uint8_t pad00[0x08];
    QueuedArray attaches;
    uint8_t pad20[0x08];
    QueuedScatterTable table;
};

extern "C" QueuedCellAttaches* DAT_1459d6e70;

class TESObjectCELL {
private:
    static void KillQueuedAttachSystem();
};

// src: PC_PDB_2019 0x1403e3c00
void TESObjectCELL::KillQueuedAttachSystem() {
    ScopedContextGuard guard(0x67);
    if (DAT_1459d6e70) {
        DAT_1459d6e70->~QueuedCellAttaches();
        DAT_1459d6e70 = 0;
    }
}
}   // namespace f4m_1403e3c00

// @f4 0x1403e3d30
namespace f4m_1403e3d30 {
// Handle to a reference (ObjectRefHandle).
struct RefHandle
{
    RefHandle() : value(0) {}

    uint32_t value;
};

class Actor;

// One tracked actor: its handle and a flag.
struct TrackedActor
{
    TrackedActor(Actor* actor, bool flag);

    RefHandle handle;  // 0x00
    bool flag;         // 0x04
};

// The actor's process data; 0x28 holds its middle-high part.
struct ActorProcess
{
    uint8_t pad00[0x28];
    void* middleHigh;  // 0x28
};

// An actor: slot 140 returns its process data.
class Actor
{
public:
    virtual void Function000();
    virtual void Function001();
    virtual void Function002();
    virtual void Function003();
    virtual void Function004();
    virtual void Function005();
    virtual void Function006();
    virtual void Function007();
    virtual void Function008();
    virtual void Function009();
    virtual void Function010();
    virtual void Function011();
    virtual void Function012();
    virtual void Function013();
    virtual void Function014();
    virtual void Function015();
    virtual void Function016();
    virtual void Function017();
    virtual void Function018();
    virtual void Function019();
    virtual void Function020();
    virtual void Function021();
    virtual void Function022();
    virtual void Function023();
    virtual void Function024();
    virtual void Function025();
    virtual void Function026();
    virtual void Function027();
    virtual void Function028();
    virtual void Function029();
    virtual void Function030();
    virtual void Function031();
    virtual void Function032();
    virtual void Function033();
    virtual void Function034();
    virtual void Function035();
    virtual void Function036();
    virtual void Function037();
    virtual void Function038();
    virtual void Function039();
    virtual void Function040();
    virtual void Function041();
    virtual void Function042();
    virtual void Function043();
    virtual void Function044();
    virtual void Function045();
    virtual void Function046();
    virtual void Function047();
    virtual void Function048();
    virtual void Function049();
    virtual void Function050();
    virtual void Function051();
    virtual void Function052();
    virtual void Function053();
    virtual void Function054();
    virtual void Function055();
    virtual void Function056();
    virtual void Function057();
    virtual void Function058();
    virtual void Function059();
    virtual void Function060();
    virtual void Function061();
    virtual void Function062();
    virtual void Function063();
    virtual void Function064();
    virtual void Function065();
    virtual void Function066();
    virtual void Function067();
    virtual void Function068();
    virtual void Function069();
    virtual void Function070();
    virtual void Function071();
    virtual void Function072();
    virtual void Function073();
    virtual void Function074();
    virtual void Function075();
    virtual void Function076();
    virtual void Function077();
    virtual void Function078();
    virtual void Function079();
    virtual void Function080();
    virtual void Function081();
    virtual void Function082();
    virtual void Function083();
    virtual void Function084();
    virtual void Function085();
    virtual void Function086();
    virtual void Function087();
    virtual void Function088();
    virtual void Function089();
    virtual void Function090();
    virtual void Function091();
    virtual void Function092();
    virtual void Function093();
    virtual void Function094();
    virtual void Function095();
    virtual void Function096();
    virtual void Function097();
    virtual void Function098();
    virtual void Function099();
    virtual void Function100();
    virtual void Function101();
    virtual void Function102();
    virtual void Function103();
    virtual void Function104();
    virtual void Function105();
    virtual void Function106();
    virtual void Function107();
    virtual void Function108();
    virtual void Function109();
    virtual void Function110();
    virtual void Function111();
    virtual void Function112();
    virtual void Function113();
    virtual void Function114();
    virtual void Function115();
    virtual void Function116();
    virtual void Function117();
    virtual void Function118();
    virtual void Function119();
    virtual void Function120();
    virtual void Function121();
    virtual void Function122();
    virtual void Function123();
    virtual void Function124();
    virtual void Function125();
    virtual void Function126();
    virtual void Function127();
    virtual void Function128();
    virtual void Function129();
    virtual void Function130();
    virtual void Function131();
    virtual void Function132();
    virtual void Function133();
    virtual void Function134();
    virtual void Function135();
    virtual void Function136();
    virtual void Function137();
    virtual void Function138();
    virtual void Function139();
    virtual ActorProcess* GetProcess();

    RefHandle FUN_140411410();
};

inline TrackedActor::TrackedActor(Actor* actor, bool flag) : handle(actor->FUN_140411410()), flag(flag)
{
}

// Array of tracked actors.
struct TrackedActorArray
{
    void* data;
    uint32_t capacity;
    uint32_t size;
};

int FUN_1403e5820(TrackedActorArray* array, const RefHandle& handle, bool (*matches)(const TrackedActor&, const RefHandle&));
TrackedActor* FUN_1403e9e80(TrackedActorArray* array);
void FUN_1403e3c90(void* middleHigh);
bool DAT_1403e3eb0(const TrackedActor& entry, const RefHandle& handle);

// Keeps a list of tracked actors at 0x10.
struct ActorTracker
{
    uint8_t pad00[0x10];
    TrackedActorArray actors;  // 0x10

    void FUN_1403e3d30(Actor* actor, bool flag);
};

// Starts tracking an actor unless it is already in the list.
void ActorTracker::FUN_1403e3d30(Actor* actor, bool flag)
{
    if (FUN_1403e5820(&actors, actor->FUN_140411410(), DAT_1403e3eb0) == -1)
    {
        TrackedActor entry(actor, flag);
        ActorProcess* process = actor->GetProcess();
        if (process->middleHigh)
        {
            FUN_1403e3c90(process->middleHigh);
        }
        TrackedActor* slot = FUN_1403e9e80(&actors);
        if (slot)
        {
            slot->handle = entry.handle;
            slot->flag = entry.flag;
        }
    }
}
}   // namespace f4m_1403e3d30

// @f4 0x1403e3dd0
namespace f4m_1403e3dd0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle; the copy keeps the handle out of registers as in the game)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;   // the invalid reference handle

struct BSTObjectArenaScrapAlloc
{
    void* pAllocator;
};

// Objects stored in pages of PAGE_SIZE, each page ending with the link to the next.
// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, PAGE_SIZE>)
template <class T, class Allocator, int PAGE_SIZE>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char* Begin() { return kItems; }
        char* End() { return kItems + sizeof(T) * PAGE_SIZE; }

        char kItems[sizeof(T) * PAGE_SIZE];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}
        iterator(const iterator& arRhs) : pPos(arRhs.pPos), pPage(arRhs.pPage) {}

        bool operator!=(const iterator& arRhs) const { return pPos != arRhs.pPos; }
        T& operator*() const { return *reinterpret_cast<T*>(pPos); }
        iterator& operator++()
        {
            pPos += sizeof(T);
            if (pPos >= pPage->End())
            {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = pPage->Begin();
            }
            return *this;
        }

        char* pPos;
        Page* pPage;
    };

    // The add position, moved to the next page when the current one is full.
    char* QAddPos() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->End() && pCurr->pNext)
            pPos = pCurr->pNext->Begin();
        return pPos;
    }

    iterator begin() const { return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead); }
    iterator end() const { return iterator(QAddPos(), 0); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

namespace
{
    // A node attach waiting for its reference: the reference's handle and the attach data.
    struct QueuedAttach
    {
        BSPointerHandle<TESObjectREFR> hRef;    // 00
        unsigned int uiData;                    // 04
    };

    // src: PC_PDB_2019 (QueuedNodeAttaches, in TESObjectCELL_Reference.cpp)
    class QueuedNodeAttaches
    {
    public:
        void UnqueueAttach(TESObjectREFR& aChildRef);

        void* pVtable;                                                          // 00
        BSTObjectArena<QueuedAttach, BSTObjectArenaScrapAlloc, 128> kQueue;     // 08
    };

    // Drops the queued attach of a reference: its handle becomes the invalid handle.
    // src: PC_PDB_2019 0x1403e3dd0
    void QueuedNodeAttaches::UnqueueAttach(TESObjectREFR& aChildRef)
    {
        const BSPointerHandle<TESObjectREFR> handle = aChildRef.GetHandle();
        BSTObjectArena<QueuedAttach, BSTObjectArenaScrapAlloc, 128>::iterator it = kQueue.begin();
        const BSTObjectArena<QueuedAttach, BSTObjectArenaScrapAlloc, 128>::iterator itEnd = kQueue.end();
        for (; it != itEnd; ++it)
        {
            if ((*it).hRef.kHandle.uiBits == handle.kHandle.uiBits)
            {
                (*it).hRef = DAT_1438cce04;
                return;
            }
        }
    }
}
}   // namespace f4m_1403e3dd0

// @f4 0x1403e3eb0
namespace f4m_1403e3eb0 {
// Same code as 0x1400be580 (matched). Original name unknown.
bool FUN_1403e3eb0(const unsigned int* left, const unsigned int* right)
{
    return *left == *right;
}
}   // namespace f4m_1403e3eb0

// @f4 0x1403e3ec0
namespace f4m_1403e3ec0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1403e3ec0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1403e3ec0() throw() {}
};

class Singleton_1403e3ec0;
extern Singleton_1403e3ec0* DAT_1459d6e70;
extern char DAT_1436e8db8[];

struct Registrar_1403e3ec0
{
    explicit Registrar_1403e3ec0(Singleton_1403e3ec0* self) throw() { DAT_1459d6e70 = self; }

    char pad00[8];
};

class Singleton_1403e3ec0 : public Registrar_1403e3ec0
{
public:
    Singleton_1403e3ec0() throw();

    BSTArray_1403e3ec0<void*> array;    // 0x08
    char pad20[0xc];
    uint32_t value2c[2];                // 0x2c
    uint32_t value34;                   // 0x34
    void* table;                        // 0x38
    char pad40[8];
    uint64_t value48;                   // 0x48
    uint32_t value50;                   // 0x50
};

Singleton_1403e3ec0::Singleton_1403e3ec0() throw() : Registrar_1403e3ec0(this)
{
    value2c[0] = value2c[1] = 0;
    value34 = 0;
    table = DAT_1436e8db8;
    value48 = 0;
    value50 = 0;
}
}   // namespace f4m_1403e3ec0

// @f4 0x1403e3f20
namespace f4m_1403e3f20 {
struct ClearableTable_1403e4660;

struct Object_1403e3f20 {
    void* unk00;                    
    void* unk08;                    
    void* unk10;                    
    void* unk18;                    
    void* unk20;                    
    void* unk28;                    
    void* unk30;                    
    void* unk38;                    
    void* unk40;                    
    void* unk48;                    
    uint32_t lock;                  
};
void FUN_1403e4660(ClearableTable_1403e4660*);

void FUN_1403e3f20(Object_1403e3f20* object)
{
    uint32_t* spinLock = &object->lock;
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)spinLock, 1, 0) != 0)
    {
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();
    FUN_1403e4660(reinterpret_cast<ClearableTable_1403e4660*>(object));
    if (spinLock != 0)
    {
        _mm_mfence();
        _InterlockedExchange((long*)spinLock, 0);
    }
}
}   // namespace f4m_1403e3f20
