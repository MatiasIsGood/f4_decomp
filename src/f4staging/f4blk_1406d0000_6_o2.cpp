// src/f4staging/f4blk_1406d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1406d6070
namespace f4m_1406d6070 {
extern void* DAT_142c4a948;
extern uint32_t FUN_141b10d80(void* pArrayBase, void* pFunctor, uint32_t nCapacity, uint32_t nElemSize);

struct Functor_1406d6070 {
    void* m_o0;
    void* m_o8;
};

struct Array_1406d6070 {
    uint32_t* m_o0;
    uint32_t m_o8;
    uint32_t m_oc;
    uint32_t m_o10;
};

struct Obj_1406d6070 {
    uint8_t m_o0[0x40];
    Array_1406d6070 m_o40;
};

void FUN_1406d6070(Obj_1406d6070* pThis, const uint32_t* pVal) {
    Array_1406d6070* pArr = &pThis->m_o40;
    uint32_t found = static_cast<uint32_t>(-1);
    uint32_t size = pArr->m_o10;
    for (uint32_t i = 0; i < size && found == static_cast<uint32_t>(-1); ++i) {
        if (pArr->m_o0[i] == *pVal) {
            found = i;
        }
    }
    if (found == static_cast<uint32_t>(-1)) {
        Functor_1406d6070 functor;
        functor.m_o0 = &DAT_142c4a948;
        functor.m_o8 = pArr;
        uint32_t idx = FUN_141b10d80(&pArr->m_o10, &functor, pArr->m_o8, 4);
        if (idx != static_cast<uint32_t>(-1)) {
            uint32_t* pDst = pArr->m_o0 + idx;
            if (pDst) {
                *pDst = *pVal;
            }
        }
    }
}
}   // namespace f4m_1406d6070

// @f4 0x1406d6110
namespace f4m_1406d6110 {
class TESObjectREFR;

template <uint32_t IndexBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    uint32_t value;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleT {
public:
    bool operator==(const BSPointerHandle& other) const {
        return this->value == other.value;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:

    uint32_t Find(const T& item) const {
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFFu; ++i) {
            if (static_cast<const T*>(data)[i] == item) {
                found = i;
            }
        }
        return found;
    }
    void RemoveFastUnchecked(uint32_t index, uint32_t count = 1) {
        uint32_t tail = size - index - 1;
        uint32_t toMove = (tail < count) ? tail : count;
        MoveItems(data, index, size - toMove, toMove, sizeof(T));
        size -= count;
    }

};

class BGSProcedureFleeExecState {
public:
    uint64_t vtable;
    const void* pLocation;
    void* pTravelExecState;
    void* spRequest;
    float pFleePoint[3];
    float fFleeDist;
    float fFleeDestinationRadius;
    float fAvoidNodeRadius;
    float fDialogueTimer;
    float fMaxDistRemaining;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> AvoidRefsA;

protected:
    void RemoveAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
};

// src: PC_PDB_2019 0x1406d6110
void BGSProcedureFleeExecState::RemoveAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {

    uint32_t index = AvoidRefsA.Find(ahRef);
    if (index < AvoidRefsA.size) {
        AvoidRefsA.RemoveFastUnchecked(index, 1);
    }

}
}   // namespace f4m_1406d6110

// @f4 0x1406d61a0
namespace f4m_1406d61a0 {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

// An object whose low 10 flag bits count something at +0x28.  src: reasoned name
struct Target {
    char unknown000[0x28];
    uint32_t flags;
};

extern Handle DAT_1438cce04;
void FUN_14000a8a0(Handle* handle, Target* target);

// An object holding a handle at +0x5c.  src: reasoned name
struct HandleHolder {
    char unknown000[0x5c];
    Handle handle;

    void FUN_1406d61a0(Target* target);
};

// Stores the target's handle, or the null handle for a target with no low flag bits.
void HandleHolder::FUN_1406d61a0(Target* target)
{
    HandleHolder* self = this;
    if (target && !(target->flags & 0x3ff)) {
        self->handle = DAT_1438cce04;
    } else {
        Handle made;
        FUN_14000a8a0(&made, target);
        self->handle = made;
    }
}
}   // namespace f4m_1406d61a0

// @f4 0x1406d61f0
namespace f4m_1406d61f0 {
extern "C" uint32_t DAT_1438cce04;
extern "C" void FUN_14000a8a0(uint32_t* out);

struct Cls_1406d61f0 {
    uint8_t unk00[0x58];
    uint32_t field58;
};

extern "C" void FUN_1406d61f0(Cls_1406d61f0* self, void* obj)
{
    uint32_t value;
    if (obj != nullptr && (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x28) & 0x3FF) == 0) {
        value = DAT_1438cce04;
    } else {
        FUN_14000a8a0(&value);
    }
    self->field58 = value;
}
}   // namespace f4m_1406d61f0

// @f4 0x1406d6460
namespace f4m_1406d6460 {
struct TESObjectCELL;  // src: RTTI
struct NiAVObject;     // src: RTTI
struct ReferenceQuery; // src: reasoned name, supplies both operands for the spatial check.
struct TargetFilter;   // src: reasoned name, supplies the restrictions on the target.

// src: reasoned layout of the reference-counted base.
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI for the class name. The intervening reference fields are provisional.
struct TESObjectREFR {
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsExcluded() const { return (formFlags >> 14) & 1; }
    bool IsInitiallyDisabled() const { return (formFlags >> 11) & 1; }

    void* formVtable;
    void* formSource;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t formMetadata;
    BSHandleRefObject handleRefObject;
    void* animationEventSink;
    void* animationGraphHolder;
    void* keywordInterface;
    void* actorValueInterface;
    uint64_t referenceState;
    void* baseObject;
    void* loadedData;
    void* extraData;
    void* extraDataLock;
    uint64_t transformState;
    uint64_t rotationXY;
    uint64_t rotationZAndPositionX;
    uint64_t positionYZ;
    uint64_t referenceScaleAndFlags;
    void* inventoryList;
    void* referenceLinks;
    void* referenceLock;
    uint64_t referenceMetadata;
    uint64_t cellState;
    uint64_t locationState;
    uint64_t streamingState;
    uint64_t attachmentState;
    TESObjectCELL* parentCell;
};

// src: reasoned name, determines when the alternate filter must be used.
struct TargetRestrictions {
    void* type;
    TargetFilter* filter;
    uint8_t flags;
};

// src: reasoned name, position and associated reference used by the spatial query.
struct QueryPoint {
    float x;
    float y;
    float z;
    TESObjectREFR* reference;
};

// src: reasoned name for the spatial query operand. Its field names are provisional.
struct QueryLocation {
    double positionX;
    double positionY;
    double positionZ;
    void* reference;
    void* context;
    uint64_t state;
};

extern TESObjectREFR* DAT_145a052a0;
extern TESObjectREFR* DAT_145a052d0;
extern TESObjectCELL* DAT_1459d6f48;
extern ReferenceQuery* DAT_1458cd038;
extern const float DAT_142c4cfe4;
extern const float DAT_142cf41f8;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

bool FUN_14040f230(TESObjectREFR* reference);
float FUN_14040f6f0(TESObjectREFR* reference, TESObjectREFR* other, bool useBounds, bool ignoreHeight,
    bool allowUnloaded);
bool FUN_14047f770(TESObjectREFR* reference, TESObjectREFR* other, bool checkDirectly, bool ignoreDisabled);
NiAVObject* FUN_14047fc20(TESObjectREFR* reference);
TargetRestrictions* FUN_14047fee0(TESObjectREFR* reference);
bool FUN_140d90410(TESObjectREFR* other, TargetFilter* filter, void* context, int evaluateAll, int index,
    int* result);
void FUN_140768570(ReferenceQuery* query, QueryLocation* location, TESObjectREFR* reference);
void FUN_1400e0160(NiAVObject* object, QueryPoint* point);
void FUN_1407688e0(ReferenceQuery* query, QueryLocation* location, const QueryPoint* point);
bool FUN_14248ddb0(ReferenceQuery* query, const QueryLocation* from, const QueryLocation* to, void* context);
void FUN_1424891c0(QueryLocation* location);

// src: reasoned name, retains the reference after the eligibility and spatial checks.
bool TrySetReferenceTarget(TESObjectREFR* reference, TESObjectREFR* target)
{
    if (!reference || reference->IsDeleted() || reference->IsExcluded() || reference->IsInitiallyDisabled()) {
        return false;
    }

    int filterResult = 0;
    if (!target) {
        return false;
    }
    if (reference->parentCell == DAT_1459d6f48 || !FUN_14047fc20(reference)) {
        return false;
    }

    float radius = DAT_145a052a0 && FUN_14040f230(DAT_145a052a0) ? DAT_142c4cfe4 : DAT_142cf41f8;
    float targetDistanceSquared = FUN_14040f6f0(reference, target, false, false, true);
    float playerDistanceSquared = FUN_14040f6f0(reference, DAT_145a052a0, false, false, true);
    if (!(playerDistanceSquared > radius * radius || playerDistanceSquared > targetDistanceSquared)) {
        return false;
    }

    TargetRestrictions* restrictions = FUN_14047fee0(reference);
    if (restrictions && (restrictions->flags & 1) && !FUN_14047f770(reference, target, true, false)) {
        if (!restrictions->filter || !FUN_140d90410(target, restrictions->filter, 0, 1, 0, &filterResult)) {
            return false;
        }
    }

    QueryLocation targetLocation;
    FUN_140768570(DAT_1458cd038, &targetLocation, target);

    NiAVObject* object = FUN_14047fc20(reference);
    QueryPoint point = {DAT_145c08da0, DAT_145c08da4, DAT_145c08da8, 0};
    FUN_1400e0160(object, &point);

    QueryLocation referenceLocation;
    FUN_1407688e0(DAT_1458cd038, &referenceLocation, &point);

    bool accepted;
    if (!FUN_14248ddb0(DAT_1458cd038, &targetLocation, &referenceLocation, 0)) {
        accepted = false;
    } else {
        TESObjectREFR* previous = DAT_145a052d0;
        if (previous != reference) {
            _InterlockedIncrement(&reference->handleRefObject.refCount);
            DAT_145a052d0 = reference;
            if (previous) {
                BSHandleRefObject* handle = &previous->handleRefObject;
                if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0) {
                    handle->DeleteThis();
                }
            }
        }
        accepted = true;
    }

    FUN_1424891c0(&referenceLocation);
    FUN_1424891c0(&targetLocation);
    return accepted;
}
}   // namespace f4m_1406d6460

// @f4 0x1406d66e0
namespace f4m_1406d66e0 {
struct Owner_1406d66e0
{
    char pad[0x300];
    void* target;               // 0x300
};

struct Settings_145aa4388
{
    char pad[0xdfd];
    uint8_t flags;              // 0xdfd
};

struct Handler_1406d66e0
{
    char pad0[0x38];
    float timer;                // 0x38
    char pad1[0x63 - 0x3c];
    uint8_t disabled;           // 0x63
};

extern Settings_145aa4388* DAT_145aa4388;
extern float DAT_1437262e8;
extern float DAT_1437262d0;

bool FUN_140eb2e80(Settings_145aa4388* s);
float FUN_1406606a0(float a, float b);
void FUN_140e3a4d0(void* target, void* owner, int a, int b, Settings_145aa4388* s, void* p, uint8_t c, uint8_t d, uint8_t e, uint8_t f);

void FUN_1406d66e0(Handler_1406d66e0* self, Owner_1406d66e0*** ref)
{
    Owner_1406d66e0* owner = **ref;
    void* target = owner->target;
    if (target && self->timer <= 0.0f)
    {
        if (!FUN_140eb2e80(DAT_145aa4388) && !(DAT_145aa4388->flags & 0x10))
        {
            self->timer = FUN_1406606a0(DAT_1437262d0, DAT_1437262e8);
            if (!self->disabled)
                FUN_140e3a4d0(target, owner, 3, 0x1d, DAT_145aa4388, 0, 0, 0, 0, 0);
        }
    }
}
}   // namespace f4m_1406d66e0
