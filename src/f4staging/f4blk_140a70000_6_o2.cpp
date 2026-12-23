// src/f4staging/f4blk_140a70000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140a76060
namespace f4m_140a76060 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a74a80(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a76060(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a76060(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140a74a80(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a76060

// @f4 0x140a764d0
namespace f4m_140a764d0 {
struct MenuContext;
struct MovieView;
struct MenuDefinition;
struct MovieCallback;

struct MovieCallbackList
{
    MovieCallback** entries;
    uint32_t capacity;
    uint32_t count;
    uint32_t nextIndex;
};

extern const void* DAT_142d17c58[];
extern const void* DAT_142d17ca8[];

class ShowingPerkVaultBoyState
{
public:
    bool showing;
    bool hasValue;

    ShowingPerkVaultBoyState() : showing(false), hasValue(true) {}
};

template <class State>
struct BSTValueEventSource
{
    virtual ~BSTValueEventSource();
    State state;
    uint32_t ownerThread;
    uint32_t lockCount;

    typedef const volatile uint64_t LockSnapshot;
    typedef volatile uint32_t LockWord;

    BSTValueEventSource() : state()
    {
        static_cast<LockWord&>(ownerThread) = 0;
        static_cast<LockWord&>(lockCount) = 0;
        *reinterpret_cast<LockSnapshot*>(&ownerThread);
    }
};

typedef BSTValueEventSource<ShowingPerkVaultBoyState> ShowingPerkVaultBoyEvent;

struct PerkDisplayEventList
{
    void* entries;
    size_t capacity;
};

struct PerkDisplayEventSource
{
    void* dispatch;
    void* sourceState;
    PerkDisplayEventList listeners;
};

struct UIEventRegistry
{
    void* dispatch;
    void* registryState;
    void* events;
};

struct PerkDisplayAnimation
{
    void* dispatch;
    void* eventTarget;
    void* eventSource;
    void* requestSource;
    bool hasDisplayEvent;
    void* displayState;
    uint32_t ownerThread;
    uint32_t lockCount;
};

struct ShaderEffectState
{
    void* shaderTarget;
    void* foregroundColor;
    void* backgroundColor;
    void* highlightColor;
    void* shadowColor;
    void* effectContext;
    float opacity;
    uint32_t flags;
    void* filters;
    uint32_t filterCapacity;
    uint32_t filterCount;
    uint32_t nextFilter;
    void* shadedBackground;
};

struct HUDComponentState
{
    void* component;
    void* componentRoot;
    bool initialized;
    void* definition;
    void* stage;
    void* componentName;
    void* componentContext;
    float opacity;
    uint32_t flags;
    bool visible;
    bool updating;
    bool hidden;
};

struct HUDPerkVaultBoy
{
    const void* const* dispatch;
    void* menuName;
    MovieView* movie;
    void* menuParent;
    void* menuRoot;
    MovieCallbackList callbacks;
    void* callbackOwner;
    void* callbackContext;
    const void* const* eventSinkDispatch;
    ShaderEffectState shaderEffect;
    HUDComponentState component;
    ShowingPerkVaultBoyEvent showingEvent;
    PerkDisplayAnimation animation;
    bool animationPlaying;

    void FUN_140a76900();
};

struct AnimationCallback
{
    void (HUDPerkVaultBoy::*method)();
    int32_t baseAdjustment;
};

struct InternedName
{
    const char* text;
};

extern UIEventRegistry* DAT_1458cec18;
extern PerkDisplayEventSource* DAT_145a65190;
extern PerkDisplayEventSource DAT_145a651b0;

MenuDefinition* FUN_140a4fa80();
void FUN_140a22a70(HUDPerkVaultBoy* menu, MenuContext* context, MovieView* movie, MenuDefinition* definition);
PerkDisplayEventSource* FUN_140a77ee0(PerkDisplayEventSource* source, void** events);
void FUN_140a7a240(PerkDisplayEventList* listeners, ShowingPerkVaultBoyEvent* showingEvent);
void FUN_140a790f0(ShowingPerkVaultBoyEvent* showingEvent);
void FUN_140a77cf0(PerkDisplayAnimation* animation);
InternedName* FUN_141b42740(InternedName* name, const char* text);
void FUN_141b427e0(InternedName* name);
void FUN_140a76cb0(MovieCallbackList* callbacks, HUDPerkVaultBoy* menu, AnimationCallback callback, InternedName* name);
void FUN_140a22ce0(HUDPerkVaultBoy* menu);

inline PerkDisplayEventSource* GetPerkDisplayEventSource()
{
    if (!DAT_145a65190)
    {
        DAT_145a65190 = FUN_140a77ee0(&DAT_145a651b0, &DAT_1458cec18->events);
    }
    return DAT_145a65190;
}

HUDPerkVaultBoy* FUN_140a764d0(HUDPerkVaultBoy* menu, MenuContext* context, MovieView* movie)
{
    FUN_140a22a70(menu, context, movie, FUN_140a4fa80());
    menu->dispatch = DAT_142d17c58;
    menu->eventSinkDispatch = DAT_142d17ca8;
    ShowingPerkVaultBoyEvent* showingEvent = &menu->showingEvent;
    showingEvent->BSTValueEventSource<ShowingPerkVaultBoyState>::BSTValueEventSource();
    FUN_140a7a240(&GetPerkDisplayEventSource()->listeners, showingEvent);
    FUN_140a790f0(showingEvent);
    FUN_140a77cf0(&menu->animation);
    AnimationCallback callback = { &HUDPerkVaultBoy::FUN_140a76900, 0 };
    menu->animationPlaying = false;
    InternedName name;
    FUN_140a76cb0(&menu->callbacks, menu, callback, FUN_141b42740(&name, "onLastFrame"));
    FUN_141b427e0(&name);
    FUN_140a22ce0(menu);
    return menu;
}
}   // namespace f4m_140a764d0

// @f4 0x140a76a20
namespace f4m_140a76a20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a76a20(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a76a20

// @f4 0x140a76aa0
namespace f4m_140a76aa0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a76aa0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a76aa0

// @f4 0x140a76b30
namespace f4m_140a76b30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a76b30(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a76b30

// @f4 0x140a76b80
namespace f4m_140a76b80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a76b80(ManagedObject* const& object)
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
}   // namespace f4m_140a76b80

// @f4 0x140a76c00
namespace f4m_140a76c00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a76c00(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a76c00

// @f4 0x140a76c20
namespace f4m_140a76c20 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a76c20(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a76c20

// @f4 0x140a76c50
namespace f4m_140a76c50 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140a76c50(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a76c50

// @f4 0x140a76ee0
namespace f4m_140a76ee0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a76ee0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a76ee0

// @f4 0x140a76f30
namespace f4m_140a76f30 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a76f30(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a76f30

// @f4 0x140a76f80
namespace f4m_140a76f80 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a76f80(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a76f80

// @f4 0x140a76fd0
namespace f4m_140a76fd0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a76fd0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a76fd0
