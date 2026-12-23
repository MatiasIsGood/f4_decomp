// src/f4staging/f4blk_140230000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <functional>

// @f4 0x14023d050
namespace f4m_14023d050 {
// src: RTTI and modding community
class TESForm {
public:
    virtual ~TESForm();
    bool IsCreated() const;

private:
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

// src: RTTI and the reference count mask
class BSHandleRefObject : public NiRefObject {
public:
    void IncRef() { _InterlockedIncrement(&refCount); }

    void DecRef() {
        const long count = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((count & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// src: RTTI and modding community
template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& event);

private:
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class TESObjectCELL;
class TESBoundObject;
class BGSInventoryList;
class BSExtraData;
struct LoadedRefData;

// src: reasoned from the flag check on the workshop power connection
enum class EXTRA_FLAGS_ENUM { kSkipPowerConnectionCheck = 0x40 };

class ExtraDataList {
public:
    bool GetExtraFlag(EXTRA_FLAGS_ENUM flag) const;
};

// src: RTTI and modding community
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
    BSExtraData* GetExtraData(unsigned char type) const;

    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> actorValueEvents;
    TESObjectCELL* parentCell;
    NiPoint3 rotation;
    NiPoint3 position;
    TESBoundObject* baseObject;
    LoadedRefData* loadedData;
    uint64_t unknownReferenceData;
    uint64_t unknownInventoryData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    explicit NiPointer(T* object) : ptr(object) {}

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }

private:
    T* ptr;
};

class HandleManager;
class Actor;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    bool operator==(const BSPointerHandle& other) const { return handle.value == other.handle.value; }

private:
    Handle handle;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T ObjectType;
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& object);

    static T* AcquirePointer(BSPointerHandle<T>& handle) {
        NiPointer<T> object;
        GetSmartPointer(handle, object);
        return object.get();
    }
};

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
    explicit BSPointerHandleSmartPointer(typename Interface::ObjectType* object)
        : NiPointer<typename Interface::ObjectType>(object) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;
typedef BSPointerHandleSmartPointer<ObjectRefHandleManager> ObjectRefSmartPointer;

class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char button) = 0;

private:
    long refCount;
};

// src: reasoned from the workshop selection update
struct PickRefUpdateEvent {
    ObjectRefHandle reference;
    bool selectionChanged;
    bool distanceChanged;
    bool connectionChanged;
};

class VatsEffectControl {
public:
    static void Disable(bool immediate);
};

namespace PowerUtils {
bool ItemIsPowerConnection(const TESObjectREFR& reference);
}

namespace Workshop {

// src: PC_PDB_2019 0x14023d050
struct ContextData {
    explicit ContextData(const Actor& actor);

private:
    const Actor* actor;
    TESObjectREFR* workshop;
    TESObjectCELL* cell;
    NiPoint3 position;
    NiPoint3 rotation;
};

class WorkshopMenuNode;
class ExtraData;

class RequestStoreCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char acButtonPressed);

private:
    ObjectRefSmartPointer hStoreRef;
    const ContextData Context;
};

void CheckPowerConnection(ExtraData& extra, TESObjectREFR& item);
void FindAndRemoveHolotapeFromTerminal(TESObjectREFR& item);
void DestroyItem(const ContextData& context, ObjectRefSmartPointer& item, bool store,
                 bool awardResources, bool playEffects);
WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned row, unsigned& column);
bool GetAvailableCount(unsigned& total, unsigned row, unsigned column);
void ToggleEditMode(const ContextData& context);

template <class Event>
BSTEventSource<Event>& QSource();

} // namespace Workshop

extern ObjectRefHandle DAT_1458dfdbc;
extern ObjectRefHandle DAT_1458df96c;
extern const ObjectRefHandle DAT_1438cce04;
extern unsigned short DAT_1458df5dc;
extern bool DAT_1458df5f0;
extern Actor* DAT_145aa4388;

// src: PC_PDB_2019 0x14023d050
void Workshop::RequestStoreCallback::operator()(char acButtonPressed)
{
    TESObjectREFR* storeRef = hStoreRef.get();
    if (storeRef) {
        storeRef->IncRef();
    }
    ObjectRefSmartPointer spstoreRef(storeRef);
    if (acButtonPressed == 0 && storeRef) {
        TESObjectREFR& item = *storeRef;
        if (!item.IsCreated() && PowerUtils::ItemIsPowerConnection(item) &&
            !item.extraList->GetExtraFlag(EXTRA_FLAGS_ENUM::kSkipPowerConnectionCheck)) {
            TESObjectREFR* workshop = ObjectRefHandleManager::AcquirePointer(DAT_1458dfdbc);
            if (workshop) {
                BSExtraData* extra = workshop->GetExtraData(0xbf);
                if (extra) {
                    CheckPowerConnection(reinterpret_cast<ExtraData&>(*extra), item);
                }
                workshop->DecRef();
            }
        }

        FindAndRemoveHolotapeFromTerminal(item);
        DestroyItem(Context, spstoreRef, true, false, false);

        TESObjectREFR* currentRef = ObjectRefHandleManager::AcquirePointer(DAT_1458df96c);
        if (hStoreRef.get() == currentRef) {
            VatsEffectControl::Disable(true);
            DAT_1458df96c = DAT_1438cce04;
        }

        unsigned column = 0;
        unsigned total = 0;
        if (GetSelectedWorkshopMenuNode(DAT_1458df5dc, column) &&
            GetAvailableCount(total, DAT_1458df5dc, column) && total != 0 &&
            (DAT_1458df96c == DAT_1438cce04 || !DAT_1458df5f0)) {
            const ContextData workshopContext(*DAT_145aa4388);
            ToggleEditMode(workshopContext);
        }
        if (currentRef) {
            currentRef->DecRef();
        }
    }

    PickRefUpdateEvent tempEvent;
    tempEvent.distanceChanged = false;
    tempEvent.connectionChanged = false;
    tempEvent.selectionChanged = true;
    tempEvent.reference = DAT_1458df96c;
    QSource<PickRefUpdateEvent>().Notify(tempEvent);
    if (storeRef) {
        storeRef->DecRef();
    }
}
}   // namespace f4m_14023d050

// @f4 0x14023d290
namespace f4m_14023d290 {
struct Lk23d290Sub {
    void **vtbl;
    long refs;
};

struct Lk23d290Obj {
    char pad00[0x20];
    Lk23d290Sub sub;
};

int FUN_140210d50(Lk23d290Obj *obj);
int FUN_14000ab60(void *a, Lk23d290Obj **out);

int FUN_14023d290(void *unused, void *ctx)
{
    Lk23d290Obj *p = 0;
    FUN_14000ab60(ctx, &p);
    Lk23d290Obj *obj = p;
    if (obj) {
        FUN_140210d50(obj);
        Lk23d290Sub *sub = &obj->sub;
        if (((_InterlockedExchangeAdd(&sub->refs, -1) - 1) & 0x3ff) == 0) {
            ((void (*)(void *))sub->vtbl[1])(sub);
        }
    }
    return 1;
}
}   // namespace f4m_14023d290

// @f4 0x14023d4b0
namespace f4m_14023d4b0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_140108ae0)(void*);

struct RefCounted_140108ae0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_140108ae0_Struct {
    RefCounted_140108ae0* ptr;
};

extern "C" FUN_140108ae0_Struct* FUN_14023d4b0(FUN_140108ae0_Struct* self, int flags)
{
    RefCounted_140108ae0* obj = self->ptr;
    if (obj != nullptr) {
        RefCounted_140108ae0* base = reinterpret_cast<RefCounted_140108ae0*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR_140108ae0 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_140108ae0>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14023d4b0

// @f4 0x14023d530
namespace f4m_14023d530 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_14023d530(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14023d530

// @f4 0x14023d5b0
namespace f4m_14023d5b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_14023d5b0(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14023d5b0

// @f4 0x14023d630
namespace f4m_14023d630 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c663b0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023d630(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c663b0;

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
}   // namespace f4m_14023d630

// @f4 0x14023d680
namespace f4m_14023d680 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c66398;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023d680(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c66398;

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
}   // namespace f4m_14023d680

// @f4 0x14023d6d0
namespace f4m_14023d6d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c66380;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023d6d0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c66380;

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
}   // namespace f4m_14023d6d0

// @f4 0x14023d720
namespace f4m_14023d720 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct TESDestructionStageChangedEvent;
template<class Event>
struct BSTEventSink
{
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, void* source);

    BSTEventSink* FUN_14023d720(uint32_t flags);
};

template<>
BSTEventSink<TESDestructionStageChangedEvent>*
BSTEventSink<TESDestructionStageChangedEvent>::FUN_14023d720(uint32_t flags)
{
    this->BSTEventSink::~BSTEventSink();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14023d720

// @f4 0x14023d770
namespace f4m_14023d770 {
struct MemoryManager;
struct TESOpenCloseEvent;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, int32_t alignment);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Receiver interface for an event type.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Scalar deleting destructor: resets the vtable and frees the object when bit 0 of flags is set.
BSTEventSink<TESOpenCloseEvent>* FUN_14023d770(BSTEventSink<TESOpenCloseEvent>* sink, uint8_t flags)
{
    sink->BSTEventSink<TESOpenCloseEvent>::~BSTEventSink();
    if (flags & 1)
    {
        FreeMemory(sink);
    }
    return sink;
}
}   // namespace f4m_14023d770

// @f4 0x14023d7c0
namespace f4m_14023d7c0 {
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

// BSTScatterTableEntry<uint, BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy>*>: one slot of the hash table.
struct UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry {
    uint32_t key;
    void* value;
    UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* FUN_14023d7c0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry::FUN_14023d7c0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14023d7c0

// @f4 0x14023d810
namespace f4m_14023d810 {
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

// BSTScatterTableEntry<TESObjectREFR*, BSTArray<BSTTuple3<TESObjectREFR*,float,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* FUN_14023d810(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry::FUN_14023d810(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14023d810

// @f4 0x14023d860
namespace f4m_14023d860 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;

void FUN_141b0f450(unsigned char* table, int* value);
void FUN_141b0f2e0(unsigned char* table, Object* object, int index);

Object* FUN_14023d860(Object* object, uint8_t flags)
{
    object->unknown008 = 0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14023d860

// @f4 0x14023d8b0
namespace f4m_14023d8b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_140239b10(void*, int);

void* FUN_14023d8b0(void* apArg1, int apArg2)
{
    FUN_140239b10((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_14023d8b0

// @f4 0x14023d910
namespace f4m_14023d910 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

Object* FUN_14023d910(Object* apArg1, int apArg2)
{
    void* value6 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m0) == 0)
        {
            FUN_141b41e60(&value->m10);
            FUN_141b41e60(&value->m8);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
        value6 = value;
    }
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
}   // namespace f4m_14023d910

// @f4 0x14023d9c0
namespace f4m_14023d9c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c66708;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023d9c0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c66708;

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
}   // namespace f4m_14023d9c0

// @f4 0x14023da10
namespace f4m_14023da10 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* block, bool aligned);

// std::_Func_base<BSContainer::ForEachResult, const PowerUtils::GridConnection&> vtable.  src: RTTI
extern const void* DAT_142c666c8[];

// The callable base of a std::function<ForEachResult (const GridConnection&)>.  src: RTTI
struct GridConnectionFuncBase {
    const void* const* vtable;

    GridConnectionFuncBase* FUN_14023da10(uint32_t flags);
};

// Scalar deleting destructor: restores the base vtable and frees the block when asked.
GridConnectionFuncBase* GridConnectionFuncBase::FUN_14023da10(uint32_t flags)
{
    vtable = DAT_142c666c8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14023da10

// @f4 0x14023da60
namespace f4m_14023da60 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c66708;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023da60(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c66708;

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
}   // namespace f4m_14023da60

// @f4 0x14023dab0
namespace f4m_14023dab0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c666c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023dab0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c666c8;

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
}   // namespace f4m_14023dab0

// @f4 0x14023db00
namespace f4m_14023db00 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c66708;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023db00(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c66708;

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
}   // namespace f4m_14023db00

// @f4 0x14023db50
namespace f4m_14023db50 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c66708;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023db50(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c66708;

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
}   // namespace f4m_14023db50

// @f4 0x14023dba0
namespace f4m_14023dba0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c666c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023dba0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c666c8;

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
}   // namespace f4m_14023dba0

// @f4 0x14023dbf0
namespace f4m_14023dbf0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c666c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023dbf0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c666c8;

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
}   // namespace f4m_14023dbf0

// @f4 0x14023dc40
namespace f4m_14023dc40 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const uint8_t DAT_142c666c8[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct GridConnectionCallable
{
    const void* dispatch;
};

GridConnectionCallable* FUN_14023dc40(GridConnectionCallable* callable, uint32_t deletionFlags)
{
    callable->dispatch = DAT_142c666c8;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, callable, false);
    }
    return callable;
}
}   // namespace f4m_14023dc40

// @f4 0x14023dc90
namespace f4m_14023dc90 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c66708;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023dc90(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c66708;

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
}   // namespace f4m_14023dc90

// @f4 0x14023dce0
namespace f4m_14023dce0 {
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

namespace BSContainer
{
    // Whether a container walk goes on.  src: RTTI
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

namespace PowerUtils
{
    struct GridAdjacencyMapNode;  // src: RTTI
}

// The stored callable of a std::function<BSContainer::ForEachResult(PowerUtils::GridAdjacencyMapNode&)>.
class AdjacencyNodeCallback : public std::_Func_base<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode&>
{
public:
    AdjacencyNodeCallback* FUN_14023dce0(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
AdjacencyNodeCallback* AdjacencyNodeCallback::FUN_14023dce0(uint32_t flags)
{
    this->std::_Func_base<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode&>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14023dce0

// @f4 0x14023dd30
namespace f4m_14023dd30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c66708;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023dd30(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c66708;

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
}   // namespace f4m_14023dd30

// @f4 0x14023dd80
namespace f4m_14023dd80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c66708;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023dd80(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c66708;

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
}   // namespace f4m_14023dd80

// @f4 0x14023ddd0
namespace f4m_14023ddd0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c66708;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023ddd0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c66708;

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
}   // namespace f4m_14023ddd0

// @f4 0x14023de20
namespace f4m_14023de20 {
// The SDK headers are not reachable from the checker's include path — declare
// the import directly so the call binds to the image's __imp_ thunk.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

// Private stand-ins (Q5 debt).
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

struct ObjectRegisterer {
    virtual void open();
    virtual void close();
    virtual void registerObject(void* object, unsigned int size);   // vft[2] = +0x10
};

extern unsigned int DAT_145b02960;   // slot index into the per-thread block

// Initializes the base object in place; when the request flag is set, hands
// the finished object to the thread's registry with its record size.
hkBaseObject* FUN_14023de20(hkBaseObject* self, unsigned char flags)
{
    self->hkBaseObject::hkBaseObject();

    if ((flags & 1) != 0) {
        void* threadBlock = TlsGetValue(DAT_145b02960);
        ObjectRegisterer* registrar = *reinterpret_cast<ObjectRegisterer**>(
            static_cast<char*>(threadBlock) + 0x58);
        registrar->registerObject(self, 0xA0);
    }

    return self;
}
}   // namespace f4m_14023de20

// @f4 0x14023de60
namespace f4m_14023de60 {
// Declare the import directly: the checker's include path lacks the SDK um headers.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

// Private stand-ins (Q5 debt).
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

struct ObjectRegisterer {
    virtual void open();
    virtual void close();
    virtual void registerObject(void* object, unsigned int size);   // vft[2] = +0x10
};

extern unsigned int DAT_145b02960;   // slot index into the per-thread block

// Twin of the base-object initializer for its sibling allocation site.
hkBaseObject* FUN_14023de60(hkBaseObject* self, unsigned char flags)
{
    self->hkBaseObject::hkBaseObject();

    if ((flags & 1) != 0) {
        void* threadBlock = TlsGetValue(DAT_145b02960);
        ObjectRegisterer* registrar = *reinterpret_cast<ObjectRegisterer**>(
            static_cast<char*>(threadBlock) + 0x58);
        registrar->registerObject(self, 0xA0);
    }

    return self;
}
}   // namespace f4m_14023de60

// @f4 0x14023dea0
namespace f4m_14023dea0 {
// Declare the import directly: the checker's include path lacks the SDK um headers.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

// Private stand-ins (Q5 debt).
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

struct ObjectRegisterer {
    virtual void open();
    virtual void close();
    virtual void registerObject(void* object, unsigned int size);   // vft[2] = +0x10
};

extern unsigned int DAT_145b02960;   // slot index into the per-thread block

// Third allocation site of the base-object initializer.
hkBaseObject* FUN_14023dea0(hkBaseObject* self, unsigned char flags)
{
    self->hkBaseObject::hkBaseObject();

    if ((flags & 1) != 0) {
        void* threadBlock = TlsGetValue(DAT_145b02960);
        ObjectRegisterer* registrar = *reinterpret_cast<ObjectRegisterer**>(
            static_cast<char*>(threadBlock) + 0x58);
        registrar->registerObject(self, 0xA0);
    }

    return self;
}
}   // namespace f4m_14023dea0

// @f4 0x14023dee0
namespace f4m_14023dee0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c632e0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023dee0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c632e0;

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
}   // namespace f4m_14023dee0

// @f4 0x14023df30
namespace f4m_14023df30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c632f8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023df30(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c632f8;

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
}   // namespace f4m_14023df30

// @f4 0x14023df80
namespace f4m_14023df80 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142c66298[];
    extern char DAT_142c4df38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_140d3e590(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct FUN_14023df80 {
    void* vptr;

    FUN_14023df80(int flag);
};

FUN_14023df80::FUN_14023df80(int flag)
{
    vptr = DAT_142c66298;
    FUN_140d3e590(this);
    vptr = DAT_142c4df38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_14023df80

// @f4 0x14023dff0
namespace f4m_14023dff0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14023a900(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14023dff0(void* object, uint32_t flags)
{
    FUN_14023a900(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14023dff0
