// src/f4staging/f4blk_140640000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x140641000
namespace f4m_140641000 {
extern "C" void* FUN_1403b49a0(void* self);

struct Cell_140641000 {
    uint8_t unk00[0xB8];
    void* cell;
};

extern "C" void* FUN_140641000(Cell_140641000* self)
{
    if (self != nullptr) {
        void* cell = self->cell;
        if (cell != nullptr) {
            void* world = FUN_1403b49a0(cell);
            if (world != nullptr) {
                void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(world) + 0x160);
                if (p != nullptr) {
                    return reinterpret_cast<uint8_t*>(p) - 0x10;
                }
            }
        }
    }
    return nullptr;
}
}   // namespace f4m_140641000

// @f4 0x140641050
namespace f4m_140641050 {
// The state object reached through the owner's slot at 0xe0.  src: reasoned name
struct TargetState {
    char pad00[0x1a];
    uint8_t kind;  // 0x1a
};

// The owner of one target state.  src: reasoned name
struct TargetOwner {
    char pad00[0xe0];
    TargetState* target;  // 0xe0
};

extern "C" bool FUN_140328bd0(void* arg, TargetOwner* owner);

// Hands the check to the target's own handler for the interactive kind, otherwise succeeds.  src: reasoned name
bool TargetOwner_Check(TargetOwner* owner, void* arg)
{
    if (owner->target->kind == 0x1b)
        return FUN_140328bd0(arg, owner);
    return true;
}
}   // namespace f4m_140641050

// @f4 0x1406411d0
namespace f4m_1406411d0 {
// src: PC_PDB_2019 0x1406411d0
// static void TESTrapListener::Revert() (Shared/Havok/TESTrapListener.cpp): under the active-trigger lock, forgets
// every active trap trigger.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class ActiveTriggers
{
public:
    // src: PC_PDB_2019 (ActiveTriggers::TrapTriggerInfo, reduced)
    struct TrapTriggerInfo
    {
        void* pTrap;                       // 00
        BSTSmallArray<void*, 1> TargetsA;  // 08
        char unk20[0x28 - 0x20];
    };
};

extern BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> DAT_1459db860;   // the active trap triggers
extern BSSpinLock DAT_1459db878;                                                         // their lock

// src: PC_PDB_2019 (TESTrapListener, reduced)
class TESTrapListener
{
public:
    static void Revert();
};

void TESTrapListener::Revert()
{
    DAT_1459db878.Lock();
    DAT_1459db860.Clear(true);
    DAT_1459db878.Unlock();
}
}   // namespace f4m_1406411d0

// @f4 0x1406412a0
namespace f4m_1406412a0 {
class TESObjectREFR;
class hknpBSWorld;
class ZoneEntry;

struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    uint32_t uiHandle;
};

template <class T, class H>
class BSPointerHandle : public H
{
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;                    // +0x00
        uint32_t m_shapeKey;                    // +0x04
        uint16_t m_shapeMaterialId;             // +0x08
        uint32_t m_shapeCollisionFilterInfo;    // +0x0c
        uint64_t m_shapeUserData;               // +0x10
    };

    char m_position[0x10];              // 0x00 hkVector4f
    char m_normal[0x10];                // 0x10 hkVector4f
    float m_fraction;                   // 0x20 hkPadSpu<float>
    BodyInfo m_queryBodyInfo;           // 0x28
    BodyInfo m_hitBodyInfo;             // 0x40
    uint32_t m_queryType;               // 0x58
    uint32_t m_hitResult;               // 0x5c
};

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t formType;                   // 0x1a
};

class TESObjectREFR : public TESForm
{
public:
    ObjectRefHandle GetHandle();

    char pad1b[0xe0 - 0x1b];
    TESForm* pObjectReference;          // 0xe0 (data.objectReference)
};

class TESObjectACTI
{
public:
    static bool GetCanInteract(TESObjectREFR& arActivator, TESObjectREFR& arActionRef);
};

namespace TESHavokUtilities
{
TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

class bhkWorld
{
public:
    char pad00[0x60];
    hknpBSWorld* pWorld;                // 0x60
};

class BGSZoneTargetListener
{
public:
    virtual ~BGSZoneTargetListener();
    ZoneEntry* AddZoneTargetPair(const hknpBSWorld& arWorld, const hknpCollisionResult& arCollision, ObjectRefHandle aZone, ObjectRefHandle aTarget, unsigned int auiFlags, bool abAdded);

    void* pad08;
};

class bhkTrapListener
{
public:
    virtual ~bhkTrapListener();
protected:
    virtual bool contactPointAddedCallback(const hknpCollisionResult& arCollision) = 0;
public:
    bhkWorld* pWorld;                   // 0x08
};

class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener
{
protected:
    virtual bool contactPointAddedCallback(const hknpCollisionResult& arCollision);
public:
    bool bForceUpdateAll;               // 0x20
};

// src: PC_PDB_2019 0x1406412a0
bool TESTrapListener::contactPointAddedCallback(const hknpCollisionResult& arCollision)
{
    const hknpBSWorld& world = *pWorld->pWorld;
    TESObjectREFR* pTrap = TESHavokUtilities::FindBodyIdRef(world, arCollision.m_hitBodyInfo.m_bodyId);
    TESObjectREFR* pTarget = TESHavokUtilities::FindBodyIdRef(world, arCollision.m_queryBodyInfo.m_bodyId);
    bool bResult = false;
    if (pTrap && pTarget) {
        TESObjectREFR* pActor = pTarget->formType == 0x41 ? pTarget : 0;
        if (pActor && (pTrap->pObjectReference->formType != 0x1b || TESObjectACTI::GetCanInteract(*pTarget, *pTrap)))
            bResult = AddZoneTargetPair(world, arCollision, pTrap->GetHandle(), pTarget->GetHandle(), 0, true) != 0;
    }
    return bResult;
}
}   // namespace f4m_1406412a0

// @f4 0x140641510
namespace f4m_140641510 {
// src: PC_PDB_2019 0x140641510
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {};

// src: Havok body and material layouts
class hknpBody {
public:
    hkTransformf m_transform;
    std::aligned_storage<48, 16>::type m_collisionState;
    uint16_t m_materialId;
    std::aligned_storage<16, 16>::type m_motionState;
};

class hknpMaterial {
public:
    std::aligned_storage<16, 8>::type m_surfaceProperties;
    uint8_t m_triggerType;
    std::aligned_storage<56, 8>::type m_responseProperties;
};

class hknpMaterialLibrary {
public:
    const hknpMaterial& getEntry(uint16_t id) const { return m_entries[id]; }

    std::aligned_storage<40, 8>::type m_libraryState;
    const hknpMaterial* m_entries;
};

// src: PC_PDB_2019 0x1414b2500, 0x1414b2640
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: PC_PDB_2019 0x1416a52e0
class hkSignal {
public:
    hkBool unsubscribeInternal(void* object, const void* callback, int callbackSize);
};

template <class Arg1, class Arg2>
class hkSignal2 : public hkSignal {
public:
    template <class Object, class Callback>
    bool hasSubscription(Object* object, Callback callback);

    void unsubscribe(void* object, void (*callback)(Arg1, Arg2)) {
        unsubscribeInternal(object, &callback, sizeof(callback));
    }
};

struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> {};

// src: PC_PDB_2019 0x1414c1bb0
struct hknpEventType {
    enum Enum { CONTACT };
};

class hknpWorld {
public:
    const hknpBody& getBody(hknpBodyId id) const {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody& body = m_bodies[static_cast<int>(id.value())];
        m_threadSafetyCheck.releaseReadAccess();
        return body;
    }

    const hknpMaterialLibrary* getMaterialLibrary() const {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpMaterialLibrary* library = m_materialLibrary;
        m_threadSafetyCheck.releaseReadAccess();
        return library;
    }

    hknpEventSignal& getEventSignal(hknpEventType::Enum eventType, hknpBodyId id);

    std::aligned_storage<32, 8>::type m_worldObjectState;
    hknpBody* m_bodies;
    std::aligned_storage<1440, 8>::type m_simulationState;
    const hknpMaterialLibrary* m_materialLibrary;
    std::aligned_storage<192, 8>::type m_libraryAndDispatchState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpBSWorld : public hknpWorld {};

// src: PC_PDB_2019 0x140640ae0, 0x140641850, 0x1406426a0
class TESObjectREFR;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};

namespace ActiveTriggers {
void ContactEvent(const hknpEventHandlerInput& input, const hknpEvent& event);

struct TrapBodiesStorage {
    uint32_t capacity;
    union {
        hknpBodyId* heapBodies;
        uint32_t inlineBodies[2];
    };
};

struct TrapTriggerInfo {
    BSPointerHandle<TESObjectREFR> trigger;
    TrapBodiesStorage bodiesStorage;
    uint32_t bodyCount;
    uint64_t triggerState;

    int FindBody(hknpBodyId id) const {
        int found = -1;
        for (uint32_t index = 0; index < bodyCount && found == -1; ++index) {
            const uint32_t* bodies = bodiesStorage.inlineBodies;
            if ((bodiesStorage.capacity & 0x80000000) == 0)
                bodies = reinterpret_cast<const uint32_t*>(bodiesStorage.heapBodies);
            if (bodies[index] == id.value())
                found = index;
        }
        return found;
    }
};

class TrapTriggerInfoArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const TrapTriggerInfo* begin() const {
        const auto* first = static_cast<const TrapTriggerInfo*>(data);
        if (!size)
            first = nullptr;
        return first;
    }

    const TrapTriggerInfo* end() const {
        if (!size)
            return nullptr;
        return static_cast<const TrapTriggerInfo*>(data) + size;
    }
};
}

extern ActiveTriggers::TrapTriggerInfoArray DAT_1459db860;
extern BSSpinLock DAT_1459db878;

// src: PC_PDB_2019 0x141b13830, 0x141b138a0
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    void* scrapHeap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    explicit BSTObjectArenaScrapAlloc(uint32_t alignment) : allocationCount(0), alignment(alignment) {}

    void* Allocate(unsigned int bytes) const;

    uint32_t allocationCount;
    uint32_t alignment;
};

// src: PC_PDB_2019 0x1400ab100, 0x1403dded0
template <class T>
class BSTScrapSet {
public:
    struct Entry;
};

template <class Key, class Value, class Entry, class Allocator, int NodeSize, int Flags>
class BSTBTreePolicy : public Allocator {
public:
    struct Node {
        std::aligned_storage<32, 8>::type keys;
        Node* child;
        std::aligned_storage<64, 8>::type entries;
        uint32_t count;
    };

    BSTBTreePolicy() : Allocator(8), root(0), lastNode(0) {
        Node* node = static_cast<Node*>(this->Allocate(NodeSize));
        node->count = 0;
        node->child = 0;
        root = node;
    }

    bool SetAtImpl(const Key& key, const Value& value);

    Node* root;
    Node* lastNode;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSTBTreePolicy<ObjectRefHandle, ObjectRefHandle, BSTScrapSet<ObjectRefHandle>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> TriggerSet;

// src: PC_PDB_2019 0x140642cc0
struct RemoveBodyFromTrigger {
    const hknpBody& body;
};

template <class Callback>
struct TriggerVisitor {
    const Callback& callback;
};

void FUN_140642cc0(TriggerSet::Node* node, const void* visitor);
void FUN_1400ab100(TriggerSet* set);

// src: PC_PDB_2019 0x140641510
class TESTrapListener {
protected:
    virtual void onBodyRemovedSignalImpl(hknpBSWorld* apWorld, hknpBodyId aBodyID);
};

// src: PC_PDB_2019 0x140641510
void TESTrapListener::onBodyRemovedSignalImpl(hknpBSWorld* apWorld, hknpBodyId aBodyID) {
    const hknpBody& body = apWorld->getBody(aBodyID);
    const hknpMaterialLibrary* materials = apWorld->getMaterialLibrary();
    if (materials->getEntry(body.m_materialId).m_triggerType != 0) {
        hknpEventSignal& signal = apWorld->getEventSignal(hknpEventType::CONTACT, aBodyID);
        if (signal.hasSubscription(static_cast<void*>(0), ActiveTriggers::ContactEvent))
            signal.unsubscribe(0, ActiveTriggers::ContactEvent);
    }

    DAT_1459db878.Lock();
    TriggerSet triggerSet;
    auto entry = DAT_1459db860.begin();
    const auto end = DAT_1459db860.end();
    for (; entry != end; ++entry) {
        if (entry->FindBody(aBodyID) != -1)
            triggerSet.SetAtImpl(entry->trigger, entry->trigger);
    }

    const RemoveBodyFromTrigger removeBody = {body};
    TriggerVisitor<RemoveBodyFromTrigger> visitor = {removeBody};
    if (triggerSet.root)
        FUN_140642cc0(triggerSet.root, &visitor);
    FUN_1400ab100(&triggerSet);
    DAT_1459db878.Unlock();
}
}   // namespace f4m_140641510

// @f4 0x140641740
namespace f4m_140641740 {
struct hknpBodyId
{
    int m_serialAndIndex;
};

struct hknpEventHandlerInput;
struct hknpEvent;

namespace hknpEventType
{
    enum Enum
    {
        kContactImpulse = 0
    };
}

namespace ActiveTriggers
{
    void ContactEvent(const hknpEventHandlerInput& input, const hknpEvent& event);
}

template <class A, class B>
class hkSignal2
{
public:
    struct Slot;

    template <class T, class Fn>
    bool hasSubscription(T* object, Fn func);

    template <class Fn>
    Slot* subscribe(Fn func, const char* name);
};

struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>
{
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned int unk40;
    unsigned int m_collisionFilterInfo;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned short m_materialId;
    unsigned short unk72;
    unsigned int unk74;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
};

struct hknpMaterial
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned char m_triggerType;
    unsigned char unk11;
    unsigned short unk12;
    unsigned int unk14;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
};

struct hknpMaterialPalette
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    hknpMaterial* m_entries;
};

struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

class hknpWorld
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    hknpBody* m_bodies;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    unsigned long long unk5c0;
    hknpMaterialPalette* m_materialPalette;
    unsigned long long unk5d0;
    unsigned long long unk5d8;
    unsigned long long unk5e0;
    unsigned long long unk5e8;
    unsigned long long unk5f0;
    unsigned long long unk5f8;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId bodyId)
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[bodyId.m_serialAndIndex];
    }

    const hknpMaterialPalette* getMaterialPalette()
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_materialPalette;
    }
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
};

class hknpBSWorld : public hknpWorld
{
};

class bhkCollisionFilter
{
public:
    Block64 blk000;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    unsigned long long unk380;
    unsigned long long unk388;
    unsigned long long unk390;
    unsigned long long unk398;
    unsigned long long m_trapLayerMask;
};

extern bhkCollisionFilter* DAT_1458e0ad8;

class TESTrapListener
{
protected:
    virtual void onBodyAddedSignalImpl(hknpBSWorld* apWorld, hknpBodyId aBodyID);
};

// src: PC_PDB_2019 0x140641740
void TESTrapListener::onBodyAddedSignalImpl(hknpBSWorld* apWorld, hknpBodyId aBodyID)
{
    const hknpBody& body = apWorld->getBody(aBodyID);
    const hknpMaterialPalette* palette = apWorld->getMaterialPalette();
    if (palette->m_entries[body.m_materialId].m_triggerType != 0)
    {
        unsigned int filterInfo = body.m_collisionFilterInfo;
        hknpEventSignal& signal = apWorld->getEventSignal(hknpEventType::kContactImpulse, aBodyID);
        unsigned int layer = filterInfo & 0x7f;
        if ((DAT_1458e0ad8->m_trapLayerMask & (1ULL << layer)) != 0)
        {
            if (!signal.hasSubscription<void>(0, &ActiveTriggers::ContactEvent))
            {
                signal.subscribe(&ActiveTriggers::ContactEvent, "TrapListener");
            }
        }
    }
}
}   // namespace f4m_140641740

// @f4 0x140641850
namespace f4m_140641850 {
struct Value
{
    uint32_t component1;
    uint32_t component2;
};

bool FUN_140641850(const Value& left, const Value& right)
{
    return (left.component2 == right.component2)
        && (left.component1 == right.component1);
}
}   // namespace f4m_140641850
