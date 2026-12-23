// src/f4staging/f4blk_140840000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x140843130
namespace f4m_140843130 {
class VisitedItem;

void FUN_140011500(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_140843130(VisitedItem* const& item)
{
    FUN_140011500(item);
    return 1;
}
}   // namespace f4m_140843130

// @f4 0x140843160
namespace f4m_140843160 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_140843160(VisitedItem* const& item)
{
    FUN_1400115b0(item);
    return 1;
}
}   // namespace f4m_140843160

// @f4 0x140843180
namespace f4m_140843180 {
// src: PC_PDB_2019 0x140843180

float BSAngleWrapAndAbs(float a_angle);

typedef struct {
    float operator()(float afAngle1, float afRadius1, float afAngle2, float afRadius2) const;
} AimModelDistanceSqFunctor;

float AimModelDistanceSqFunctor::operator()(float afAngle1, float afRadius1, float afAngle2, float afRadius2) const
{
    float angleDiff = BSAngleWrapAndAbs(afAngle1 - afAngle2);
    return (afRadius1 * afRadius1 + afRadius2 * afRadius2) - (afRadius1 * 2.0f * afRadius2 * cosf(angleDiff));
}
}   // namespace f4m_140843180

// @f4 0x1408431f0
namespace f4m_1408431f0 {
extern float BSAngleWrapAndAbs(float angle);

extern "C" float FUN_1408431f0(float a1, float r1, float a2, float r2) {
    float r1Sq = r1 * r1;
    float r2Sq = r2 * r2;
    return (r1Sq + r2Sq) - (cosf(BSAngleWrapAndAbs(a1 - a2)) * (r1 * 2.0f * r2));
}
}   // namespace f4m_1408431f0

// @f4 0x140843290
namespace f4m_140843290 {
// src: reasoned name. The actor the event is about: what it is sent to at +0x88.
struct EventActor {
    char unk00[0x88];
    void* target;  // 88
};

// src: reasoned name. A functor: the actor and the extra argument.
struct ActorEventFunctor {
    EventActor* actor;  // 00
    void* extra;        // 08
};

// src: reasoned name. What the event is checked against: its owner at +0x20.
struct OwnedLink {
    char unk00[0x20];
    EventActor* owner;  // 20
};

// src: reasoned name. The item visited: its link at +0x20.
struct LinkedItem {
    char unk00[0x20];
    OwnedLink* link;  // 20
};

void FUN_140560d00(uint32_t event, void* target, LinkedItem* item, void* extra);  // sends the event

// src: reasoned name (one instance of a visitor template). For an item owned by the actor, sends event 0x86 and
// stops (0); otherwise asks for the next item.
uint32_t FUN_140843290(ActorEventFunctor* functor, LinkedItem* item)
{
    if (item->link->owner == functor->actor) {
        FUN_140560d00(0x86, functor->actor->target, item, functor->extra);
        return 0;
    }
    return 1;
}
}   // namespace f4m_140843290

// @f4 0x1408432e0
namespace f4m_1408432e0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408432e0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408432e0

// @f4 0x140843360
namespace f4m_140843360 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140843360(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140843360

// @f4 0x140843410
namespace f4m_140843410 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140843410(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140843410

// @f4 0x140843430
namespace f4m_140843430 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140843430(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140843430

// @f4 0x140843480
namespace f4m_140843480 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140843480(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140843480

// @f4 0x1408434d0
namespace f4m_1408434d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408434d0(ManagedObject* const& object)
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
}   // namespace f4m_1408434d0

// @f4 0x140843550
namespace f4m_140843550 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140843550(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140843550

// @f4 0x140843590
namespace f4m_140843590 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t FUN_140843590(VisitedItem* const* const& holder)
{
    FUN_1400115b0(*holder);
    return 1;
}
}   // namespace f4m_140843590

// @f4 0x1408435c0
namespace f4m_1408435c0 {
// src: reasoned name. The target whose handler is at +0x88.
struct HandledTarget {
    char unk00[0x88];
    void* handler;  // 88
};

// src: reasoned name. What the event refers to: its owner at +0x20.
struct OwnedRef {
    char unk00[0x20];
    HandledTarget* owner;  // 20
};

// src: reasoned name. An event with its reference at +0x20.
struct RefEvent {
    char unk00[0x20];
    OwnedRef* ref;  // 20
};

// src: reasoned name. The target to match and an extra value.
struct TargetAndExtra {
    HandledTarget* target;  // 00
    void* extra;            // 08
};

// src: reasoned name. A functor holding the target and extra.
struct TargetEventFunctor {
    TargetAndExtra* context;  // 00
};

void FUN_140560d00(uint32_t event, void* target, RefEvent* subject, void* extra);  // sends the event

// src: reasoned name (one instance of a visitor template). Sends event 0x86 to the target's handler when the event
// belongs to it and stops; otherwise asks for the next one.
uint32_t FUN_1408435c0(TargetEventFunctor* functor, RefEvent* event)
{
    TargetAndExtra* context = functor->context;
    if (event->ref->owner == context->target) {
        FUN_140560d00(0x86, context->target->handler, event, context->extra);
        return 0;
    }
    return 1;
}
}   // namespace f4m_1408435c0

// @f4 0x140843630
namespace f4m_140843630 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140843630(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140843630

// @f4 0x140843690
namespace f4m_140843690 {
struct Inner_140843690 { char pad[0x88]; void* field88; };
struct Pair_140843690 { Inner_140843690* first; void* second; };
struct Mid_140843690 { char pad[0x20]; Inner_140843690* inner; };
struct Obj_140843690 { char pad[0x1a]; uint8_t flag; };
struct Event_140843690 { Obj_140843690* obj; char pad[0x18]; Mid_140843690* mid; };
struct Ctx_140843690 { uint8_t* flag; Pair_140843690** pairs; };

void FUN_140560d00(uint32_t code, void* a, Event_140843690* event, void* b);

int FUN_140843690(Ctx_140843690* ctx, Event_140843690* event)
{
    if (event->obj->flag == *ctx->flag) {
        Pair_140843690* pair = *ctx->pairs;
        int result = 1;
        if (event->mid->inner == pair->first) {
            FUN_140560d00(0x86, pair->first->field88, event, pair->second);
            result = 0;
        }
        return result;
    }
    return 1;
}
}   // namespace f4m_140843690

// @f4 0x1408436f0
namespace f4m_1408436f0 {
struct Pair_1408436f0
{
    Pair_1408436f0(float a, float b) : x(a), y(b) {}

    float x, y;
};

class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Pair_1408436f0* data;       // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_1408436f0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

// Appends the pair; returns its index (0xFFFFFFFF on failure).
uint32_t FUN_1408436f0(ScrapArray_1408436f0* array, float x, float y)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(Pair_1408436f0));
    if (index != 0xffffffff)
        new (&array->data[index]) Pair_1408436f0(x, y);
    return index;
}
}   // namespace f4m_1408436f0

// @f4 0x1408437b0
namespace f4m_1408437b0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cTESForm[0x1a];
    unsigned char cFormType;
};

class TBO_InstanceData;
class BGSEquipSlot;

class Actor;

// src: PC_PDB_2019 (BGSEntryPoint::HandleEntryPoint)
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

// The object the aim model belongs to (its actor at 0x88).  src: offsets this function reads
struct AimModelOwner
{
    char cData[0x88];
    Actor* pActor;
};

// The data kept with an equipped item (the owner of its aim model at 0x20).  src: offsets this function reads
struct EquippedItemData
{
    char cData[0x20];
    AimModelOwner* pOwner;
};

// src: PC_PDB_2019 (EquippedItem, 40 bytes)
struct EquippedItem
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    const BGSEquipSlot* pEquipSlot;
    unsigned int uiEquipIndex;
    EquippedItemData* spData;
};

// What the enclosing lambda in AimModel.cpp captures: the owner to match, and the value the entry point adjusts.
struct ApplyAimEntryPointCaptures
{
    AimModelOwner* pOwner;
    float* pfValue;
};

// The lambda in AimModel.cpp that applies the perk entry point (134) for the equipped item of a type that belongs to the owner.
class lambda_40d6f3c05cccfaa51bba349557747f15
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == rcFormType)
        {
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            const ApplyAimEntryPointCaptures* pCaptures = rpCaptures;
            if (arItem.spData->pOwner == pCaptures->pOwner)
            {
                BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(134), pCaptures->pOwner->pActor, &arItem, pCaptures->pfValue);
                eResult = BSContainer::Stop;
            }
            return eResult;
        }
        return BSContainer::Continue;
    }

    const unsigned char& rcFormType;
    const ApplyAimEntryPointCaptures* const& rpCaptures;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x1408437b0
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<EquippedItem>::ForEach<lambda_40d6f3c05cccfaa51bba349557747f15>(
    const lambda_40d6f3c05cccfaa51bba349557747f15& functor) const;
}   // namespace f4m_1408437b0

// @f4 0x140843870
namespace f4m_140843870 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* FUN_140e7ace0(void* object);
void* FUN_140e7ad00(void* object);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
uint32_t FUN_1408437b0(void* object, PointerPair* pair);

uint32_t FUN_140843870(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_1408437b0(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140843870

// @f4 0x140843920
namespace f4m_140843920 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140843920 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_1408437b0(void*, void**);

int FUN_140843920(Rel140843920* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140843920* obj = (Rel140843920*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_1408437b0(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140843920

// @f4 0x1408439c0
namespace f4m_1408439c0 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* FUN_1408439c0(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_1408439c0

// @f4 0x140843a30
namespace f4m_140843a30 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* FUN_140843a30(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140843a30

// @f4 0x140843ab0
namespace f4m_140843ab0 {
struct BSTTupleFloatFloat;  // BSTTuple<float,float>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<float,float>, BSScrapArrayAllocator>
struct BSTTupleFloatFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140843ab0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatFloatArrayScrap::FUN_140843ab0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140843ab0

// @f4 0x140843ae0
namespace f4m_140843ae0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140843ae0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140843ae0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140843ae0

// @f4 0x140843b20
namespace f4m_140843b20 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d087a8[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct AimModelComponent
{
    const void** vtable;

    AimModelComponent* FUN_140843b20(uint8_t deleteFlags);
};

AimModelComponent* AimModelComponent::FUN_140843b20(uint8_t deleteFlags)
{
    vtable = DAT_142d087a8;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140843b20

// @f4 0x140843b70
namespace f4m_140843b70 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_140843b70(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140843b70

// @f4 0x140843bb0
namespace f4m_140843bb0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140843bb0(bool enable);
};

void NiCamera::FUN_140843bb0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140843bb0

// @f4 0x140843bf0
namespace f4m_140843bf0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140843bf0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140843bf0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140843bf0::FUN_140843bf0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140843bf0

// @f4 0x140843c30
namespace f4m_140843c30 {
// src: reasoned name. What the getter returns: a record whose word at +0x178 is wanted.
struct GotRecord178 {
    char unk00[0x178];
    void* field;  // 178
};

GotRecord178* FUN_14006b1f0(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x178 of the source's record.
void* FUN_140843c30(void* source)
{
    return FUN_14006b1f0(source)->field;
}
}   // namespace f4m_140843c30

// @f4 0x140843ce0
namespace f4m_140843ce0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140843ce0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140843ce0

// @f4 0x140843d30
namespace f4m_140843d30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140843d30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140843d30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140843d30* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140843d30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140843d30(void* context, Entry140843d30** item)
{
    EntryManager140843d30* manager = DAT_1458cd0a0;
    Entry140843d30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140843d30

// @f4 0x140843d80
namespace f4m_140843d80 {
// The pair of aim offsets a player component starts from.  src: reasoned name (the aim update adds this pair to a
// caller's two offsets and restores the pair from it).
struct AimOffset {
    float horizontal;
    float vertical;
};

// The per-actor aim model a player component owns; its own constructor builds it, so this unit only lays the block
// out.  src: reasoned name (the aim state the component's update walks entry by entry).
struct AimModelData {
    uint64_t unk00;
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

// The aim offsets every component starts with.
extern AimOffset DAT_145c08fd8;

// Builds the aim model that begins at the given address.
void FUN_140844820(AimModelData* aimModel);

// src: RTTI (class key AimModelPlayerComponent; its vtable holds the destroy, update and offset-add entries)
class AimModelPlayerComponent {
public:
    virtual void Destroy(bool freeMemory);
    virtual void Update(float delta);
    virtual void AddAimOffset(float* offset);

    AimModelPlayerComponent(void* owner);

    void* owner;              // 0x008, the actor that owns this component
    AimModelData aimModel;    // 0x010
    uint64_t unk90;           // 0x090
    uint64_t unk98;           // 0x098
    uint64_t unkA0;           // 0x0a0
    uint64_t unkA8;           // 0x0a8
    uint64_t unkB0;           // 0x0b0
    uint64_t unkB8;           // 0x0b8
    uint64_t unkC0;           // 0x0c0
    uint64_t unkC8;           // 0x0c8
    uint64_t unkD0;           // 0x0d0
    uint64_t unkD8;           // 0x0d8
    void* target;             // 0x0e0, the actor aimed at, released when tracking ends
    AimOffset aimOffset;      // 0x0e8, accumulated aim drift
    float aimTime;            // 0x0f0, how long the current target has been tracked
    bool tracking;            // 0x0f4
};

AimModelPlayerComponent::AimModelPlayerComponent(void* owner) : owner(owner)
{
    FUN_140844820(&aimModel);
    target = 0;
    aimOffset = DAT_145c08fd8;
    aimTime = 0.0f;
    tracking = false;
}
}   // namespace f4m_140843d80
