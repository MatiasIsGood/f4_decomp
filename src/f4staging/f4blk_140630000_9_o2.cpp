// src/f4staging/f4blk_140630000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "hknpCollisionTypes.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140639000
namespace f4m_140639000 {
struct hknpBodyId
{
    hknpBodyId() throw() {}
    unsigned int m_serialAndIndex;
};

struct hknpEventHandlerInput;
struct hknpEvent;

class hkBool
{
public:
    hkBool() throw() {}
    char m_bool;
};

struct hkSignal
{
    hkBool unsubscribeInternal(void* object, const void* f, int size);

    template <typename F>
    hkBool unsubscribe(void* object, F f)
    {
        return unsubscribeInternal(object, &f, sizeof(f));
    }
};

struct hknpEventSignal : public hkSignal {};

struct hknpEventType
{
    enum Enum { TYPE_0 = 0, TYPE_12 = 12 };
};

class hknpWorld
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type);
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId id);
};

class bhkNPCollisionObject
{
public:
    virtual ~bhkNPCollisionObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    hknpBodyId GetBodyId() const;
};

class TESObjectCELL;
class hknpBSWorld : public hknpWorld {};

extern bhkNPCollisionObject* DAT_1459db700[6];
void FUN_140639230(const hknpEventHandlerInput&, const hknpEvent&);

class LoadedAreaBound : public NiRefObject
{
public:
protected:
    void ClearBound(unsigned int aiIndex);
    static void ContactEvent(const hknpEventHandlerInput&, const hknpEvent&);

public:
    char pad[0x20];
    TESObjectCELL* pCurrentCell;
    hknpBSWorld* pWorld;
    bool bRecomputeBounds;
};

// src: PC_PDB_2019 0x140639000
void LoadedAreaBound::ClearBound(unsigned int aiIndex)
{
    if (aiIndex >= 6)
        return;
    bhkNPCollisionObject*& slot = DAT_1459db700[aiIndex];
    if (slot)
    {
        hknpEventSignal& contact = pWorld->getEventSignal(hknpEventType::TYPE_0, slot->GetBodyId());
        contact.unsubscribe(0, &LoadedAreaBound::ContactEvent);
        hknpEventSignal& other = pWorld->getEventSignal(hknpEventType::TYPE_12);
        other.unsubscribe(0, &FUN_140639230);
        slot->Slot47();
        delete slot;
        slot = 0;
    }
}
}   // namespace f4m_140639000

// @f4 0x140639230
namespace f4m_140639230 {
struct hknpEventHandlerInput;

struct hknpEvent
{
    uint64_t unk00;
};

struct hknpUnaryBodyEvent : public hknpEvent
{
    hknpBodyId bodyId;   // 0x08
};

struct BSTSetKeyValuePolicy;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, unsigned int MinimumSize> struct BSTScatterTableTraits;
template <class Key, class Value, class KeyValuePolicy> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Traits>
class BSTScatterTableBase
{
protected:
    bool SetAtImpl(const hknpBodyId& key, const hknpBodyId& value);
};

class BodyIdSet :
    public BSTScatterTableBase<
        BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> >, 8> >
{
public:
    bool Insert(const hknpBodyId& bodyId) { return SetAtImpl(bodyId, bodyId); }
};

extern BodyIdSet DAT_143718758;   // the bodies that left the loaded area

class LoadedAreaBound
{
protected:
    static void BroadphaseExit(const hknpEventHandlerInput& input, const hknpEvent& event);
};

// src: STRING "LoadedAreaBound::BroadphaseExit" (the name under which LoadedAreaBound::Create subscribes it to the physics event)
// Remembers a body that has left the bounds of the loaded area.
void LoadedAreaBound::BroadphaseExit(const hknpEventHandlerInput& input, const hknpEvent& event)
{
    DAT_143718758.Insert(static_cast<const hknpUnaryBodyEvent&>(event).bodyId);
}
}   // namespace f4m_140639230

// @f4 0x140639250
namespace f4m_140639250 {
// src: PC_PDB_2019 0x140639250
// LoadedAreaBound::ComputeSpeedReflector: speed scale to apply to a body hitting one of the bound walls.

struct hknpBodyId
{
	unsigned int m_serialAndIndex;
	bool operator==(const hknpBodyId& arOther) const { return m_serialAndIndex == arOther.m_serialAndIndex; }
};

class hknpBody
{
public:
	char m_transform[0x60];
	hknpBodyId m_id;
};

class bhkNPCollisionObject
{
public:
	hknpBody* AccessBody();
};

class LoadedAreaBound
{
protected:
	hkVector4f ComputeSpeedReflector(const hknpBodyId& arBoundId) const;
};

extern __m128 DAT_142c5b760;                       // (1,1,1,1)
extern bhkNPCollisionObject* DAT_1459db700[6];     // the six bound walls

hkVector4f LoadedAreaBound::ComputeSpeedReflector(const hknpBodyId& arBoundId) const
{
	hkVector4f reflector;
	reflector.m_quad = DAT_142c5b760;
	hknpBodyId id = arBoundId;
	bhkNPCollisionObject** ppWall = DAT_1459db700;
	for (; ppWall != DAT_1459db700 + 6; ++ppWall)
	{
		if (*ppWall && (*ppWall)->AccessBody()->m_id == id)
			break;
	}
	switch (ppWall - DAT_1459db700)
	{
	case 0:
	case 1:
		reflector.m_quad.m128_f32[2] = -0.3f;
		break;
	case 2:
	case 5:
		reflector.m_quad.m128_f32[1] = -0.3f;
		break;
	case 3:
	case 4:
		reflector.m_quad.m128_f32[0] = -0.3f;
		break;
	}
	return reflector;
}
}   // namespace f4m_140639250

// @f4 0x140639350
namespace f4m_140639350 {
struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

// The handle of a physics body.
struct hknpBodyId : public hknpBodyIdBase {
};

// A physics body.
class hknpBody {
public:
    enum FlagsEnum {
        IS_STATIC = 1,
        IS_DYNAMIC = 2
    };

    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(IS_STATIC | IS_DYNAMIC); }

    char unk00[0x40];
    hkFlags<FlagsEnum, hkUint32> m_flags;
    char unk44[0x4C];
};

class hknpWorld;
class hknpMotionManager;

// Owns the bodies of a physics world.
class hknpBodyManager {
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
};

// A physics world.
class hknpWorld : public hkReferencedObject {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.isValid() && bodyId.value() < static_cast<hkUint32>(m_bodyManager.m_bodies.getCapacity())
            && m_bodyManager.m_bodies[bodyId.value()].isValid();
    }

    hknpBodyManager m_bodyManager;
};

// Guards a world against access from two threads at once.
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// The game's physics world.
class hknpBSWorld : public hknpWorld {
public:
    // Holds read access to a world for the length of a scope.
    struct ReadAccessScope {
        ReadAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
        ~ReadAccessScope() { rCheck.releaseReadAccess(); }
        hknpThreadSafetyCheck& rCheck;
    };

    // True when the id names a body that is in the world; the test is made with read access held.
    __forceinline hkBool32 IsBodyValid(hknpBodyId aBodyId) const
    {
        ReadAccessScope lock(worldLock);
        return isBodyValid(aBodyId);
    }

    char unk30[0x660];
    mutable hknpThreadSafetyCheck worldLock;
};

template <class T>
class hkLocalArray : public hkArray<T> {
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The invisible walls around the loaded area.
class LoadedAreaBound {
public:
    struct WarpBodyFunctor;

protected:
    bool WarpPhysicsBody(const hknpBSWorld& arWorld, hknpBodyId aBodyId, hkLocalArray<hknpBodyId>& arWarpedBodies);

    char unk00[0x38];
    hknpBSWorld* pWorld;
};

// Warps one body, unless it was warped already or is no longer in the world.
struct LoadedAreaBound::WarpBodyFunctor {
    BSContainer::ForEachResult operator()(hknpBodyId aBodyId) const;

    hkLocalArray<hknpBodyId>& rWarpedBodies;
    LoadedAreaBound* pBound;
};

// src: PC_PDB_2019 0x140639350
BSContainer::ForEachResult LoadedAreaBound::WarpBodyFunctor::operator()(hknpBodyId aBodyId) const
{
    if (rWarpedBodies.indexOf(aBodyId) == -1) {
        if (pBound->pWorld->IsBodyValid(aBodyId)) {
            pBound->WarpPhysicsBody(*pBound->pWorld, aBodyId, rWarpedBodies);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140639350

// @f4 0x140639430
namespace f4m_140639430 {
struct Target;

struct Item;

// The state the visitor fills in: the largest scaled value seen so far is kept at +0x18.
struct VisitState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float maxValue;
};

Target* FUN_140095130(void* handle);
void FUN_14005c3f0(Target* target, VisitState* state);
bool FUN_1403b6c80(Item* item, float* value);

extern float DAT_1459db74c;

struct ItemVisitor {
    VisitState* state;

    int FUN_140639430(Item* const& entry);
};

// Visits one item: passes its target to the state, then raises the state's maximum to the item's scaled value.
int ItemVisitor::FUN_140639430(Item* const& entry)
{
    Item* item = entry;
    if (item) {
        void* handle = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(item) + 0x48);
        Target* target = FUN_140095130(handle);
        if (target)
            FUN_14005c3f0(target, state);
        float value = 0.0f;
        if (FUN_1403b6c80(item, &value)) {
            float scaled = DAT_1459db74c * value;
            state->maxValue = (scaled > state->maxValue) ? scaled : state->maxValue;
        }
    }
    return 1;
}
}   // namespace f4m_140639430

// @f4 0x1406394d0
namespace f4m_1406394d0 {
struct Object;
struct Result0;

struct Object
{
	unsigned int u0;
};

struct Result0
{
	char pad00[0x60];
	unsigned int u60;
};

Result0* FUN_141d7f710(unsigned __int64);

unsigned char FUN_1406394d0(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1)
	{
	unsigned int v0 = apThis->u0;
	Result0* r0 = FUN_141d7f710(auiArg1);
	Result0* v1 = r0;
	if (r0->u60 == v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1406394d0

// @f4 0x140639520
namespace f4m_140639520 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140639520(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140639520

// @f4 0x1406395a0
namespace f4m_1406395a0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1406395a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1406395a0

// @f4 0x140639670
namespace f4m_140639670 {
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

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140639670(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140639670

// @f4 0x1406396c0
namespace f4m_1406396c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406396c0(ManagedObject* const& object)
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
}   // namespace f4m_1406396c0

// @f4 0x140639740
namespace f4m_140639740 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140639740(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140639740

// @f4 0x140639760
namespace f4m_140639760 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140639760(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140639760

// @f4 0x140639790
namespace f4m_140639790 {
extern "C" void* FUN_140095130(void* value);
extern "C" void FUN_14005c3f0(void* component, void* state);
extern "C" bool FUN_1403b6c80(void* object, float* value);

extern "C" float DAT_1459db74c;

// A reference-counted object in the array.  src: reasoned name
struct ElementObject
{
    uint8_t m_auGap00[0x48];
    void* m_pField48;  // 0x48
};

// One 16-byte array element.  src: reasoned name
#pragma pack(push, 1)
union Element
{
    struct Fields
    {
        ElementObject* m_pObject;  // 0x00
        uint64_t m_uField08;       // 0x08
    } m_kFields;
    __m128 m_v;
};
#pragma pack(pop)

// The shared state the values are written to.  src: reasoned name
struct SharedState
{
    uint8_t m_auGap00[0x18];
    float m_fField18;  // 0x18
};

// The holder of the shared state.  src: reasoned name
struct StateHolder
{
    SharedState* m_pState;  // 0x00
};

// The array of elements.  src: reasoned name
struct ElementArray
{
    Element* m_pData;     // 0x00
    uint32_t m_uCapacity; // 0x08
    uint32_t m_uPad0c;    // 0x0c
    uint32_t m_uCount;    // 0x10
};

// src: reasoned name — updates the shared state from the array elements.
int32_t FUN_140639790(ElementArray* self, StateHolder* holder)
{
    Element* end = NULL;
    Element* begin = end;
    if (self->m_uCount)
        begin = self->m_pData;
    if (self->m_uCount)
        end = self->m_pData + self->m_uCount;

    if (begin == end)
        return 1;

    for (Element* position = begin; position != end; ++position)
    {
        __m128 raw = _mm_loadu_ps((const float*)position);
        ElementObject* object = (ElementObject*)(uintptr_t)_mm_cvtsi128_si64(_mm_castps_si128(raw));
        if (object)
        {
            void* component = FUN_140095130(object->m_pField48);
            if (component)
                FUN_14005c3f0(component, holder->m_pState);

            float value = 0.0f;
            if (FUN_1403b6c80(object, &value))
            {
                SharedState* state = holder->m_pState;
                float scaled = value * DAT_1459db74c;
                float current = state->m_fField18;
                state->m_fField18 = (scaled > current) ? scaled : current;
            }
        }
    }

    return 1;
}
}   // namespace f4m_140639790

// @f4 0x140639860
namespace f4m_140639860 {
extern "C" uint32_t FUN_140639350(void* visitor, uint32_t key);

struct _140639860_Entry {
    uint32_t key;
    uint32_t padKey;
    _140639860_Entry* next;
};

struct _140639860_Iter {
    _140639860_Entry* cur;
    _140639860_Entry* end;

    _140639860_Iter(_140639860_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140639860_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _140639860_Entry* entries;

    _140639860_Iter Begin() const {
        return _140639860_Iter(entries, cap);
    }

    _140639860_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _140639860_TraverseEntries(_140639860_Table* table, void* visitor) {
    _140639860_Iter it = table->Begin();
    _140639860_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_140639350(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_140639860

// @f4 0x140639900
namespace f4m_140639900 {
extern "C" uint32_t FUN_140639350(void* visitor, uint32_t key);

struct _140639900_Entry {
    uint32_t key;
    uint32_t padKey;
    _140639900_Entry* next;
};

struct _140639900_Iter {
    _140639900_Entry* cur;
    _140639900_Entry* end;

    _140639900_Iter(_140639900_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140639900_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140639900_Entry* entries;

    _140639900_Iter Begin() const {
        return _140639900_Iter(entries, cap);
    }

    _140639900_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _140639900_TraverseEntries(_140639900_Table* table, void** visitorPtr) {
    _140639900_Iter it = table->Begin();
    _140639900_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_140639350(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_140639900

// @f4 0x1406399b0
namespace f4m_1406399b0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_1406399b0(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1406399b0

// @f4 0x140639a70
namespace f4m_140639a70 {
struct ScatterEntry_140639a70 {
    uint32_t key;
    ScatterEntry_140639a70* next;

    ScatterEntry_140639a70(const uint32_t& newKey, ScatterEntry_140639a70* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140639a70;
extern ScatterEntry_140639a70* FUN_14063a5a0(ScatterTable_140639a70* table, ScatterEntry_140639a70* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140639a70 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140639a70* sentinel;

    bool SetAt(ScatterEntry_140639a70* entries, uint32_t hash, const uint32_t* key, const uint32_t* unusedVal);
};

// src: PC_PDB_2019 0x140639a70
bool ScatterTable_140639a70::SetAt(ScatterEntry_140639a70* entries, uint32_t hash, const uint32_t* key, const uint32_t* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry_140639a70* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140639a70(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140639a70* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140639a70* freeEntry = FUN_14063a5a0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140639a70* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140639a70(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140639a70), entry, sizeof(ScatterEntry_140639a70));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140639a70(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140639a70

// @f4 0x140639ba0
namespace f4m_140639ba0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140639a70(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14063a720(Object* object);

// Retries an operation until it succeeds.
void FUN_140639ba0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140639a70(object, object->field_20, value, id, arg, extra))
        FUN_14063a720(object);
}
}   // namespace f4m_140639ba0

// @f4 0x140639c30
namespace f4m_140639c30 {
struct Info_140639c30 {
    char pad[0x60];
    uint32_t id;
};

struct Elem_140639c30;
Info_140639c30* FUN_141d7f710(Elem_140639c30* e);

struct Pred_140639c30 {
    uint32_t key;
    bool operator()(Elem_140639c30* e) const
    {
        return e && FUN_141d7f710(e)->id == key;
    }
};

static inline bool Test_140639c30(Pred_140639c30 p, Elem_140639c30* e) { return p(e); }
Elem_140639c30** FUN_140639c30(Elem_140639c30** first, Elem_140639c30** last, Pred_140639c30 pred)
{
    for (; first != last; ++first) {
        if (Test_140639c30(pred, *first))
            break;
    }
    return first;
}
}   // namespace f4m_140639c30

// @f4 0x140639d00
namespace f4m_140639d00 {
struct Object_140639d00
{
    char pad00[0x60];
    uint32_t id;    // 0x60
};

Object_140639d00* FUN_141d7f710(void* item);

struct MatchId_140639d00
{
    uint32_t id;
    bool operator()(void* item) const { return item && FUN_141d7f710(item)->id == id; }
};

// std::find_if-style search.
template <class It, class Pred>
It FindIf_140639d00(It first, It last, Pred pred)
{
    for (; first != last; ++first)
        if (pred(*first))
            break;
    return first;
}

void** FUN_140639d00(void** first, void** last, MatchId_140639d00 pred)
{
    return FindIf_140639d00(first, last, pred);
}
}   // namespace f4m_140639d00

// @f4 0x140639d60
namespace f4m_140639d60 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_140639d60(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_140639d60

// @f4 0x140639f00
namespace f4m_140639f00 {
struct BSTTupleHknpBodyIdHknpBodyId;  // BSTTuple<hknpBodyId,hknpBodyId>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140639f00();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleHknpBodyIdHknpBodyIdArray::FUN_140639f00()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140639f00

// @f4 0x140639f50
namespace f4m_140639f50 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void FUN_14063a6a0(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_140639f50(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_14063a6a0(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140639f50
